/**
 * @file    humanoid_system.cpp
 * @brief   ros2_control 硬件接口插件（实现）
 *
 * @details 实现 HumanoidSystem 的所有成员函数。
 *
 * 实时路径优化说明：
 *   read() / write() 是 200Hz 的控制周期，要求尽量短。
 *   优化手段：
 *     1. JointMapping 预存 buffer_index / limb_ptr / motor_ptr
 *        → read/write 周期内零字符串比较、零哈希查找
 *     2. limb_cmd_buffers_ 预分配
 *        → write 周期内零内存分配
 *     3. 急停时强制同步 hw_commands_ = hw_positions_
 *        → 防止 JTC 误判 Goal succeeded
 */

#include "humanoid_hardware_interface/ros2_control/humanoid_system.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "rclcpp/rclcpp.hpp"
#include "pluginlib/class_list_macros.hpp"

#include <iostream>
#include <unordered_map>

namespace humanoid_hardware_interface {
namespace ros2_control {

// ==========================================================================
// on_init
// ==========================================================================
hardware_interface::CallbackReturn HumanoidSystem::on_init(
    const hardware_interface::HardwareInfo& info)
{
    if (hardware_interface::SystemInterface::on_init(info) !=
        hardware_interface::CallbackReturn::SUCCESS)
    {
        return hardware_interface::CallbackReturn::ERROR;
    }

    // ------------------------------------------------------------------
    // 1. 读取 robot_yaml 参数（由 launch 注入到 URDF hardware_parameters）
    // ------------------------------------------------------------------
    if (info_.hardware_parameters.count("robot_yaml") > 0) {
        robot_yaml_path_ = info_.hardware_parameters.at("robot_yaml");
    } else {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "缺少参数 'robot_yaml'，请在 URDF <ros2_control> 中配置");
        return hardware_interface::CallbackReturn::ERROR;
    }

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "robot_yaml = %s", robot_yaml_path_.c_str());

    // ------------------------------------------------------------------
    // 2. 读取关节列表（顺序和 URDF ros2_control 声明一致）
    // ------------------------------------------------------------------
    joint_names_.clear();
    for (const auto& joint : info_.joints) {
        joint_names_.push_back(joint.name);
    }
    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "关节数量: %zu", joint_names_.size());

    // ------------------------------------------------------------------
    // 3. 初始化状态/命令缓冲区（全部为 0，on_activate 时同步为实际值）
    // ------------------------------------------------------------------
    hw_positions_.resize(joint_names_.size(), 0.0);
    hw_velocities_.resize(joint_names_.size(), 0.0);
    hw_efforts_.resize(joint_names_.size(), 0.0);
    hw_commands_.resize(joint_names_.size(), 0.0);
    hw_effort_commands_.resize(joint_names_.size(), 0.0);

    // ------------------------------------------------------------------
    // 4. 创建 status_node_
    //    Humble 下 SystemInterface 不直接支持 create_publisher/service，
    //    单独创建一个轻量节点来承载这些 ROS 接口。
    // ------------------------------------------------------------------
    status_node_ = std::make_shared<rclcpp::Node>(
        "humanoid_system_status_publisher");

    // ------------------------------------------------------------------
    // 5. 创建 /hardware_status 发布器（10Hz）
    // ------------------------------------------------------------------
    hardware_status_pub_ =
        status_node_->create_publisher<humanoid_msgs::msg::HardwareStatus>(
            "/hardware_status",
            rclcpp::SystemDefaultsQoS());

    read_cycle_count_ = 0;

    // ------------------------------------------------------------------
    // 6. 创建 /reset_emergency_stop service
    //    急停后外部调用此 service 恢复，不需要重启 ros2_control_node
    // ------------------------------------------------------------------
    reset_estop_service_ =
        status_node_->create_service<std_srvs::srv::Trigger>(
            "/reset_emergency_stop",
            [this](
                const std_srvs::srv::Trigger::Request::SharedPtr  req,
                std_srvs::srv::Trigger::Response::SharedPtr        res)
            {
                onResetEmergencyStop(req, res);
            });

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "reset_emergency_stop service 已创建");

    // ------------------------------------------------------------------
    // 7. 启动 status_node_ 的后台 executor 线程
    //    service callback 是被动触发的，必须有线程在 spin 才能接收请求
    // ------------------------------------------------------------------
    startStatusExecutor();

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "on_init 完成，status_node executor 已启动");

    return hardware_interface::CallbackReturn::SUCCESS;
}

// ==========================================================================
// export_state_interfaces
// ==========================================================================
std::vector<hardware_interface::StateInterface>
HumanoidSystem::export_state_interfaces()
{
    std::vector<hardware_interface::StateInterface> state_interfaces;

    for (std::size_t i = 0; i < joint_names_.size(); ++i) {
        state_interfaces.emplace_back(
            joint_names_[i], hardware_interface::HW_IF_POSITION,
            &hw_positions_[i]);

        state_interfaces.emplace_back(
            joint_names_[i], hardware_interface::HW_IF_VELOCITY,
            &hw_velocities_[i]);

        state_interfaces.emplace_back(
            joint_names_[i], hardware_interface::HW_IF_EFFORT,
            &hw_efforts_[i]);
    }

    return state_interfaces;
}

// ==========================================================================
// export_command_interfaces
// ==========================================================================
std::vector<hardware_interface::CommandInterface> HumanoidSystem::export_command_interfaces()
{
    std::vector<hardware_interface::CommandInterface> command_interfaces;

    for (std::size_t i = 0; i < joint_names_.size(); ++i) {
        command_interfaces.emplace_back(
            joint_names_[i], hardware_interface::HW_IF_POSITION,
            &hw_commands_[i]);

        // effort 命令接口（给 effort controller 用）
        command_interfaces.emplace_back(
            joint_names_[i],
            hardware_interface::HW_IF_EFFORT,
            &hw_effort_commands_[i]);
    }

    return command_interfaces;
}

// ==========================================================================
// on_activate
// ==========================================================================
hardware_interface::CallbackReturn HumanoidSystem::on_activate(
    const rclcpp_lifecycle::State& /*previous_state*/)
{
    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "on_activate: 开始初始化硬件...");

    robot_hw_ = std::make_unique<robot::RobotHardware>();

    // 1. 加载整机配置
    if (!robot_hw_->loadConfig(robot_yaml_path_)) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"), "loadConfig 失败");
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 2. 初始化所有 enabled limb（CAN bringup + 打开总线 + 创建 SafetyChecker）
    if (!robot_hw_->initAll()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"), "initAll 失败");
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 3. 建立 joint ↔ motor 映射，预分配缓冲区，预缓存指针
    if (!buildJointMappings()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "buildJointMappings 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 4. ping 所有电机，确认在线
    if (!robot_hw_->pingAll()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"), "pingAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 5. 清除所有电机故障
    if (!robot_hw_->clearFaultAll()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"), "clearFaultAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 6. 配置 IP 插补位置模式（同时配置 TPDO/RPDO）
    if (!robot_hw_->configIpModeAll(5)) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "configIpModeAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 7. 使能所有电机
    if (!robot_hw_->enableAll()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"), "enableAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 8. 保持当前位置 1 秒
    //    注意：若当前位置超出软件限位（P0-3 未标定时可能发生），
    //    可临时注释此段，完成 P0-3 后再启用
    if (!robot_hw_->holdAll(1000)) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "holdAll 失败（当前位置可能超出软件限位，"
                     "请检查或完成 P0-3 零位标定）");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 9. 读取初始位置，同步到命令缓冲区
    //    让 write() 第一帧命令等于当前实际位置，避免接管时跳变
    for (std::size_t i = 0; i < joint_mappings_.size(); ++i) {
        const auto& mapping = joint_mappings_[i];
        if (!mapping.motor_ptr) continue;

        double pos = 0.0;
        mapping.motor_ptr->readActualPosition(pos);
        hw_positions_[i] = pos;
        hw_commands_[i]  = pos;
    }

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "on_activate: 硬件初始化完成 ✅");

    return hardware_interface::CallbackReturn::SUCCESS;
}

// ==========================================================================
// on_deactivate
// ==========================================================================
hardware_interface::CallbackReturn HumanoidSystem::on_deactivate(
    const rclcpp_lifecycle::State& /*previous_state*/)
{
    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "on_deactivate: 关闭硬件...");

    // 1. 失能 + 关闭硬件
    if (robot_hw_) {
        robot_hw_->disableAll();
        robot_hw_->shutdownAll();
        robot_hw_.reset();
    }

    // 2. 停 executor（必须在 status_node_ 销毁前停）
    stopStatusExecutor();

    // 3. 释放 ROS 资源（顺序：service → publisher → node）
    reset_estop_service_.reset();
    hardware_status_pub_.reset();
    status_node_.reset();

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "on_deactivate: 硬件已关闭");

    return hardware_interface::CallbackReturn::SUCCESS;
}

// ==========================================================================
// read（实时路径，200Hz）
// ==========================================================================
hardware_interface::return_type HumanoidSystem::read(
    const rclcpp::Time& /*time*/,
    const rclcpp::Duration& /*period*/)
{
    if (!robot_hw_) {
        return hardware_interface::return_type::ERROR;
    }

    // ------------------------------------------------------------------
    // 1. 整机健康检查
    //    检查顺序：通信超时 → 反馈安全 → 驱动故障
    //    发现问题时自动调 emergencyStopAll()
    // ------------------------------------------------------------------
    robot_hw_->checkHealthAndTriggerIfFault();

    // ------------------------------------------------------------------
    // 2. 从 TPDO 缓存读取状态（预缓存指针，零查找，耗时 < 1us）
    // ------------------------------------------------------------------
    for (std::size_t i = 0; i < joint_mappings_.size(); ++i) {
        const auto& mapping = joint_mappings_[i];
        if (!mapping.motor_ptr) continue;

        const auto fb = mapping.motor_ptr->getFeedback();

        if (fb.tpdo1_received) {
            hw_positions_[i]  = fb.position;
            hw_velocities_[i] = fb.velocity;
        }

        if (fb.tpdo2_received) {
            hw_efforts_[i] = static_cast<double>(fb.torque);
        }
    }

    // ------------------------------------------------------------------
    // 3. 定时发布 /hardware_status（每 100ms 发一次）
    // ------------------------------------------------------------------
    ++read_cycle_count_;
    if (read_cycle_count_ % kStatusPublishInterval == 0) {
        publishHardwareStatus();
    }

    return hardware_interface::return_type::OK;
}

// ==========================================================================
// write（实时路径，200Hz）
// ==========================================================================
hardware_interface::return_type HumanoidSystem::write(
    const rclcpp::Time& /*time*/,
    const rclcpp::Duration& /*period*/)
{
    if (!robot_hw_) {
        return hardware_interface::return_type::ERROR;
    }

    // ------------------------------------------------------------------
    // 急停拦截
    //
    // 急停时做两件事：
    //   1. 不发任何命令给电机
    //   2. 强制同步 hw_commands_ = hw_positions_
    //
    // 为什么要同步？
    //   不同步的话，JTC 会认为"命令已经发送到目标附近"
    //   从而误判 Goal succeeded，但电机实际已失能没在动。
    //   同步后，JTC 的插值器不再继续往旧目标跑。
    // ------------------------------------------------------------------
    if (robot_hw_->isEmergencyStopped()) {
        for (std::size_t i = 0; i < hw_commands_.size(); ++i) {
            hw_commands_[i] = hw_positions_[i];
        }
        return hardware_interface::return_type::OK;
    }

    // ------------------------------------------------------------------
    // 填充 limb_cmd_buffers_（buffer_index 直接索引，O(N)，无内层循环）
    // ------------------------------------------------------------------
    for (std::size_t i = 0; i < joint_mappings_.size(); ++i) {
        const auto& mapping = joint_mappings_[i];
        limb_cmd_buffers_[mapping.buffer_index]
            .positions[mapping.motor_index] = hw_commands_[i];
    }

    // ------------------------------------------------------------------
    // 逐 limb 通过安全路径发送命令
    //    sendJointGroupCommand 内部：安全检查 → 跳过故障电机 → sendPosition
    //    任意 limb 失败 → 触发全局急停
    // ------------------------------------------------------------------
    for (auto& buf : limb_cmd_buffers_) {
        auto* limb = robot_hw_->getLimb(buf.limb_name);
        if (!limb) continue;

        if (!limb->sendJointGroupCommand(buf.positions)) {
            RCLCPP_ERROR(
                rclcpp::get_logger("HumanoidSystem"),
                "limb [%s] sendJointGroupCommand 失败，触发全局急停",
                buf.limb_name.c_str());

            robot_hw_->emergencyStopAll(
                "HumanoidSystem::write() 发送失败: " + buf.limb_name);

            return hardware_interface::return_type::ERROR;
        }
    }

    return hardware_interface::return_type::OK;
}

// ==========================================================================
// buildJointMappings
// ==========================================================================
bool HumanoidSystem::buildJointMappings()
{
    joint_mappings_.clear();
    joint_mappings_.resize(joint_names_.size());

    bool all_ros_joints_found = true;

    // ------------------------------------------------------------------
    // 第1轮：正向映射 ros2_control joint → limb motor
    // ------------------------------------------------------------------
    for (std::size_t i = 0; i < joint_names_.size(); ++i) {
        const auto& jname = joint_names_[i];
        bool found = false;

        for (const auto& limb_name : robot_hw_->getEnabledLimbNames()) {
            auto* limb = robot_hw_->getLimb(limb_name);
            if (!limb) continue;

            for (std::size_t m = 0; m < limb->size(); ++m) {
                auto* motor = limb->getMotor(m);
                if (motor && motor->getName() == jname) {
                    joint_mappings_[i].limb_name  = limb_name;
                    joint_mappings_[i].motor_index = m;
                    found = true;

                    RCLCPP_INFO(
                        rclcpp::get_logger("HumanoidSystem"),
                        "关节映射: %s -> %s[%zu]",
                        jname.c_str(), limb_name.c_str(), m);
                    break;
                }
            }
            if (found) break;
        }

        if (!found) {
            all_ros_joints_found = false;
            RCLCPP_ERROR(
                rclcpp::get_logger("HumanoidSystem"),
                "关节 '%s' 在已启用 limb 中未找到对应电机",
                jname.c_str());
        }
    }

    if (!all_ros_joints_found) {
        return false;
    }

    // ------------------------------------------------------------------
    // 第2轮：反向检查 + 预分配 limb 命令缓冲区
    //    确保每个 motor 都被 joint 覆盖，否则拒绝启动
    // ------------------------------------------------------------------
    limb_cmd_buffers_.clear();

    std::unordered_map<std::string, std::size_t> limb_to_buffer_index;

    for (const auto& limb_name : robot_hw_->getEnabledLimbNames()) {
        auto* limb = robot_hw_->getLimb(limb_name);
        if (!limb) continue;

        LimbCommandBuffer buf;
        buf.limb_name = limb_name;
        buf.positions.resize(limb->size(), 0.0);
        buf.slot_filled.resize(limb->size(), false);

        limb_to_buffer_index[limb_name] = limb_cmd_buffers_.size();
        limb_cmd_buffers_.push_back(std::move(buf));
    }

    for (const auto& mapping : joint_mappings_) {
        auto it = limb_to_buffer_index.find(mapping.limb_name);
        if (it != limb_to_buffer_index.end()) {
            limb_cmd_buffers_[it->second]
                .slot_filled[mapping.motor_index] = true;
        }
    }

    bool all_motors_covered = true;
    for (const auto& buf : limb_cmd_buffers_) {
        auto* limb = robot_hw_->getLimb(buf.limb_name);
        if (!limb) continue;

        for (std::size_t m = 0; m < buf.slot_filled.size(); ++m) {
            if (!buf.slot_filled[m]) {
                auto* motor = limb->getMotor(m);
                all_motors_covered = false;
                RCLCPP_ERROR(
                    rclcpp::get_logger("HumanoidSystem"),
                    "电机 '%s' (%s[%zu]) 没有对应的 ros2_control joint，系统拒绝启动",
                    motor ? motor->getName().c_str() : "unknown",
                    buf.limb_name.c_str(), m);
            }
        }
    }

    if (!all_motors_covered) {
        return false;
    }

    // ------------------------------------------------------------------
    // 第3轮：回填 buffer_index
    //    write() 周期内直接用下标访问，O(1)，无字符串比较
    // ------------------------------------------------------------------
    for (auto& mapping : joint_mappings_) {
        auto it = limb_to_buffer_index.find(mapping.limb_name);
        if (it != limb_to_buffer_index.end()) {
            mapping.buffer_index = it->second;
        }
    }

    // ------------------------------------------------------------------
    // 第4轮：预缓存 limb_ptr / motor_ptr
    //    read() / write() 周期内直接解引用，零哈希查找
    //    生命周期：由 RobotHardware 管理，on_deactivate 前有效
    // ------------------------------------------------------------------
    for (auto& mapping : joint_mappings_) {
        mapping.limb_ptr = robot_hw_->getLimb(mapping.limb_name);
        if (mapping.limb_ptr) {
            mapping.motor_ptr =
                mapping.limb_ptr->getMotor(mapping.motor_index);
        }
    }

    RCLCPP_INFO(
        rclcpp::get_logger("HumanoidSystem"),
        "关节映射完成: %zu 个关节, %zu 条 limb",
        joint_names_.size(), limb_cmd_buffers_.size());

    return true;
}

// ==========================================================================
// buildMotorStatus
// ==========================================================================
humanoid_msgs::msg::MotorStatus HumanoidSystem::buildMotorStatus(
    const driver::MotorDriver* motor) const
{
    humanoid_msgs::msg::MotorStatus msg;

    if (!motor) {
        msg.driver_status = humanoid_msgs::msg::MotorStatus::DRIVER_OFFLINE;
        return msg;
    }

    msg.joint_name = motor->getName();
    msg.node_id    = motor->getNodeId();

    switch (motor->getStatus()) {
        case driver::MotorStatus::UNINITIALIZED:
            msg.driver_status = humanoid_msgs::msg::MotorStatus::DRIVER_UNINITIALIZED;
            break;
        case driver::MotorStatus::OFFLINE:
            msg.driver_status = humanoid_msgs::msg::MotorStatus::DRIVER_OFFLINE;
            break;
        case driver::MotorStatus::ONLINE:
            msg.driver_status = humanoid_msgs::msg::MotorStatus::DRIVER_ONLINE;
            break;
        case driver::MotorStatus::FAULT:
            msg.driver_status = humanoid_msgs::msg::MotorStatus::DRIVER_FAULT;
            break;
        case driver::MotorStatus::ENABLED:
            msg.driver_status = humanoid_msgs::msg::MotorStatus::DRIVER_ENABLED;
            break;
        case driver::MotorStatus::RUNNING:
            msg.driver_status = humanoid_msgs::msg::MotorStatus::DRIVER_RUNNING;
            break;
        default:
            msg.driver_status = humanoid_msgs::msg::MotorStatus::DRIVER_OFFLINE;
            break;
    }

    const auto fb      = motor->getFeedback();
    msg.position       = fb.position;
    msg.velocity       = fb.velocity;
    msg.effort         = static_cast<double>(fb.torque);
    msg.error_code     = fb.error_code;
    msg.error_message  = fb.errorString();
    msg.tpdo_received  = fb.tpdo1_received;

    msg.send_success_count      = motor->getSendSuccessCount();
    msg.send_fail_count         = motor->getSendFailCount();
    msg.last_send_ok            = motor->getLastSendOk();
    msg.last_send_error_message = motor->getLastSendErrorMessage();

    return msg;
}

// ==========================================================================
// buildLimbStatus
// ==========================================================================
humanoid_msgs::msg::LimbStatus HumanoidSystem::buildLimbStatus(
    const std::string& limb_name,
    const limb::LimbController* limb_ctrl) const
{
    humanoid_msgs::msg::LimbStatus msg;
    msg.limb_name = limb_name;

    if (!limb_ctrl || !limb_ctrl->isInitialized()) {
        msg.limb_status             = humanoid_msgs::msg::LimbStatus::LIMB_UNINITIALIZED;
        msg.is_enabled              = false;
        msg.has_fault               = false;
        msg.has_communication_timeout = false;
        msg.is_emergency_stopped    = false;
        return msg;
    }

    msg.has_communication_timeout = limb_ctrl->hasCommunicationTimeout();
    msg.is_emergency_stopped      = limb_ctrl->isEmergencyStopped();
    msg.has_fault                 = limb_ctrl->anyFault();
    msg.is_enabled = !msg.has_fault && !msg.is_emergency_stopped;

    if (msg.is_emergency_stopped) {
        msg.limb_status = humanoid_msgs::msg::LimbStatus::LIMB_EMERGENCY_STOP;
    } else if (msg.has_fault) {
        msg.limb_status = humanoid_msgs::msg::LimbStatus::LIMB_FAULT;
    } else {
        msg.limb_status = humanoid_msgs::msg::LimbStatus::LIMB_OK;
    }

    for (std::size_t m = 0; m < limb_ctrl->size(); ++m) {
        msg.motors.push_back(buildMotorStatus(limb_ctrl->getMotor(m)));
    }

    msg.last_failed_joint   = limb_ctrl->getLastFailedJoint();
    msg.last_failure_reason = limb_ctrl->getLastFailureReason();

    return msg;
}

// ==========================================================================
// publishHardwareStatus（10Hz，非实时路径）
// ==========================================================================
void HumanoidSystem::publishHardwareStatus()
{
    if (!robot_hw_ || !hardware_status_pub_) {
        return;
    }

    humanoid_msgs::msg::HardwareStatus msg;

    msg.header.stamp    = status_node_->now();
    msg.header.frame_id = "base_link";

    msg.robot_name           = robot_hw_->getRobotName();
    msg.is_emergency_stopped = robot_hw_->isEmergencyStopped();
    msg.emergency_reason     = robot_hw_->getLastEmergencyReason();
    msg.emergency_stop_count = robot_hw_->getEmergencyStopCount();
    msg.last_fault_limb      = robot_hw_->getLastFaultLimb();
    msg.last_fault_joint     = robot_hw_->getLastFaultJoint();
    msg.last_fault_reason    = robot_hw_->getLastFaultReason();

    if (msg.is_emergency_stopped) {
        msg.system_status = humanoid_msgs::msg::HardwareStatus::SYSTEM_EMERGENCY_STOP;
    } else if (robot_hw_->anyFault()) {
        msg.system_status = humanoid_msgs::msg::HardwareStatus::SYSTEM_FAULT;
    } else {
        msg.system_status = humanoid_msgs::msg::HardwareStatus::SYSTEM_OK;
    }

    msg.total_joints   = 0;
    msg.enabled_joints = 0;
    msg.fault_joints   = 0;

    for (const auto& limb_name : robot_hw_->getEnabledLimbNames()) {
        const auto* limb_ctrl = robot_hw_->getLimb(limb_name);
        auto limb_status = buildLimbStatus(limb_name, limb_ctrl);

        msg.total_joints += static_cast<uint32_t>(limb_status.motors.size());

        for (const auto& ms : limb_status.motors) {
            using MS = humanoid_msgs::msg::MotorStatus;
            if (ms.driver_status == MS::DRIVER_ENABLED ||
                ms.driver_status == MS::DRIVER_RUNNING) {
                ++msg.enabled_joints;
            }
            if (ms.driver_status == MS::DRIVER_FAULT) {
                ++msg.fault_joints;
            }
        }

        msg.limbs.push_back(std::move(limb_status));
    }

    hardware_status_pub_->publish(msg);
}

// ==========================================================================
// onResetEmergencyStop（service 回调）
// ==========================================================================
void HumanoidSystem::onResetEmergencyStop(
    const std_srvs::srv::Trigger::Request::SharedPtr  /*request*/,
    std_srvs::srv::Trigger::Response::SharedPtr        response)
{
    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "收到 reset_emergency_stop 请求");

    // 1. 检查 robot_hw_ 是否存在
    if (!robot_hw_) {
        response->success = false;
        response->message = "robot_hw_ 为空，系统可能未初始化";
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "reset_emergency_stop 失败：%s",
                     response->message.c_str());
        return;
    }

    // 2. 不在急停状态，无需复位
    if (!robot_hw_->isEmergencyStopped()) {
        response->success = true;
        response->message = "系统当前未处于急停状态，无需复位";
        RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                    "reset_emergency_stop：%s", response->message.c_str());
        return;
    }

    // 3. 复位（clearFaultAll + 清全局急停标志）
    if (!robot_hw_->resetEmergencyStop()) {
        response->success = false;
        response->message = "复位失败：clearFaultAll() 未通过，请检查硬件状态后重试";
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "reset_emergency_stop 失败：%s",
                     response->message.c_str());
        return;
    }

    // 4. 重新使能（急停时已 disableAll，复位后需主动 enableAll）
    if (!robot_hw_->enableAll()) {
        response->success = false;
        response->message = "clearFault 成功，但 enableAll() 失败，"
                            "请检查各关节状态后重试";
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "reset_emergency_stop 失败：%s",
                     response->message.c_str());
        return;
    }

    // 5. 同步命令缓冲区为当前实际位置
    //    不同步的话，write() 第一帧会发旧命令，可能导致电机跳回旧目标
    for (std::size_t i = 0; i < joint_mappings_.size(); ++i) {
        const auto& mapping = joint_mappings_[i];
        if (!mapping.motor_ptr) continue;

        double pos = 0.0;
        mapping.motor_ptr->readActualPosition(pos);
        hw_commands_[i] = pos;
    }

    response->success = true;
    response->message = "急停复位成功，所有电机已重新使能，"
                        "命令缓冲区已同步到当前位置";

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "reset_emergency_stop 成功：%s", response->message.c_str());
}

// ==========================================================================
// startStatusExecutor
// ==========================================================================
void HumanoidSystem::startStatusExecutor()
{
    if (!status_node_) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "startStatusExecutor 失败：status_node_ 为空");
        return;
    }

    if (status_executor_running_.load()) {
        return;
    }

    status_executor_ =
        std::make_shared<rclcpp::executors::SingleThreadedExecutor>();
    status_executor_->add_node(status_node_);
    status_executor_running_.store(true);

    // 后台线程以 200Hz 循环 spin_some()
    // 不用阻塞式 spin()，方便优雅退出
    status_executor_thread_ = std::thread([this]()
    {
        rclcpp::WallRate rate(200.0);
        while (rclcpp::ok() && status_executor_running_.load()) {
            status_executor_->spin_some();
            rate.sleep();
        }
    });

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "status_node_ executor 已启动（200Hz）");
}

// ==========================================================================
// stopStatusExecutor
// ==========================================================================
void HumanoidSystem::stopStatusExecutor()
{
    if (!status_executor_running_.load()) {
        return;
    }

    status_executor_running_.store(false);

    if (status_executor_) {
        status_executor_->cancel();
    }

    if (status_executor_thread_.joinable()) {
        status_executor_thread_.join();
    }

    if (status_executor_ && status_node_) {
        status_executor_->remove_node(status_node_);
    }

    status_executor_.reset();

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "status_node_ executor 已停止");
}

} // namespace ros2_control
} // namespace humanoid_hardware_interface

// ==========================================================================
// pluginlib 插件注册
// ==========================================================================
PLUGINLIB_EXPORT_CLASS(
    humanoid_hardware_interface::ros2_control::HumanoidSystem,
    hardware_interface::SystemInterface
)
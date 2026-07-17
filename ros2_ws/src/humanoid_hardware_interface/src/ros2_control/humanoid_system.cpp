/**
 * @file    humanoid_system.cpp
 * @brief   ros2_control 硬件接口插件（实现）
 */

#include "humanoid_hardware_interface/ros2_control/humanoid_system.hpp"

#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "rclcpp/rclcpp.hpp"
#include "pluginlib/class_list_macros.hpp"

#include <iostream>

namespace humanoid_hardware_interface {
namespace ros2_control {

// ==========================================================================
// on_init
// ==========================================================================
hardware_interface::CallbackReturn HumanoidSystem::on_init(const hardware_interface::HardwareInfo& info)
{
    // 调用基类初始化
    if (hardware_interface::SystemInterface::on_init(info) != hardware_interface::CallbackReturn::SUCCESS)
    {
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 从 URDF 的 <ros2_control> 标签中读取参数
    // 我们需要一个参数 "robot_yaml" 指定 robot.yaml 的路径
    if (info_.hardware_parameters.count("robot_yaml") > 0) {
        robot_yaml_path_ = info_.hardware_parameters.at("robot_yaml");
    } else {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "缺少参数 'robot_yaml'，请在 URDF 的 <ros2_control> 中配置");
        return hardware_interface::CallbackReturn::ERROR;
    }

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "robot_yaml = %s", robot_yaml_path_.c_str());

    // 从 info 中获取关节列表
    joint_names_.clear();
    for (const auto& joint : info_.joints) {
        joint_names_.push_back(joint.name);
    }

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "关节数量: %zu", joint_names_.size());

    // 初始化缓冲区
    hw_positions_.resize(joint_names_.size(), 0.0);
    hw_velocities_.resize(joint_names_.size(), 0.0);
    hw_efforts_.resize(joint_names_.size(), 0.0);
    hw_commands_.resize(joint_names_.size(), 0.0);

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
            hardware_interface::StateInterface(
                joint_names_[i],
                hardware_interface::HW_IF_POSITION,
                &hw_positions_[i]));

        state_interfaces.emplace_back(
            hardware_interface::StateInterface(
                joint_names_[i],
                hardware_interface::HW_IF_VELOCITY,
                &hw_velocities_[i]));

        state_interfaces.emplace_back(
            hardware_interface::StateInterface(
                joint_names_[i],
                hardware_interface::HW_IF_EFFORT,
                &hw_efforts_[i]));
    }

    return state_interfaces;
}

// ==========================================================================
// export_command_interfaces
// ==========================================================================
std::vector<hardware_interface::CommandInterface>
HumanoidSystem::export_command_interfaces()
{
    std::vector<hardware_interface::CommandInterface> command_interfaces;

    for (std::size_t i = 0; i < joint_names_.size(); ++i) {
        command_interfaces.emplace_back(
            hardware_interface::CommandInterface(
                joint_names_[i],
                hardware_interface::HW_IF_POSITION,
                &hw_commands_[i]));
    }

    return command_interfaces;
}

// ==========================================================================
// on_activate
// ==========================================================================
hardware_interface::CallbackReturn HumanoidSystem::on_activate(const rclcpp_lifecycle::State& /*previous_state*/)
{
    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "on_activate: 开始初始化硬件...");

    // 创建 RobotHardware
    robot_hw_ = std::make_unique<robot::RobotHardware>();

    // 加载配置
    if (!robot_hw_->loadConfig(robot_yaml_path_)) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "loadConfig 失败");
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 初始化所有 limb
    if (!robot_hw_->initAll()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "initAll 失败");
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 构建关节映射
    if (!buildJointMappings()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "buildJointMappings 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // ping
    if (!robot_hw_->pingAll()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "pingAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 清错
    if (!robot_hw_->clearFaultAll()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "clearFaultAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 配置 IP 模式
    if (!robot_hw_->configIpModeAll(5)) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "configIpModeAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 使能
    if (!robot_hw_->enableAll()) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "enableAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // hold 当前位置 1 秒
    if (!robot_hw_->holdAll(1000)) {
        RCLCPP_ERROR(rclcpp::get_logger("HumanoidSystem"),
                     "holdAll 失败");
        robot_hw_->shutdownAll();
        return hardware_interface::CallbackReturn::ERROR;
    }

    // 读取初始位置，同步到命令缓冲区
    for (std::size_t i = 0; i < joint_mappings_.size(); ++i) {
        const auto& mapping = joint_mappings_[i];
        auto* limb = robot_hw_->getLimb(mapping.limb_name);
        if (!limb) continue;

        auto* motor = limb->getMotor(mapping.motor_index);
        if (!motor) continue;

        double pos = 0.0;
        motor->readActualPosition(pos);
        hw_positions_[i] = pos;
        hw_commands_[i]  = pos;  // 命令初始值 = 当前位置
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

    if (robot_hw_) {
        robot_hw_->disableAll();
        robot_hw_->shutdownAll();
        robot_hw_.reset();
    }

    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                "on_deactivate: 硬件已关闭");

    return hardware_interface::CallbackReturn::SUCCESS;
}

// ==========================================================================
// read
// ==========================================================================
hardware_interface::return_type HumanoidSystem::read(
    const rclcpp::Time& /*time*/,
    const rclcpp::Duration& /*period*/)
{
    if (!robot_hw_) {
        return hardware_interface::return_type::ERROR;
    }

    // 逐关节读取位置
    for (std::size_t i = 0; i < joint_mappings_.size(); ++i) {
        const auto& mapping = joint_mappings_[i];
        auto* limb = robot_hw_->getLimb(mapping.limb_name);
        if (!limb) continue;

        auto* motor = limb->getMotor(mapping.motor_index);
        if (!motor) continue;

        double pos = 0.0;
        if (motor->readActualPosition(pos)) {
            hw_positions_[i] = pos;
        }
    }

    return hardware_interface::return_type::OK;
}

// ==========================================================================
// write
// ==========================================================================
hardware_interface::return_type HumanoidSystem::write(
    const rclcpp::Time& /*time*/,
    const rclcpp::Duration& /*period*/)
{
    if (!robot_hw_) {
        return hardware_interface::return_type::ERROR;
    }

    // 逐关节发送位置命令
    for (std::size_t i = 0; i < joint_mappings_.size(); ++i) {
        const auto& mapping = joint_mappings_[i];
        auto* limb = robot_hw_->getLimb(mapping.limb_name);
        if (!limb) continue;

        auto* motor = limb->getMotor(mapping.motor_index);
        if (!motor) continue;

        motor->sendPosition(hw_commands_[i]);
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

    for (std::size_t i = 0; i < joint_names_.size(); ++i) {
        const auto& jname = joint_names_[i];
        bool found = false;

        // 在所有已启用的 limb 中查找这个关节名
        for (const auto& limb_name : robot_hw_->getEnabledLimbNames()) {
            auto* limb = robot_hw_->getLimb(limb_name);
            if (!limb) continue;

            for (std::size_t m = 0; m < limb->size(); ++m) {
                auto* motor = limb->getMotor(m);
                if (motor && motor->getName() == jname) {
                    joint_mappings_[i].limb_name   = limb_name;
                    joint_mappings_[i].motor_index  = m;
                    found = true;

                    RCLCPP_INFO(rclcpp::get_logger("HumanoidSystem"),
                                "关节映射: %s → %s[%zu]",
                                jname.c_str(),
                                limb_name.c_str(),
                                m);
                    break;
                }
            }

            if (found) break;
        }

        if (!found) {
            RCLCPP_WARN(rclcpp::get_logger("HumanoidSystem"),
                        "关节 '%s' 在已启用的 limb 中未找到对应电机",
                        jname.c_str());
        }
    }

    return true;
}

} // namespace ros2_control
} // namespace humanoid_hardware_interface

// ==========================================================================
// 插件注册
// ==========================================================================
PLUGINLIB_EXPORT_CLASS(
    humanoid_hardware_interface::ros2_control::HumanoidSystem,
    hardware_interface::SystemInterface
)
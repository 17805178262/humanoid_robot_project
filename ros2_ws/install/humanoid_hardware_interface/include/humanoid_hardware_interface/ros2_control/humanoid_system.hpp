/**
 * @file    humanoid_system.hpp
 * @brief   ros2_control 硬件接口插件（头文件）
 *
 * @details 继承 hardware_interface::SystemInterface，
 *          把 ros2_control 的 read()/write() 连接到 RobotHardware 驱动层。
 *
 * 整体架构：
 *   ros2_control 框架
 *       ↓
 *   HumanoidSystem（本文件）
 *       ├── read()    → 从 MotorDriver feedback 缓存读状态（预缓存指针，无哈希查找）
 *       ├── write()   → 通过 LimbController 安全路径写命令（buffer_index 直接索引）
 *       ├── /hardware_status topic  → 整机状态发布（10Hz）
 *       └── /reset_emergency_stop   → 急停复位 service
 *
 * 实时性优化要点：
 *   1. JointMapping 预存 buffer_index / limb_ptr / motor_ptr
 *      read() / write() 周期内不再做字符串查找或 unordered_map 哈希
 *   2. limb_cmd_buffers_ 在 buildJointMappings() 时一次性分配好
 *      write() 周期内只做值赋值，无内存分配
 *
 * 生命周期：
 *   on_init()       → 读取 URDF 参数，创建 topic/service，启动 executor
 *   on_activate()   → 初始化硬件，建立关节映射，使能电机
 *   read()          → 每控制周期，读状态，健康检查，发布诊断
 *   write()         → 每控制周期，按 limb 分组，走安全路径发命令
 *   on_deactivate() → 失能电机，关闭硬件，停 executor
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_ROS2_CONTROL_HUMANOID_SYSTEM_HPP
#define HUMANOID_HARDWARE_INTERFACE_ROS2_CONTROL_HUMANOID_SYSTEM_HPP

// --------------------------------------------------------------------------
// ros2_control 相关
// --------------------------------------------------------------------------
#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/handle.hpp"
#include "hardware_interface/hardware_info.hpp"
#include "hardware_interface/types/hardware_interface_return_values.hpp"
#include "rclcpp/macros.hpp"
#include "rclcpp_lifecycle/state.hpp"

// --------------------------------------------------------------------------
// ROS2 核心
// --------------------------------------------------------------------------
#include "rclcpp/rclcpp.hpp"
#include "rclcpp/executors/single_threaded_executor.hpp"

// --------------------------------------------------------------------------
// 消息 / 服务
// --------------------------------------------------------------------------
#include "humanoid_msgs/msg/hardware_status.hpp"
#include "humanoid_msgs/msg/limb_status.hpp"
#include "humanoid_msgs/msg/motor_status.hpp"
#include "std_srvs/srv/trigger.hpp"

// --------------------------------------------------------------------------
// 驱动层
// --------------------------------------------------------------------------
#include "humanoid_hardware_interface/robot/robot_hardware.hpp"

// --------------------------------------------------------------------------
// 标准库
// --------------------------------------------------------------------------
#include <string>
#include <vector>
#include <memory>
#include <thread>
#include <atomic>
#include <unordered_map>

namespace humanoid_hardware_interface {
namespace ros2_control {

/**
 * @brief ros2_control 硬件接口插件
 *
 * 一个实例对应一台完整的机器人硬件。
 *
 * 关键设计说明：
 *   1. status_node_ 是一个独立的 rclcpp::Node：
 *      Humble 下 SystemInterface 不直接支持 create_publisher/service，
 *      所以单独起一个轻量节点来承载这些 ROS 接口。
 *
 *   2. status_executor_ 是 status_node_ 的后台 executor：
 *      topic publish 是主动调用（不需要 executor），
 *      service callback 被动触发，必须有线程 spin，所以需要独立 executor。
 *
 *   3. JointMapping 内预存 buffer_index / limb_ptr / motor_ptr：
 *      read() / write() 是 200Hz 的实时路径，
 *      预存指针和索引后，周期内不再做任何字符串比较或哈希查找。
 *
 *   4. limb_cmd_buffers_ 预分配：
 *      在 buildJointMappings() 时按 limb 分组一次性分配好，
 *      write() 周期内只做值赋值，不做内存分配。
 */
class HumanoidSystem : public hardware_interface::SystemInterface
{
public:
    RCLCPP_SHARED_PTR_DEFINITIONS(HumanoidSystem)

    // ------------------------------------------------------------------
    // ros2_control 生命周期接口（必须实现）
    // ------------------------------------------------------------------

    /**
     * @brief 系统初始化
     *
     * 在 controller_manager 启动时调用，只调用一次。
     * 做：
     *   - 从 URDF hardware_parameters 读取 robot_yaml 路径
     *   - 初始化状态/命令缓冲区
     *   - 创建 status_node_、topic 发布器、service
     *   - 启动 executor 后台线程
     */
    hardware_interface::CallbackReturn
    on_init(const hardware_interface::HardwareInfo& info) override;

    /**
     * @brief 导出状态接口
     *
     * 告诉 ros2_control 本硬件提供：
     *   - position（弧度）
     *   - velocity（弧度/秒）
     *   - effort（力矩，额定千分之一）
     *
     * 数据源：MotorDriver TPDO 缓存，由 read() 更新。
     */
    std::vector<hardware_interface::StateInterface>
    export_state_interfaces() override;

    /**
     * @brief 导出命令接口
     *
     * 告诉 ros2_control 本硬件接受：
     *   - position（弧度）
     *
     * 上层控制器（FC/JTC）写入，write() 取出发送。
     */
    std::vector<hardware_interface::CommandInterface>
    export_command_interfaces() override;

    /**
     * @brief 激活硬件
     *
     * 按顺序：
     *   1. loadConfig → 2. initAll → 3. buildJointMappings
     *   → 4. pingAll → 5. clearFaultAll → 6. configIpModeAll
     *   → 7. enableAll → 8. holdAll(1000)
     *   → 9. 读初始位置同步到命令缓冲区
     */
    hardware_interface::CallbackReturn
    on_activate(const rclcpp_lifecycle::State& previous_state) override;

    /**
     * @brief 停用硬件
     *
     * 按顺序：
     *   1. disableAll → 2. shutdownAll
     *   → 3. stopStatusExecutor
     *   → 4. 释放 service / publisher / node
     */
    hardware_interface::CallbackReturn
    on_deactivate(const rclcpp_lifecycle::State& previous_state) override;

    /**
     * @brief 每控制周期读取硬件状态（200Hz）
     *
     * 实时路径，全程无字符串查找、无哈希、无内存分配。
     * 同时做：
     *   - 整机健康检查（checkHealthAndTriggerIfFault）
     *   - 定时发布 /hardware_status（每 100ms）
     */
    hardware_interface::return_type
    read(const rclcpp::Time& time,
         const rclcpp::Duration& period) override;

    /**
     * @brief 每控制周期写入位置命令（200Hz）
     *
     * 实时路径，全程无字符串查找、无哈希、无内存分配。
     * 流程：
     *   1. 急停检查（急停时同步命令缓冲区为当前位置，直接返回）
     *   2. 填充 limb_cmd_buffers_（buffer_index 直接索引）
     *   3. 逐 limb 调 sendJointGroupCommand()（走安全路径）
     */
    hardware_interface::return_type
    write(const rclcpp::Time& time,
          const rclcpp::Duration& period) override;

private:

    // ------------------------------------------------------------------
    // 驱动层
    // ------------------------------------------------------------------

    /// 整机硬件管理器（on_activate 时创建）
    std::unique_ptr<robot::RobotHardware> robot_hw_;

    /// robot.yaml 路径（从 URDF hardware_parameters 读取）
    std::string robot_yaml_path_;

    // ------------------------------------------------------------------
    // ros2_control 数据缓冲区
    // ------------------------------------------------------------------

    /// 关节名列表（顺序和 URDF ros2_control 声明一致）
    std::vector<std::string> joint_names_;

    std::vector<double> hw_positions_;   ///< 关节位置缓冲区（弧度）
    std::vector<double> hw_velocities_;  ///< 关节速度缓冲区（弧度/秒）
    std::vector<double> hw_efforts_;     ///< 关节力矩缓冲区（额定千分之一）
    std::vector<double> hw_commands_;    ///< 关节命令缓冲区（弧度）

    // ------------------------------------------------------------------
    // 关节 ↔ 电机 映射（实时路径核心数据结构）
    // ------------------------------------------------------------------

    /**
     * @brief 关节映射表条目
     *
     * 在 buildJointMappings() 时填充完毕，之后只读。
     * read() / write() 直接使用预存的指针和索引，
     * 不做任何字符串比较或哈希查找。
     */
    struct JointMapping
    {
        std::string limb_name;    ///< 所属 limb 名（仅诊断用）
        std::size_t motor_index;  ///< 在 LimbController 里的电机索引
        std::size_t buffer_index; ///< 在 limb_cmd_buffers_ 里的下标（预计算）

        /// 预缓存指针（避免 read/write 周期内的查找开销）
        limb::LimbController* limb_ptr  {nullptr};
        driver::MotorDriver*  motor_ptr {nullptr};
    };

    /// 关节映射表（长度 = joint_names_.size()）
    std::vector<JointMapping> joint_mappings_;

    /**
     * @brief Limb 命令缓冲区
     *
     * buildJointMappings() 时按 limb 预分配，
     * write() 周期内只做值赋值，不做内存分配。
     */
    struct LimbCommandBuffer
    {
        std::string         limb_name;   ///< limb 名字
        std::vector<double> positions;   ///< 每个电机的命令位置
        std::vector<bool>   slot_filled; ///< 每个 slot 是否被 joint 覆盖（启动校验用）
    };

    /// 按 limb 预分配的命令缓冲区列表
    std::vector<LimbCommandBuffer> limb_cmd_buffers_;

    /**
     * @brief 构建关节映射表 + 预分配命令缓冲区
     *
     * 执行 4 轮：
     *   1. 正向：每个 joint 找到对应 motor
     *   2. 反向：每个 motor 都被 joint 覆盖
     *   3. 回填 buffer_index
     *   4. 预缓存 limb_ptr / motor_ptr
     *
     * @return true 成功 / false 失败（系统拒绝启动）
     */
    bool buildJointMappings();

    // ------------------------------------------------------------------
    // 诊断发布（/hardware_status，10Hz）
    // ------------------------------------------------------------------

    /// 独立 ROS2 节点（Humble 下 SystemInterface 不支持直接发布）
    rclcpp::Node::SharedPtr status_node_;

    /// /hardware_status 发布器
    rclcpp::Publisher<humanoid_msgs::msg::HardwareStatus>::SharedPtr
        hardware_status_pub_;

    uint64_t read_cycle_count_ {0};

    /// 每隔多少个控制周期发布一次（5ms × 20 = 100ms → 10Hz）
    static constexpr uint64_t kStatusPublishInterval = 20;

    void publishHardwareStatus();

    humanoid_msgs::msg::MotorStatus buildMotorStatus(
        const driver::MotorDriver* motor) const;

    humanoid_msgs::msg::LimbStatus buildLimbStatus(
        const std::string& limb_name,
        const limb::LimbController* limb_ctrl) const;

    // ------------------------------------------------------------------
    // 急停复位 service（/reset_emergency_stop）
    // ------------------------------------------------------------------

    /**
     * @brief 急停复位 service
     *
     * 调用方式：
     *   ros2 service call /reset_emergency_stop std_srvs/srv/Trigger {}
     *
     * 执行：resetEmergencyStop → enableAll → 同步命令缓冲区
     */
    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr reset_estop_service_;

    void onResetEmergencyStop(
        const std_srvs::srv::Trigger::Request::SharedPtr  request,
        std_srvs::srv::Trigger::Response::SharedPtr        response);

    // ------------------------------------------------------------------
    // status_node_ 的独立 executor
    // ------------------------------------------------------------------

    /**
     * @brief status_node_ 的 executor（后台线程）
     *
     * service callback 是被动触发的，必须有线程在 spin。
     * 以 200Hz 循环 spin_some()，足够响应 service，不过度占用 CPU。
     */
    std::shared_ptr<rclcpp::executors::SingleThreadedExecutor>
        status_executor_;

    std::thread        status_executor_thread_;
    std::atomic<bool>  status_executor_running_ {false};

    void startStatusExecutor();
    void stopStatusExecutor();

    std::vector<double> hw_effort_commands_;
};

} // namespace ros2_control
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_ROS2_CONTROL_HUMANOID_SYSTEM_HPP
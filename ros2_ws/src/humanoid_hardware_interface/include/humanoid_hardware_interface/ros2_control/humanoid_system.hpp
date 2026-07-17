/**
 * @file    humanoid_system.hpp
 * @brief   ros2_control 硬件接口插件
 * @details 实现 hardware_interface::SystemInterface
 *          把 ros2_control 的 read()/write() 连接到 RobotHardware
 *
 * 生命周期：
 *   on_init()       → 加载配置
 *   on_activate()   → init + ping + clearFault + configIpMode + enable + hold
 *   read()          → 每周期读取所有关节位置
 *   write()         → 每周期发送所有关节位置命令
 *   on_deactivate() → disable + shutdown
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_ROS2_CONTROL_HUMANOID_SYSTEM_HPP
#define HUMANOID_HARDWARE_INTERFACE_ROS2_CONTROL_HUMANOID_SYSTEM_HPP

#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/handle.hpp"
#include "hardware_interface/hardware_info.hpp"
#include "hardware_interface/types/hardware_interface_return_values.hpp"
#include "rclcpp/macros.hpp"
#include "rclcpp_lifecycle/state.hpp"

#include "humanoid_hardware_interface/robot/robot_hardware.hpp"

#include <string>
#include <vector>
#include <memory>

namespace humanoid_hardware_interface {
namespace ros2_control {

class HumanoidSystem : public hardware_interface::SystemInterface
{
public:
    RCLCPP_SHARED_PTR_DEFINITIONS(HumanoidSystem)

    /**
     * @brief 初始化（加载 URDF 中的 hardware 参数）
     *
     * ros2_control 框架在启动时调用
     * 我们在这里读取 robot.yaml 路径等参数
     */
    hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo& info) override;

    /**
     * @brief 导出状态接口
     *
     * 告诉 ros2_control：
     *   我提供哪些关节的 position / velocity / effort 状态
     */
    std::vector<hardware_interface::StateInterface> export_state_interfaces() override;

    /**
     * @brief 导出命令接口
     *
     * 告诉 ros2_control：
     *   我接受哪些关节的 position 命令
     */
    std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;

    /**
     * @brief 激活硬件
     *
     * 在这里做：
     *   RobotHardware::initAll()
     *   pingAll / clearFaultAll / configIpModeAll / enableAll / holdAll
     */
    hardware_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State& previous_state) override;

    /**
     * @brief 停用硬件
     *
     * 在这里做：
     *   disableAll / shutdownAll
     */
    hardware_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State& previous_state) override;

    /**
     * @brief 每周期读取硬件状态
     *
     * 读取所有已启用 limb 的关节位置
     * 填入 hw_positions_ 数组
     */
    hardware_interface::return_type read(const rclcpp::Time& time, const rclcpp::Duration& period) override;

    /**
     * @brief 每周期写入位置命令
     *
     * 把 hw_commands_ 数组的值发送给所有已启用 limb 的关节
     */
    hardware_interface::return_type write(const rclcpp::Time& time, const rclcpp::Duration& period) override;

private:
    /// 我们的整机硬件管理器
    std::unique_ptr<robot::RobotHardware> robot_hw_;

    /// robot.yaml 路径
    std::string robot_yaml_path_;

    /// 关节名列表（按 URDF 中 ros2_control 声明的顺序）
    std::vector<std::string> joint_names_;

    /// 状态缓冲区
    std::vector<double> hw_positions_;
    std::vector<double> hw_velocities_;
    std::vector<double> hw_efforts_;

    /// 命令缓冲区
    std::vector<double> hw_commands_;

    /// 关节名 → limb名 + limb内索引 的映射
    struct JointMapping
    {
        std::string limb_name;
        std::size_t motor_index;
    };

    std::vector<JointMapping> joint_mappings_;

    /// 构建关节映射表
    bool buildJointMappings();
};

} // namespace ros2_control
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_ROS2_CONTROL_HUMANOID_SYSTEM_HPP
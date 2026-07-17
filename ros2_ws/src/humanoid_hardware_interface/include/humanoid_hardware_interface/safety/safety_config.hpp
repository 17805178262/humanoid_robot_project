/**
 * @file    safety_config.hpp
 * @brief   安全参数配置
 * @details 可以从 YAML 加载，也可以直接在代码里设置
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_CONFIG_HPP
#define HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_CONFIG_HPP

#include <cstdint>

namespace humanoid_hardware_interface {
namespace safety {

/**
 * @brief 单个关节的安全参数
 */
struct JointSafetyConfig
{
    /// 位置软限位（弧度）
    /// 超出此范围的位置命令会被拒绝
    double pos_limit_min {-3.14};
    double pos_limit_max { 3.14};

    /// 位置软限位安全裕度（弧度）
    /// 当实际位置接近限位 margin 以内时，产生警告
    double pos_limit_margin {0.05};

    /// 最大允许速度（弧度/秒）
    /// 超过此速度时触发保护
    double max_velocity {5.0};

    /// 最大允许力矩（额定千分之一）
    /// 超过此力矩时触发保护
    int16_t max_torque {800};

    /// 最大允许位置跟踪误差（弧度）
    /// 命令位置和实际位置差超过此值时触发保护
    double max_position_error {0.5};
};

/**
 * @brief 整条肢体的安全参数
 */
struct LimbSafetyConfig
{
    /// 通信超时（毫秒）
    /// 如果某个电机超过这个时间没有响应，触发保护
    int communication_timeout_ms {500};

    /// 是否启用力矩监控
    bool enable_torque_check {true};

    /// 是否启用速度监控
    bool enable_velocity_check {true};

    /// 是否启用位置跟踪误差监控
    bool enable_position_error_check {true};
};

} // namespace safety
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_CONFIG_HPP
/**
 * @file    safety_checker.hpp
 * @brief   安全检查器（头文件）
 * @details 被调用式的安全检查器，不是独立线程
 *
 * 使用方式：
 *   在发送位置命令之前：
 *     auto result = checker.checkCommand(joint_index, target_pos);
 *     if (!result.safe) { 拒绝执行 }
 *
 *   在收到反馈之后：
 *     auto result = checker.checkFeedback(joint_index, feedback);
 *     if (!result.safe) { 触发保护 }
 *
 * 设计原则：
 *   SafetyChecker 只做检查和判断
 *   它不直接控制电机（停不停由调用者决定）
 *   它只告诉你"安不安全"
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_CHECKER_HPP
#define HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_CHECKER_HPP

#include "humanoid_hardware_interface/safety/safety_types.hpp"
#include "humanoid_hardware_interface/safety/safety_config.hpp"
#include "humanoid_hardware_interface/protocol/motor_feedback.hpp"

#include <vector>
#include <string>
#include <functional>
#include <atomic>
#include <mutex>
#include <chrono>

namespace humanoid_hardware_interface {
namespace safety {

/// 安全事件回调类型
/// 当检测到不安全事件时，调用这个回调通知上层
using SafetyEventCallback = std::function<void(const SafetyCheckResult&)>;

/**
 * @brief 安全检查器
 *
 * 一个实例对应一条肢体（一组关节）
 */
class SafetyChecker
{
public:
    /**
     * @brief 构造函数
     *
     * @param joint_names  关节名列表
     * @param joint_configs 每个关节的安全配置
     * @param limb_config   肢体级安全配置
     */
    SafetyChecker(const std::vector<std::string>& joint_names,
                  const std::vector<JointSafetyConfig>& joint_configs,
                  const LimbSafetyConfig& limb_config);

    ~SafetyChecker() = default;

    // ------------------------------------------------------------------
    // 命令检查（发命令前调用）
    // ------------------------------------------------------------------

    /**
     * @brief 检查单个关节的目标位置是否安全
     *
     * @param joint_index 关节索引
     * @param target_pos  目标位置（弧度）
     * @return 安全检查结果
     */
    SafetyCheckResult checkPositionCommand(std::size_t joint_index, double target_pos) const;

    /**
     * @brief 批量检查所有关节的目标位置
     *
     * @param target_positions 所有关节的目标位置
     * @return 第一个不安全的结果，或 ok()
     */
    SafetyCheckResult checkAllPositionCommands(
        const std::vector<double>& target_positions) const;

    // ------------------------------------------------------------------
    // 反馈检查（收到反馈后调用）
    // ------------------------------------------------------------------

    /**
     * @brief 检查单个关节的反馈是否正常
     *
     * @param joint_index 关节索引
     * @param feedback    电机反馈数据
     * @param cmd_pos     当前命令位置（用于计算跟踪误差）
     * @return 安全检查结果
     */
    SafetyCheckResult checkFeedback(std::size_t joint_index,
                                    const protocol::MotorFeedback& feedback,
                                    double cmd_pos) const;

    /**
     * @brief 批量检查所有关节的反馈
     *
     * @param feedbacks      所有关节的反馈
     * @param cmd_positions  所有关节的当前命令位置
     * @return 第一个不安全的结果，或 ok()
     */
    SafetyCheckResult checkAllFeedbacks(
        const std::vector<protocol::MotorFeedback>& feedbacks,
        const std::vector<double>& cmd_positions) const;

    // ------------------------------------------------------------------
    // 急停
    // ------------------------------------------------------------------

    /**
     * @brief 触发急停
     *
     * @param reason 急停原因
     *
     * 急停后所有检查都会返回不安全
     * 需要调用 resetEmergencyStop() 才能恢复
     */
    void triggerEmergencyStop(const std::string& reason);

    /**
     * @brief 是否处于急停状态
     */
    bool isEmergencyStopped() const;

    /**
     * @brief 重置急停状态
     *
     * 需要人工确认后才能调用
     */
    void resetEmergencyStop();

    // ------------------------------------------------------------------
    // 回调注册
    // ------------------------------------------------------------------

    /**
     * @brief 注册安全事件回调
     *
     * 当检测到不安全事件时，自动调用这个回调
     * 可以用来记录日志、发送告警等
     */
    void setEventCallback(SafetyEventCallback cb);

    // ------------------------------------------------------------------
    // 通信超时
    // ------------------------------------------------------------------

    /**
     * @brief 更新某个关节的最后通信时间
     *
     * 应该在每次收到该关节反馈时调用
     *
     * @param joint_index 关节索引
     */
    void updateLastCommTime(std::size_t joint_index);

    /**
     * @brief 检查是否有通信超时的关节
     *
     * @return 超时的关节结果，或 ok()
     */
    SafetyCheckResult checkCommunicationTimeout() const;

    // ------------------------------------------------------------------
    // 配置更新
    // ------------------------------------------------------------------

    /**
     * @brief 更新单个关节的安全配置
     */
    void updateJointConfig(std::size_t joint_index,
                           const JointSafetyConfig& config);

    /**
     * @brief 更新肢体级安全配置
     */
    void updateLimbConfig(const LimbSafetyConfig& config);

private:
    /// 触发安全事件回调
    void notifyEvent(const SafetyCheckResult& result) const;

    std::vector<std::string>      joint_names_;
    std::vector<JointSafetyConfig> joint_configs_;
    LimbSafetyConfig              limb_config_;

    std::atomic<bool>    emergency_stopped_ {false};
    std::string          emergency_reason_;

    SafetyEventCallback  event_cb_;

    // 每个关节的最后通信时间
    mutable std::mutex   comm_time_mtx_;
    std::vector<std::chrono::steady_clock::time_point> last_comm_times_;
};

} // namespace safety
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_CHECKER_HPP
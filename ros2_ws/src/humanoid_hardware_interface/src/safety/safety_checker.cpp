/**
 * @file    safety_checker.cpp
 * @brief   安全检查器（实现）
 */

#include "humanoid_hardware_interface/safety/safety_checker.hpp"

#include <iostream>
#include <sstream>
#include <cmath>

namespace humanoid_hardware_interface {
namespace safety {

// ==========================================================================
// 构造函数
// ==========================================================================

SafetyChecker::SafetyChecker(
    const std::vector<std::string>& joint_names,
    const std::vector<JointSafetyConfig>& joint_configs,
    const LimbSafetyConfig& limb_config)
    : joint_names_(joint_names)
    , joint_configs_(joint_configs)
    , limb_config_(limb_config)
{
    // 初始化通信时间戳
    auto now = std::chrono::steady_clock::now();
    last_comm_times_.resize(joint_names_.size(), now);
}

// ==========================================================================
// 命令检查
// ==========================================================================
SafetyCheckResult SafetyChecker::checkPositionCommand(
    std::size_t joint_index,
    double target_pos) const
{
    // 急停状态下一律不安全
    if (emergency_stopped_.load()) {
        return SafetyCheckResult::violation(
            SafetyEvent::EMERGENCY_STOP,
            joint_index < joint_names_.size() ? joint_names_[joint_index] : "unknown",
            "急停状态，拒绝所有命令。原因: " + emergency_reason_);
    }

    // 索引越界检查
    if (joint_index >= joint_configs_.size()) {
        return SafetyCheckResult::violation(
            SafetyEvent::POSITION_LIMIT,
            "unknown",
            "关节索引越界: " + std::to_string(joint_index));
    }

    const auto& cfg = joint_configs_[joint_index];
    const auto& name = joint_names_[joint_index];

    // 位置软限位检查
    if (target_pos < cfg.pos_limit_min || target_pos > cfg.pos_limit_max) {
        std::ostringstream oss;
        oss << "目标位置 " << target_pos << " rad 超出软限位 ["
            << cfg.pos_limit_min << ", " << cfg.pos_limit_max << "]";

        auto result = SafetyCheckResult::violation(
            SafetyEvent::POSITION_LIMIT, name, oss.str());

        notifyEvent(result);
        return result;
    }

    // 接近限位警告（不阻止，只提醒）
    if (target_pos < cfg.pos_limit_min + cfg.pos_limit_margin) {
        std::cout << "[SafetyChecker] 警告: " << name
                  << " 接近下限位，目标=" << target_pos
                  << " 下限=" << cfg.pos_limit_min << std::endl;
    }
    if (target_pos > cfg.pos_limit_max - cfg.pos_limit_margin) {
        std::cout << "[SafetyChecker] 警告: " << name
                  << " 接近上限位，目标=" << target_pos
                  << " 上限=" << cfg.pos_limit_max << std::endl;
    }

    return SafetyCheckResult::ok();
}

SafetyCheckResult SafetyChecker::checkAllPositionCommands(
    const std::vector<double>& target_positions) const
{
    if (target_positions.size() != joint_configs_.size()) {
        return SafetyCheckResult::violation(
            SafetyEvent::POSITION_LIMIT,
            "all",
            "目标位置数量不匹配: " + std::to_string(target_positions.size())
            + " vs " + std::to_string(joint_configs_.size()));
    }

    for (std::size_t i = 0; i < target_positions.size(); ++i) {
        auto result = checkPositionCommand(i, target_positions[i]);
        if (!result.safe) {
            return result;
        }
    }

    return SafetyCheckResult::ok();
}

// ==========================================================================
// 反馈检查
// ==========================================================================
SafetyCheckResult SafetyChecker::checkFeedback(
    std::size_t joint_index,
    const protocol::MotorFeedback& feedback,
    double cmd_pos) const
{
    // 急停检查
    if (emergency_stopped_.load()) {
        return SafetyCheckResult::violation(
            SafetyEvent::EMERGENCY_STOP,
            joint_index < joint_names_.size() ? joint_names_[joint_index] : "unknown",
            "急停状态");
    }

    if (joint_index >= joint_configs_.size()) {
        return SafetyCheckResult::ok();
    }

    const auto& cfg = joint_configs_[joint_index];
    const auto& name = joint_names_[joint_index];

    // 电机错误码检查
    if (feedback.error_code != 0) {
        std::ostringstream oss;
        oss << "电机报告错误: " << feedback.errorString();

        auto result = SafetyCheckResult::violation(
            SafetyEvent::MOTOR_ERROR, name, oss.str());

        notifyEvent(result);
        return result;
    }

    // 速度检查
    if (limb_config_.enable_velocity_check) {
        if (std::abs(feedback.velocity) > cfg.max_velocity) {
            std::ostringstream oss;
            oss << "速度超限: " << feedback.velocity
                << " rad/s，阈值=" << cfg.max_velocity;

            auto result = SafetyCheckResult::violation(
                SafetyEvent::VELOCITY_LIMIT, name, oss.str());

            notifyEvent(result);
            return result;
        }
    }

    // 力矩检查
    if (limb_config_.enable_torque_check) {
        if (std::abs(feedback.torque) > cfg.max_torque) {
            std::ostringstream oss;
            oss << "力矩超限: " << feedback.torque
                << "，阈值=" << cfg.max_torque;

            auto result = SafetyCheckResult::violation(
                SafetyEvent::TORQUE_LIMIT, name, oss.str());

            notifyEvent(result);
            return result;
        }
    }

    // 位置跟踪误差检查
    if (limb_config_.enable_position_error_check) {
        double error = std::abs(feedback.position - cmd_pos);
        if (error > cfg.max_position_error) {
            std::ostringstream oss;
            oss << "位置跟踪误差过大: " << error
                << " rad，阈值=" << cfg.max_position_error
                << " 命令=" << cmd_pos
                << " 实际=" << feedback.position;

            auto result = SafetyCheckResult::violation(
                SafetyEvent::POSITION_LIMIT, name, oss.str());

            notifyEvent(result);
            return result;
        }
    }

    return SafetyCheckResult::ok();
}

SafetyCheckResult SafetyChecker::checkAllFeedbacks(
    const std::vector<protocol::MotorFeedback>& feedbacks,
    const std::vector<double>& cmd_positions) const
{
    std::size_t count = std::min(feedbacks.size(), cmd_positions.size());
    count = std::min(count, joint_configs_.size());

    for (std::size_t i = 0; i < count; ++i) {
        auto result = checkFeedback(i, feedbacks[i], cmd_positions[i]);
        if (!result.safe) {
            return result;
        }
    }

    return SafetyCheckResult::ok();
}

// ==========================================================================
// 急停
// ==========================================================================
void SafetyChecker::triggerEmergencyStop(const std::string& reason)
{
    emergency_stopped_.store(true);
    emergency_reason_ = reason;

    std::cerr << "[SafetyChecker] ⚠️ 急停触发！原因: " << reason << std::endl;

    SafetyCheckResult result;
    result.safe = false;
    result.event = SafetyEvent::EMERGENCY_STOP;
    result.message = "急停: " + reason;
    notifyEvent(result);
}

bool SafetyChecker::isEmergencyStopped() const
{
    return emergency_stopped_.load();
}

void SafetyChecker::resetEmergencyStop()
{
    emergency_stopped_.store(false);
    emergency_reason_.clear();
    std::cout << "[SafetyChecker] 急停已重置" << std::endl;
}

// ==========================================================================
// 回调
// ==========================================================================
void SafetyChecker::setEventCallback(SafetyEventCallback cb)
{
    event_cb_ = std::move(cb);
}

// ==========================================================================
// 通信超时
// ==========================================================================
void SafetyChecker::updateLastCommTime(std::size_t joint_index)
{
    std::lock_guard<std::mutex> lock(comm_time_mtx_);
    if (joint_index < last_comm_times_.size()) {
        last_comm_times_[joint_index] = std::chrono::steady_clock::now();
    }
}

SafetyCheckResult SafetyChecker::checkCommunicationTimeout() const
{
    std::lock_guard<std::mutex> lock(comm_time_mtx_);

    auto now = std::chrono::steady_clock::now();
    auto timeout = std::chrono::milliseconds(limb_config_.communication_timeout_ms);

    for (std::size_t i = 0; i < last_comm_times_.size(); ++i) {
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - last_comm_times_[i]);

        if (elapsed > timeout) {
            std::ostringstream oss;
            oss << "通信超时: " << elapsed.count()
                << " ms，阈值=" << limb_config_.communication_timeout_ms
                << " ms";

            auto result = SafetyCheckResult::violation(
                SafetyEvent::COMMUNICATION_TIMEOUT,
                i < joint_names_.size() ? joint_names_[i] : "unknown",
                oss.str());

            return result;
        }
    }

    return SafetyCheckResult::ok();
}

// ==========================================================================
// 配置更新
// ==========================================================================
void SafetyChecker::updateJointConfig(std::size_t joint_index,
                                       const JointSafetyConfig& config)
{
    if (joint_index < joint_configs_.size()) {
        joint_configs_[joint_index] = config;
    }
}

void SafetyChecker::updateLimbConfig(const LimbSafetyConfig& config)
{
    limb_config_ = config;
}

// ==========================================================================
// 内部
// ==========================================================================
void SafetyChecker::notifyEvent(const SafetyCheckResult& result) const
{
    if (event_cb_) {
        event_cb_(result);
    }
}

} // namespace safety
} // namespace humanoid_hardware_interface
/**
 * @file    limb_controller.cpp
 * @brief   肢体级控制器（实现）
 *
 * @details 实现 LimbController 的所有成员函数。
 *
 * 实时性优化：
 *   - feedback_cache_ 在 init() 时预分配，checkFeedbackSafety() 复用，
 *     避免控制周期内的堆分配
 *
 * 降级运行策略：
 *   - 单个电机 FAULT/OFFLINE → 跳过，不影响其他电机
 *   - 所有电机都失败 → limb 不可用，返回 false
 *   - anyFault() 只有在全部电机 FAULT 或急停时才返回 true
 */

#include "humanoid_hardware_interface/limb/limb_controller.hpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <algorithm>

namespace humanoid_hardware_interface {
namespace limb {

// ==========================================================================
// 构造 / 析构
// ==========================================================================

LimbController::LimbController(const Config& config)
    : config_(config)
{
    std::cout << "[LimbController:" << config_.limb_name
              << "] 创建完成，电机数=" << config_.motors.size()
              << std::endl;
}

LimbController::~LimbController()
{
    shutdown();
}

// ==========================================================================
// 生命周期接口
// ==========================================================================

bool LimbController::init()
{
    if (initialized_.load()) {
        std::cout << "[LimbController:" << config_.limb_name
                  << "] 已经初始化过了" << std::endl;
        return true;
    }

    std::cout << "[LimbController:" << config_.limb_name
              << "] 初始化开始..." << std::endl;

    // ------------------------------------------------------------------
    // 1. CAN 接口系统级准备（slcand + ip link up）
    // ------------------------------------------------------------------
    auto br = bringup_.prepare(config_.can_config);
    if (!br.success) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] Bringup 失败: " << br.message << std::endl;
        return false;
    }

    // ------------------------------------------------------------------
    // 2. 创建 CanBus
    // ------------------------------------------------------------------
    hal::CanBus::Config bus_cfg;
    bus_cfg.device_index = config_.can_device_index;
    bus_cfg.baudrate     = config_.can_config.bitrate / 1000;
    bus_cfg.name         = config_.limb_name;

    bus_ = std::make_unique<hal::CanBus>(bus_cfg);

    // ------------------------------------------------------------------
    // 3. 创建 MotorDriver（赋 joint_index，供 SafetyChecker 通信时间戳更新使用）
    // ------------------------------------------------------------------
    drivers_.clear();
    drivers_.reserve(config_.motors.size());

    for (std::size_t i = 0; i < config_.motors.size(); ++i) {
        auto mcfg = config_.motors[i];
        mcfg.joint_index = i;
        drivers_.push_back(
            std::make_unique<driver::MotorDriver>(mcfg, *bus_));
    }

    // ------------------------------------------------------------------
    // 4. 注册 CAN 帧接收回调
    //    所有帧广播给每个 MotorDriver，内部按 COB-ID 过滤
    // ------------------------------------------------------------------
    bus_->setRecvCb([this](const hal::CanFrame& frame) {
        for (auto& d : drivers_) {
            d->onFrame(frame);
        }
    });

    // ------------------------------------------------------------------
    // 5. 打开 CAN 总线
    // ------------------------------------------------------------------
    if (!bus_->open()) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] CanBus::open() 失败" << std::endl;
        bus_.reset();
        drivers_.clear();
        return false;
    }

    std::cout << "[LimbController:" << config_.limb_name
              << "] 总线打开成功，等待稳定 "
              << config_.bus_warmup_ms << " ms..." << std::endl;

    std::this_thread::sleep_for(
        std::chrono::milliseconds(config_.bus_warmup_ms));

    // ------------------------------------------------------------------
    // 6. 创建 SafetyChecker 并注入到各 MotorDriver
    // ------------------------------------------------------------------
    buildSafetyChecker();

    // ------------------------------------------------------------------
    // 7. 预分配缓存（在 initialized_ 置 true 之前完成）
    //    - last_cmd_positions_：命令位置缓存
    //    - feedback_cache_：反馈缓存（避免 checkFeedbackSafety 堆分配）
    // ------------------------------------------------------------------
    last_cmd_positions_.resize(drivers_.size(), 0.0);
    feedback_cache_.resize(drivers_.size());

    initialized_.store(true);

    std::cout << "[LimbController:" << config_.limb_name
              << "] 初始化完成 ✅" << std::endl;

    return true;
}

void LimbController::shutdown()
{
    if (!initialized_.load()) {
        return;
    }

    std::cout << "[LimbController:" << config_.limb_name
              << "] 关闭开始..." << std::endl;

    disableAll();

    if (bus_) {
        bus_->close();
        bus_.reset();
    }

    drivers_.clear();
    safety_checker_.reset();

    initialized_.store(false);

    std::cout << "[LimbController:" << config_.limb_name
              << "] 已关闭" << std::endl;
}

// ==========================================================================
// 组级操作
// ==========================================================================

bool LimbController::pingAll()
{
    if (!initialized_.load()) return false;

    std::cout << "[LimbController:" << config_.limb_name
              << "] ping 所有电机..." << std::endl;

    bool all_ok = true;
    for (auto& d : drivers_) {
        bool ok = d->ping();
        std::cout << "  " << d->getName() << ": "
                  << (ok ? "ONLINE" : "OFFLINE") << std::endl;
        if (!ok) all_ok = false;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    return all_ok;
}

bool LimbController::clearFaultAll()
{
    if (!initialized_.load()) return false;

    std::cout << "[LimbController:" << config_.limb_name
              << "] 清除所有电机故障..." << std::endl;

    if (safety_checker_ && safety_checker_->isEmergencyStopped()) {
        safety_checker_->resetEmergencyStop();
    }

    for (auto& d : drivers_) {
        if (!d->clearFault()) {
            std::cerr << "  clearFault 失败: " << d->getName() << std::endl;
            return false;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return true;
}

bool LimbController::configIpModeAll(int period_ms)
{
    if (!initialized_.load()) return false;

    std::cout << "[LimbController:" << config_.limb_name
              << "] 配置所有电机为 IP 模式，period=" << period_ms
              << "ms..." << std::endl;

    for (auto& d : drivers_) {
        if (!d->configIpMode(period_ms)) {
            std::cerr << "  configIpMode 失败: " << d->getName() << std::endl;
            return false;
        }
    }

    return true;
}

bool LimbController::enableAll()
{
    if (!initialized_.load()) return false;

    if (safety_checker_ && safety_checker_->isEmergencyStopped()) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] enableAll 失败：处于急停状态" << std::endl;
        return false;
    }

    std::cout << "[LimbController:" << config_.limb_name
              << "] 使能所有电机..." << std::endl;

    for (auto& d : drivers_) {
        if (!d->enable()) {
            std::cerr << "  enable 失败: " << d->getName() << std::endl;
            return false;
        }
        std::cout << "  " << d->getName() << " ENABLED" << std::endl;
    }

    return true;
}

bool LimbController::disableAll()
{
    if (!initialized_.load()) return true;

    bool all_ok = true;
    for (auto& d : drivers_) {
        if (d->isEnabled()) {
            if (!d->disable()) {
                all_ok = false;
            }
        }
    }
    return all_ok;
}

// ==========================================================================
// 状态读取
// ==========================================================================

bool LimbController::readAllPositions(std::vector<double>& positions)
{
    if (!initialized_.load()) return false;

    positions.clear();
    positions.resize(drivers_.size(), 0.0);

    for (std::size_t i = 0; i < drivers_.size(); ++i) {
        if (!drivers_[i]->readActualPosition(positions[i])) {
            std::cerr << "  读取位置失败: " << drivers_[i]->getName()
                      << std::endl;
            return false;
        }
    }

    return true;
}

bool LimbController::anyFault() const
{
    // 急停状态直接视为不可用
    if (safety_checker_ && safety_checker_->isEmergencyStopped()) {
        return true;
    }

    int total       = 0;
    int fault_count = 0;

    for (const auto& d : drivers_) {
        ++total;
        if (d->getStatus() == driver::MotorStatus::FAULT) {
            ++fault_count;
        }
    }

    // 部分故障 → 允许降级运行，返回 false
    // 全部故障 → limb 不可用，返回 true
    if (fault_count > 0 && fault_count < total) {
        return false;
    }

    return (fault_count == total && total > 0);
}

bool LimbController::checkFeedbackSafety()
{
    if (!initialized_.load()) {
        return false;
    }

    if (!safety_checker_) {
        return true;
    }

    if (last_cmd_positions_.size() != drivers_.size()) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] checkFeedbackSafety 失败："
                  << "last_cmd_positions_.size()=" << last_cmd_positions_.size()
                  << " drivers_.size()=" << drivers_.size()
                  << std::endl;
        return false;
    }

    // ------------------------------------------------------------------
    // 收集 feedback（使用预分配缓存，无堆分配）
    // ------------------------------------------------------------------
    for (std::size_t i = 0; i < drivers_.size(); ++i) {
        feedback_cache_[i] = drivers_[i]->getFeedback();
    }

    // ------------------------------------------------------------------
    // 逐电机检查，跳过故障/离线/未初始化的电机
    // ------------------------------------------------------------------
    for (std::size_t i = 0; i < drivers_.size(); ++i) {
        const auto status = drivers_[i]->getStatus();

        if (status == driver::MotorStatus::FAULT        ||
            status == driver::MotorStatus::OFFLINE       ||
            status == driver::MotorStatus::UNINITIALIZED) {
            continue;
        }

        const auto result = safety_checker_->checkFeedback(
            i, feedback_cache_[i], last_cmd_positions_[i]);

        if (!result.safe) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] 反馈安全检查失败: "
                      << safety::safetyEventToString(result.event)
                      << " 关节=" << result.joint_name
                      << " 原因=" << result.message
                      << std::endl;
            return false;
        }
    }

    return true;
}

bool LimbController::hasCommunicationTimeout() const
{
    if (!safety_checker_) {
        return false;
    }
    return !safety_checker_->checkCommunicationTimeout().safe;
}

// ==========================================================================
// 运动控制
// ==========================================================================

bool LimbController::holdCurrentPositionAll(int hold_ms)
{
    std::vector<double> current_pos;
    if (!readAllPositions(current_pos)) {
        return false;
    }

    last_cmd_positions_ = current_pos;

    std::cout << "[LimbController:" << config_.limb_name
              << "] 保持当前位置 " << hold_ms << " ms..." << std::endl;

    for (int t = 0; t < hold_ms; t += config_.control_period_ms) {
        if (!safeSendAllPositions(current_pos)) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] holdCurrentPositionAll 发送失败" << std::endl;
            printDiagnostics();
            return false;
        }

        if (t % 100 == 0 && anyFault()) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] holdCurrentPositionAll 检测到 FAULT" << std::endl;
            printDiagnostics();
            return false;
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(config_.control_period_ms));
    }

    return true;
}

bool LimbController::moveAll(const std::vector<double>& target_positions,
                             int move_ms)
{
    if (!checkVectorSize(target_positions, "target_positions")) {
        return false;
    }

    std::vector<double> start_positions;
    if (!readAllPositions(start_positions)) {
        return false;
    }

    std::vector<double> safe_targets = clampToLimits(target_positions);

    if (safety_checker_) {
        const auto result =
            safety_checker_->checkAllPositionCommands(safe_targets);
        if (!result.safe) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] moveAll 安全检查失败: " << result.message
                      << std::endl;
            return false;
        }
    }

    std::cout << "[LimbController:" << config_.limb_name
              << "] 插值运动，时长 " << move_ms << " ms..." << std::endl;

    for (int t = 0; t <= move_ms; t += config_.control_period_ms) {
        if (anyFault()) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] moveAll 检测到 FAULT，中止运动" << std::endl;
            printDiagnostics();
            return false;
        }

        const double alpha =
            static_cast<double>(t) / static_cast<double>(move_ms);

        std::vector<double> cmd(start_positions.size(), 0.0);
        for (std::size_t i = 0; i < cmd.size(); ++i) {
            cmd[i] = start_positions[i] +
                     alpha * (safe_targets[i] - start_positions[i]);
        }

        if (!safeSendAllPositions(cmd)) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] moveAll 发送失败" << std::endl;
            printDiagnostics();
            return false;
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(config_.control_period_ms));
    }

    return true;
}

bool LimbController::moveByOffsetAll(const std::vector<double>& offsets,
                                     int move_ms)
{
    if (!checkVectorSize(offsets, "offsets")) {
        return false;
    }

    std::vector<double> current_pos;
    if (!readAllPositions(current_pos)) {
        return false;
    }

    std::vector<double> target(current_pos.size(), 0.0);
    for (std::size_t i = 0; i < current_pos.size(); ++i) {
        target[i] = current_pos[i] + offsets[i];
    }

    return moveAll(clampToLimits(target), move_ms);
}

// ==========================================================================
// 急停接口
// ==========================================================================

void LimbController::emergencyStop(const std::string& reason)
{
    std::cerr << "[LimbController:" << config_.limb_name
              << "] 急停触发: " << reason << std::endl;

    if (safety_checker_) {
        safety_checker_->triggerEmergencyStop(reason);
    }

    disableAll();
}

bool LimbController::isEmergencyStopped() const
{
    if (safety_checker_) {
        return safety_checker_->isEmergencyStopped();
    }
    return false;
}

void LimbController::resetEmergencyStop()
{
    if (safety_checker_) {
        safety_checker_->resetEmergencyStop();
    }
}

// ==========================================================================
// ROS2 接口
// ==========================================================================

bool LimbController::sendJointGroupCommand(
    const std::vector<double>& positions)
{
    if (!initialized_.load()) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] sendJointGroupCommand 失败：未初始化" << std::endl;
        return false;
    }

    if (isEmergencyStopped()) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] sendJointGroupCommand 失败：当前处于急停状态"
                  << std::endl;
        return false;
    }

    return safeSendAllPositions(positions);
}

// ==========================================================================
// 诊断接口
// ==========================================================================

void LimbController::printDiagnostics()
{
    if (!initialized_.load()) {
        std::cout << "[LimbController:" << config_.limb_name
                  << "] 未初始化" << std::endl;
        return;
    }

    std::cout << "\n[LimbController:" << config_.limb_name
              << "] 诊断信息：" << std::endl;

    if (safety_checker_ && safety_checker_->isEmergencyStopped()) {
        std::cout << "  当前处于急停状态" << std::endl;
    }

    for (auto& d : drivers_) {
        uint16_t sw   = 0;
        uint16_t err  = 0;
        int8_t   mode = 0;
        double   pos  = 0.0;
        int16_t  tau  = 0;

        const bool ok_sw   = d->readStatusWord(sw);
        const bool ok_err  = d->readErrorCode(err);
        const bool ok_mode = d->readOperateMode(mode);
        const bool ok_pos  = d->readActualPosition(pos);
        const bool ok_tau  = d->readActualTorque(tau);

        std::cout << "  [" << d->getName() << "]"
                  << " status=";
        ok_sw ? (std::cout << "0x" << std::hex << sw << std::dec)
              : (std::cout << "READ_FAIL");

        std::cout << " err=";
        ok_err ? (std::cout << "0x" << std::hex << err << std::dec)
               : (std::cout << "READ_FAIL");

        std::cout << " mode=";
        ok_mode ? (std::cout << static_cast<int>(mode))
                : (std::cout << "READ_FAIL");

        std::cout << " pos=";
        ok_pos ? (std::cout << std::fixed << std::setprecision(6) << pos << "rad")
               : (std::cout << "READ_FAIL");

        std::cout << " tau=";
        ok_tau ? (std::cout << tau)
               : (std::cout << "READ_FAIL");

        std::cout << " driver_status="
                  << driver::motorStatusToString(d->getStatus())
                  << std::endl;
    }
}

std::string LimbController::getLastFailedJoint() const
{
    std::lock_guard<std::mutex> lock(last_failure_mtx_);
    return last_failed_joint_;
}

std::string LimbController::getLastFailureReason() const
{
    std::lock_guard<std::mutex> lock(last_failure_mtx_);
    return last_failure_reason_;
}

// ==========================================================================
// 基本信息查询
// ==========================================================================

driver::MotorDriver* LimbController::getMotor(std::size_t index)
{
    if (index >= drivers_.size()) return nullptr;
    return drivers_[index].get();
}

const driver::MotorDriver* LimbController::getMotor(std::size_t index) const
{
    if (index >= drivers_.size()) return nullptr;
    return drivers_[index].get();
}

// ==========================================================================
// 内部辅助函数
// ==========================================================================

bool LimbController::safeSendAllPositions(const std::vector<double>& positions)
{
    if (!checkVectorSize(positions, "positions")) {
        return false;
    }

    // ------------------------------------------------------------------
    // 1. 整体位置命令安全检查
    // ------------------------------------------------------------------
    if (safety_checker_) {
        const auto result =
            safety_checker_->checkAllPositionCommands(positions);
        if (!result.safe) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] 安全检查拒绝: " << result.message << std::endl;
            emergencyStop("位置命令不安全: " + result.message);
            return false;
        }
    }

    // ------------------------------------------------------------------
    // 2. 逐电机发送（跳过故障/离线电机）
    // ------------------------------------------------------------------
    const int total_motors = static_cast<int>(drivers_.size());
    int skipped_motors     = 0;
    int failed_motors      = 0;
    int success_motors     = 0;

    for (std::size_t i = 0; i < drivers_.size(); ++i) {
        const auto status = drivers_[i]->getStatus();

        if (status == driver::MotorStatus::FAULT        ||
            status == driver::MotorStatus::OFFLINE       ||
            status == driver::MotorStatus::UNINITIALIZED) {
            ++skipped_motors;
            continue;
        }

        if (!drivers_[i]->sendPosition(positions[i])) {
            const std::string joint_name = drivers_[i]->getName();
            const std::string reason =
                drivers_[i]->getLastSendErrorMessage().empty()
                    ? "sendPosition 返回 false"
                    : drivers_[i]->getLastSendErrorMessage();

            {
                std::lock_guard<std::mutex> lock(last_failure_mtx_);
                last_failed_joint_   = joint_name;
                last_failure_reason_ = reason;
            }

            std::cerr << "[LimbController:" << config_.limb_name
                      << "] sendPosition 失败: " << joint_name
                      << " 原因: " << reason << std::endl;

            ++failed_motors;
        } else {
            ++success_motors;
        }
    }

    // ------------------------------------------------------------------
    // 3. 判定 limb 是否仍然可用
    // ------------------------------------------------------------------
    if (success_motors == 0 && failed_motors > 0) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] 所有可用电机都发送失败"
                  << " (total=" << total_motors
                  << " skipped=" << skipped_motors
                  << " failed=" << failed_motors << ")" << std::endl;
        return false;
    }

    if (failed_motors > 0) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] 部分电机发送失败，降级运行"
                  << " (success=" << success_motors
                  << " failed=" << failed_motors
                  << " skipped=" << skipped_motors << ")" << std::endl;
    }

    // ------------------------------------------------------------------
    // 4. 更新命令位置记录（用于跟踪误差检查）
    // ------------------------------------------------------------------
    last_cmd_positions_ = positions;

    return true;
}

bool LimbController::checkVectorSize(const std::vector<double>& vec,
                                     const std::string& name) const
{
    if (vec.size() != drivers_.size()) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] " << name << ".size()=" << vec.size()
                  << " 但驱动数=" << drivers_.size() << std::endl;
        return false;
    }
    return true;
}

std::vector<double> LimbController::clampToLimits(
    const std::vector<double>& targets) const
{
    std::vector<double> safe = targets;

    for (std::size_t i = 0; i < safe.size(); ++i) {
        const auto& cfg = drivers_[i]->getConfig();
        safe[i] = std::clamp(safe[i], cfg.pos_limit_min, cfg.pos_limit_max);
    }

    return safe;
}

void LimbController::buildSafetyChecker()
{
    std::vector<std::string>               joint_names;
    std::vector<safety::JointSafetyConfig> joint_safety_configs;

    joint_names.reserve(config_.motors.size());
    joint_safety_configs.reserve(config_.motors.size());

    for (const auto& mcfg : config_.motors) {
        joint_names.push_back(mcfg.name);

        safety::JointSafetyConfig sc;
        sc.pos_limit_min      = mcfg.pos_limit_min;
        sc.pos_limit_max      = mcfg.pos_limit_max;
        sc.pos_limit_margin   = 0.05;   ///< 接近限位 0.05 rad 时警告
        sc.max_velocity       = 5.0;    ///< 速度上限（弧度/秒）
        sc.max_torque         = 2000;   ///< 力矩上限（额定千分之一，已放宽）
        sc.max_position_error = 0.5;    ///< 跟踪误差上限（弧度）

        joint_safety_configs.push_back(sc);
    }

    safety_checker_ = std::make_unique<safety::SafetyChecker>(
        joint_names,
        joint_safety_configs,
        config_.safety_config);

    safety_checker_->setEventCallback(
        [this](const safety::SafetyCheckResult& result)
        {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] 安全事件: "
                      << safety::safetyEventToString(result.event)
                      << " 关节=" << result.joint_name
                      << " 原因=" << result.message
                      << std::endl;
        });

    // 注入 SafetyChecker 指针到每个 MotorDriver
    // 这样 MotorDriver 收到 TPDO 时能直接更新通信时间戳
    for (auto& driver : drivers_) {
        driver->setSafetyChecker(safety_checker_.get());
    }

    std::cout << "[LimbController:" << config_.limb_name
              << "] SafetyChecker 已创建并注入到所有电机驱动" << std::endl;
}

} // namespace limb
} // namespace humanoid_hardware_interface
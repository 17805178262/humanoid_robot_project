/**
 * @file    limb_controller.cpp
 * @brief   肢体级控制器（实现）
 * @details 第二版：集成 SafetyChecker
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
// buildSafetyChecker
// ==========================================================================
void LimbController::buildSafetyChecker()
{
    // 从 MotorDriver::Config 自动提取关节名和安全参数
    // 这样安全层的限位和驱动层的限位是同一套

    std::vector<std::string> joint_names;
    std::vector<safety::JointSafetyConfig> joint_safety_configs;

    joint_names.reserve(config_.motors.size());
    joint_safety_configs.reserve(config_.motors.size());

    for (const auto& mcfg : config_.motors) {
        joint_names.push_back(mcfg.name);

        safety::JointSafetyConfig sc;
        sc.pos_limit_min     = mcfg.pos_limit_min;
        sc.pos_limit_max     = mcfg.pos_limit_max;
        sc.pos_limit_margin  = 0.05;         // 接近限位 0.05 rad 时警告
        sc.max_velocity      = 5.0;          // 默认速度上限
        sc.max_torque        = 800;          // 默认力矩上限
        sc.max_position_error = 0.5;         // 默认跟踪误差上限

        joint_safety_configs.push_back(sc);
    }

    safety_checker_ = std::make_unique<safety::SafetyChecker>(
        joint_names,
        joint_safety_configs,
        config_.safety_config);

    // 注册安全事件回调：打印到 stderr
    safety_checker_->setEventCallback(
        [this](const safety::SafetyCheckResult& result)
        {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] ⚠️ 安全事件: "
                      << safety::safetyEventToString(result.event)
                      << " 关节=" << result.joint_name
                      << " 原因=" << result.message
                      << std::endl;
        });

    std::cout << "[LimbController:" << config_.limb_name
              << "] SafetyChecker 已创建" << std::endl;
}

// ==========================================================================
// init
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

    // 1. Bringup
    auto br = bringup_.prepare(config_.can_config);
    if (!br.success) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] Bringup 失败: " << br.message << std::endl;
        return false;
    }

    // 2. 创建 CanBus
    hal::CanBus::Config bus_cfg;
    bus_cfg.device_index = config_.can_device_index;
    bus_cfg.baudrate     = config_.can_config.bitrate / 1000;
    bus_cfg.name         = config_.limb_name;

    bus_ = std::make_unique<hal::CanBus>(bus_cfg);

    // 3. 创建 MotorDrivers
    drivers_.clear();
    drivers_.reserve(config_.motors.size());

    for (const auto& mcfg : config_.motors) {
        drivers_.push_back(
            std::make_unique<driver::MotorDriver>(mcfg, *bus_));
    }

    // 4. 注册回调
    bus_->setRecvCb([this](const hal::CanFrame& frame)
    {
        for (auto& d : drivers_) {
            d->onFrame(frame);
        }
    });

    // 5. 打开总线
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

    // 6. 创建 SafetyChecker（从 MotorDriver::Config 自动复用限位）
    buildSafetyChecker();

    // 7. 初始化命令位置记录
    last_cmd_positions_.resize(drivers_.size(), 0.0);

    initialized_.store(true);

    std::cout << "[LimbController:" << config_.limb_name
              << "] 初始化完成 ✅" << std::endl;
    return true;
}

// ==========================================================================
// shutdown
// ==========================================================================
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

    // 同时重置急停状态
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
              << "] 配置所有电机为 IP 模式..." << std::endl;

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

    // 急停状态下不允许使能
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
    // 急停也算 fault 状态
    if (safety_checker_ && safety_checker_->isEmergencyStopped()) {
        return true;
    }

    for (const auto& d : drivers_) {
        if (d->getStatus() == driver::MotorStatus::FAULT) {
            return true;
        }
    }
    return false;
}

void LimbController::printDiagnostics()
{
    if (!initialized_.load()) {
        std::cout << "[LimbController:" << config_.limb_name
                  << "] 未初始化" << std::endl;
        return;
    }

    std::cout << "\n[LimbController:" << config_.limb_name
              << "] 诊断信息：" << std::endl;

    // 急停状态提示
    if (safety_checker_ && safety_checker_->isEmergencyStopped()) {
        std::cout << "  ⚠️ 当前处于急停状态" << std::endl;
    }

    for (auto& d : drivers_) {
        uint16_t sw   = 0;
        uint16_t err  = 0;
        int8_t   mode = 0;
        double   pos  = 0.0;
        int16_t  tau  = 0;

        bool ok_sw   = d->readStatusWord(sw);
        bool ok_err  = d->readErrorCode(err);
        bool ok_mode = d->readOperateMode(mode);
        bool ok_pos  = d->readActualPosition(pos);
        bool ok_tau  = d->readActualTorque(tau);

        std::cout << "  [" << d->getName() << "] "
                  << "status=";
        if (ok_sw)   std::cout << "0x" << std::hex << sw << std::dec;
        else         std::cout << "READ_FAIL";

        std::cout << " err=";
        if (ok_err)  std::cout << "0x" << std::hex << err << std::dec;
        else         std::cout << "READ_FAIL";

        std::cout << " mode=";
        if (ok_mode) std::cout << static_cast<int>(mode);
        else         std::cout << "READ_FAIL";

        std::cout << " pos=";
        if (ok_pos)  std::cout << std::fixed << std::setprecision(6) << pos << "rad";
        else         std::cout << "READ_FAIL";

        std::cout << " tau=";
        if (ok_tau)  std::cout << tau;
        else         std::cout << "READ_FAIL";

        std::cout << " driver_status="
                  << driver::motorStatusToString(d->getStatus())
                  << std::endl;
    }
}

// ==========================================================================
// 组运动
// ==========================================================================
bool LimbController::holdCurrentPositionAll(int hold_ms)
{
    std::vector<double> current_pos;
    if (!readAllPositions(current_pos)) {
        return false;
    }

    // 更新命令位置记录
    last_cmd_positions_ = current_pos;

    std::cout << "[LimbController:" << config_.limb_name << "] 保持当前位置 " << hold_ms << " ms..." << std::endl;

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

    // 先做整体安全检查
    if (safety_checker_) {
        auto result = safety_checker_->checkAllPositionCommands(safe_targets);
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
            cmd[i] = start_positions[i]
                   + alpha * (safe_targets[i] - start_positions[i]);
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

    target = clampToLimits(target);

    return moveAll(target, move_ms);
}

// ==========================================================================
// 急停接口
// ==========================================================================
void LimbController::emergencyStop(const std::string& reason)
{
    std::cerr << "[LimbController:" << config_.limb_name
              << "] ⚠️ 急停触发: " << reason << std::endl;

    // 设置安全检查器急停状态
    if (safety_checker_) {
        safety_checker_->triggerEmergencyStop(reason);
    }

    // 立即失能所有电机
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
// 基本信息
// ==========================================================================
driver::MotorDriver* LimbController::getMotor(std::size_t index)
{
    if (index >= drivers_.size()) {
        return nullptr;
    }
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

    // 1. 位置命令安全检查
    if (safety_checker_) {
        auto result = safety_checker_->checkAllPositionCommands(positions);
        if (!result.safe) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] 安全检查拒绝: " << result.message
                      << std::endl;
            // 触发急停
            emergencyStop("位置命令不安全: " + result.message);
            return false;
        }
    }

    // 2. 发送命令
    bool all_ok = true;
    for (std::size_t i = 0; i < drivers_.size(); ++i) {
        if (!drivers_[i]->sendPosition(positions[i])) {
            std::cerr << "[LimbController:" << config_.limb_name
                      << "] sendPosition 失败: "
                      << drivers_[i]->getName() << std::endl;
            all_ok = false;
        }
    }

    // 3. 更新命令位置记录（用于反馈时的跟踪误差检查）
    last_cmd_positions_ = positions;

    return all_ok;
}

bool LimbController::checkVectorSize(const std::vector<double>& vec,
                                     const std::string& name) const
{
    if (vec.size() != drivers_.size()) {
        std::cerr << "[LimbController:" << config_.limb_name
                  << "] " << name << ".size() = " << vec.size()
                  << "，但驱动数 = " << drivers_.size()
                  << std::endl;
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
        safe[i] = std::clamp(safe[i],
                             cfg.pos_limit_min,
                             cfg.pos_limit_max);
    }

    return safe;
}

} // namespace limb
} // namespace humanoid_hardware_interface
/**
 * @file    robot_hardware.cpp
 * @brief   整机硬件管理类（实现）
 */

#include "humanoid_hardware_interface/robot/robot_hardware.hpp"
#include "humanoid_hardware_interface/limb/limb_config_loader.hpp"

#include <yaml-cpp/yaml.h>

#include <iostream>
#include <stdexcept>

namespace humanoid_hardware_interface {
namespace robot {

// ==========================================================================
// 构造 / 析构
// ==========================================================================
RobotHardware::RobotHardware()
{
    std::cout << "[RobotHardware] 创建" << std::endl;
}

RobotHardware::~RobotHardware()
{
    shutdownAll();
}

// ==========================================================================
// loadConfig
// ==========================================================================
bool RobotHardware::loadConfig(const std::string& robot_yaml_path)
{
    std::cout << "[RobotHardware] 加载整机配置: "
              << robot_yaml_path << std::endl;

    YAML::Node root;
    try {
        root = YAML::LoadFile(robot_yaml_path);
    } catch (const YAML::Exception& e) {
        std::cerr << "[RobotHardware] YAML 加载失败: "
                  << e.what() << std::endl;
        return false;
    }

    // 机器人名称
    robot_name_ = root["robot_name"].as<std::string>("unnamed_robot");

    // 配置文件基础路径
    std::string base_path =
        root["config_base_path"].as<std::string>("");

    // 解析 limbs 列表
    if (!root["limbs"] || !root["limbs"].IsSequence()) {
        std::cerr << "[RobotHardware] robot.yaml 缺少 limbs 列表"
                  << std::endl;
        return false;
    }

    limb_entries_.clear();
    name_to_index_.clear();

    for (std::size_t i = 0; i < root["limbs"].size(); ++i) {
        const auto& node = root["limbs"][i];

        LimbEntry entry;
        entry.name    = node["name"].as<std::string>("limb_" + std::to_string(i));
        entry.enabled = node["enabled"].as<bool>(false);

        // 拼接配置文件路径
        std::string config_file = node["config_file"].as<std::string>("");
        if (!base_path.empty() && !config_file.empty()) {
            entry.config_file = base_path + "/" + config_file;
        } else {
            entry.config_file = config_file;
        }

        std::cout << "  [" << i << "] "
                  << entry.name
                  << " enabled=" << (entry.enabled ? "true" : "false")
                  << " config=" << entry.config_file
                  << std::endl;

        name_to_index_[entry.name] = limb_entries_.size();
        limb_entries_.push_back(std::move(entry));
    }

    config_loaded_ = true;

    std::cout << "[RobotHardware] 配置加载完成: "
              << robot_name_
              << " limb数=" << limb_entries_.size()
              << " enabled数=" << getEnabledLimbCount()
              << std::endl;

    return true;
}

// ==========================================================================
// initAll
// ==========================================================================
bool RobotHardware::initAll()
{
    if (!config_loaded_) {
        std::cerr << "[RobotHardware] initAll 失败：未加载配置"
                  << std::endl;
        return false;
    }

    std::cout << "[RobotHardware] 初始化所有已启用的 limb..."
              << std::endl;

    for (auto& entry : limb_entries_) {
        if (!entry.enabled) {
            std::cout << "  [" << entry.name << "] 跳过（未启用）"
                      << std::endl;
            continue;
        }

        std::cout << "  [" << entry.name << "] 加载配置: "
                  << entry.config_file << std::endl;

        // 从 YAML 加载 limb 配置
        limb::LimbController::Config limb_cfg;
        try {
            limb_cfg = limb::LimbConfigLoader::loadFromYaml(
                entry.config_file);
        } catch (const std::exception& e) {
            std::cerr << "  [" << entry.name
                      << "] 配置加载失败: " << e.what() << std::endl;
            return false;
        }

        // 创建 LimbController
        entry.controller = std::make_unique<limb::LimbController>(limb_cfg);

        // 初始化
        if (!entry.controller->init()) {
            std::cerr << "  [" << entry.name << "] init() 失败"
                      << std::endl;
            return false;
        }

        std::cout << "  [" << entry.name << "] 初始化成功"
                  << std::endl;
    }

    std::cout << "[RobotHardware] 所有 limb 初始化完成" << std::endl;
    return true;
}

// ==========================================================================
// shutdownAll
// ==========================================================================
void RobotHardware::shutdownAll()
{
    std::cout << "[RobotHardware] 关闭所有 limb..." << std::endl;

    for (auto& entry : limb_entries_) {
        if (entry.controller) {
            std::cout << "  [" << entry.name << "] shutdown..."
                      << std::endl;
            entry.controller->shutdown();
            entry.controller.reset();
        }
    }

    std::cout << "[RobotHardware] 所有 limb 已关闭" << std::endl;
}

// ==========================================================================
// 整机组级操作
// ==========================================================================
bool RobotHardware::pingAll()
{
    std::cout << "[RobotHardware] ping 所有 limb..." << std::endl;

    for (auto& entry : limb_entries_) {
        if (!entry.controller) continue;
        if (!entry.controller->pingAll()) {
            std::cerr << "  [" << entry.name << "] pingAll() 失败"
                      << std::endl;
            return false;
        }
    }

    return true;
}

bool RobotHardware::clearFaultAll()
{
    std::cout << "[RobotHardware] 清错所有 limb..." << std::endl;

    for (auto& entry : limb_entries_) {
        if (!entry.controller) continue;
        if (!entry.controller->clearFaultAll()) {
            std::cerr << "  [" << entry.name << "] clearFaultAll() 失败"
                      << std::endl;
            return false;
        }
    }

    return true;
}

bool RobotHardware::configIpModeAll(int period_ms)
{
    std::cout << "[RobotHardware] 配置 IP 模式..." << std::endl;

    for (auto& entry : limb_entries_) {
        if (!entry.controller) continue;
        if (!entry.controller->configIpModeAll(period_ms)) {
            std::cerr << "  [" << entry.name
                      << "] configIpModeAll() 失败" << std::endl;
            return false;
        }
    }

    return true;
}

bool RobotHardware::enableAll()
{
    std::cout << "[RobotHardware] 使能所有 limb..." << std::endl;

    for (auto& entry : limb_entries_) {
        if (!entry.controller) continue;
        if (!entry.controller->enableAll()) {
            std::cerr << "  [" << entry.name
                      << "] enableAll() 失败" << std::endl;
            return false;
        }
    }

    return true;
}

bool RobotHardware::disableAll()
{
    std::cout << "[RobotHardware] 失能所有 limb..." << std::endl;

    bool all_ok = true;
    for (auto& entry : limb_entries_) {
        if (!entry.controller) continue;
        if (!entry.controller->disableAll()) {
            std::cerr << "  [" << entry.name
                      << "] disableAll() 失败" << std::endl;
            all_ok = false;
        }
    }

    return all_ok;
}

bool RobotHardware::holdAll(int hold_ms)
{
    std::cout << "[RobotHardware] 所有 limb 保持当前位置 "
              << hold_ms << " ms..." << std::endl;

    for (auto& entry : limb_entries_) {
        if (!entry.controller) continue;
        if (!entry.controller->holdCurrentPositionAll(hold_ms)) {
            std::cerr << "  [" << entry.name
                      << "] holdCurrentPositionAll() 失败" << std::endl;
            return false;
        }
    }

    return true;
}

void RobotHardware::printDiagnosticsAll()
{
    std::cout << "\n[RobotHardware:" << robot_name_
              << "] 整机诊断：" << std::endl;

    for (auto& entry : limb_entries_) {
        if (!entry.controller) {
            std::cout << "  [" << entry.name << "] "
                      << (entry.enabled ? "未初始化" : "未启用")
                      << std::endl;
            continue;
        }

        entry.controller->printDiagnostics();
    }
}

bool RobotHardware::anyFault() const
{
    for (const auto& entry : limb_entries_) {
        if (entry.controller && entry.controller->anyFault()) {
            return true;
        }
    }
    return false;
}

// ==========================================================================
// 按名字访问
// ==========================================================================
limb::LimbController* RobotHardware::getLimb(const std::string& limb_name)
{
    auto it = name_to_index_.find(limb_name);
    if (it == name_to_index_.end()) {
        return nullptr;
    }

    return limb_entries_[it->second].controller.get();
}

std::vector<std::string> RobotHardware::getEnabledLimbNames() const
{
    std::vector<std::string> names;
    for (const auto& entry : limb_entries_) {
        if (entry.enabled) {
            names.push_back(entry.name);
        }
    }
    return names;
}

std::size_t RobotHardware::getEnabledLimbCount() const
{
    std::size_t count = 0;
    for (const auto& entry : limb_entries_) {
        if (entry.enabled) count++;
    }
    return count;
}

} // namespace robot
} // namespace humanoid_hardware_interface
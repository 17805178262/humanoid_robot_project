/**
 * @file    limb_config_loader.cpp
 * @brief   从 YAML 文件加载 LimbController::Config（实现）
 */

#include "humanoid_hardware_interface/limb/limb_config_loader.hpp"

#include <yaml-cpp/yaml.h>

#include <iostream>
#include <stdexcept>

namespace humanoid_hardware_interface {
namespace limb {

LimbController::Config LimbConfigLoader::loadFromYaml(
    const std::string& yaml_path)
{
    std::cout << "[LimbConfigLoader] 加载配置: " << yaml_path << std::endl;

    // ------------------------------------------------------------------
    // 1. 读取 YAML 文件
    // ------------------------------------------------------------------
    YAML::Node root;
    try {
        root = YAML::LoadFile(yaml_path);
    } catch (const YAML::Exception& e) {
        throw std::runtime_error(
            "[LimbConfigLoader] YAML 文件加载失败: "
            + yaml_path + " 错误: " + e.what());
    }

    LimbController::Config cfg;

    // ------------------------------------------------------------------
    // 2. 解析肢体名称
    // ------------------------------------------------------------------
    if (root["limb_name"]) {
        cfg.limb_name = root["limb_name"].as<std::string>();
    } else {
        throw std::runtime_error(
            "[LimbConfigLoader] 缺少字段: limb_name");
    }

    // ------------------------------------------------------------------
    // 3. 解析 CAN 配置
    // ------------------------------------------------------------------
    if (!root["can"]) {
        throw std::runtime_error(
            "[LimbConfigLoader] 缺少字段: can");
    }

    const auto& can_node = root["can"];

    cfg.can_config.tty_device =
        can_node["tty_device"].as<std::string>("/dev/can0");
    cfg.can_config.interface_name =
        can_node["interface_name"].as<std::string>("can0");
    cfg.can_device_index =
        can_node["device_index"].as<int>(0);
    cfg.can_config.bitrate =
        can_node["bitrate"].as<int>(1000000);
    cfg.can_config.description = cfg.limb_name;

    // ------------------------------------------------------------------
    // 4. 解析控制参数
    // ------------------------------------------------------------------
    if (root["control"]) {
        const auto& ctrl_node = root["control"];
        cfg.control_period_ms =
            ctrl_node["period_ms"].as<int>(5);
        cfg.bus_warmup_ms =
            ctrl_node["bus_warmup_ms"].as<int>(800);
    }

    // ------------------------------------------------------------------
    // 5. 解析 SDO 参数
    // ------------------------------------------------------------------
    int sdo_timeout_ms  = 1000;
    int sdo_interval_ms = 30;

    if (root["sdo"]) {
        const auto& sdo_node = root["sdo"];
        sdo_timeout_ms  = sdo_node["timeout_ms"].as<int>(1000);
        sdo_interval_ms = sdo_node["interval_ms"].as<int>(30);
    }

    // ------------------------------------------------------------------
    // 6. 解析电机列表
    // ------------------------------------------------------------------
    if (!root["motors"]) {
        throw std::runtime_error(
            "[LimbConfigLoader] 缺少字段: motors");
    }

    const auto& motors_node = root["motors"];

    if (!motors_node.IsSequence()) {
        throw std::runtime_error(
            "[LimbConfigLoader] motors 不是数组");
    }

    cfg.motors.clear();
    cfg.motors.reserve(motors_node.size());

    for (std::size_t i = 0; i < motors_node.size(); ++i) {
        const auto& m = motors_node[i];

        driver::MotorDriver::Config mcfg;

        // 必填字段
        if (!m["joint_name"] || !m["node_id"]) {
            throw std::runtime_error(
                "[LimbConfigLoader] motors[" + std::to_string(i)
                + "] 缺少 joint_name 或 node_id");
        }

        mcfg.name            = m["joint_name"].as<std::string>();
        mcfg.node_id         = static_cast<uint8_t>(m["node_id"].as<int>());
        mcfg.reduction_ratio = m["reduction_ratio"].as<int>(101);
        mcfg.direction       = m["direction"].as<double>(1.0);
        mcfg.pos_limit_min   = m["pos_limit_min"].as<double>(-3.14);
        mcfg.pos_limit_max   = m["pos_limit_max"].as<double>( 3.14);
        mcfg.sdo_timeout_ms  = sdo_timeout_ms;
        mcfg.sdo_interval_ms = sdo_interval_ms;

        cfg.motors.push_back(mcfg);

        std::cout << "  [" << i << "] "
                  << mcfg.name
                  << " node=" << static_cast<int>(mcfg.node_id)
                  << " rdc=" << mcfg.reduction_ratio
                  << " dir=" << mcfg.direction
                  << " limit=[" << mcfg.pos_limit_min
                  << ", " << mcfg.pos_limit_max << "]"
                  << std::endl;
    }

    std::cout << "[LimbConfigLoader] 加载完成: "
              << cfg.limb_name
              << " 电机数=" << cfg.motors.size()
              << std::endl;

    return cfg;
}

} // namespace limb
} // namespace humanoid_hardware_interface
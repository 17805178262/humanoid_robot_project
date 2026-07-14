/**
 * @file    limb_config_loader.hpp
 * @brief   从 YAML 文件加载 LimbController::Config
 * @details 职责：
 *            把 YAML 文件里的键值对
 *            翻译成 LimbController::Config 结构体
 *
 *          它不做任何硬件操作
 *          只是"配置翻译器"
 *
 * 使用示例：
 *   auto cfg = LimbConfigLoader::loadFromYaml("config/right_arm.yaml");
 *   LimbController right_arm(cfg);
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONFIG_LOADER_HPP
#define HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONFIG_LOADER_HPP

#include "humanoid_hardware_interface/limb/limb_controller.hpp"

#include <string>

namespace humanoid_hardware_interface {
namespace limb {

/**
 * @brief 配置加载器
 *
 * 纯静态工具类，不需要实例化
 */
class LimbConfigLoader
{
public:
    /**
     * @brief 从 YAML 文件加载 LimbController::Config
     *
     * @param yaml_path YAML 文件路径
     * @return 加载好的 Config
     * @throws std::runtime_error 如果文件不存在或格式错误
     *
     * 使用示例：
     *   auto cfg = LimbConfigLoader::loadFromYaml("config/right_arm.yaml");
     */
    static LimbController::Config loadFromYaml(const std::string& yaml_path);

private:
    // 纯静态类，禁止实例化
    LimbConfigLoader() = delete;
};

} // namespace limb
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONFIG_LOADER_HPP
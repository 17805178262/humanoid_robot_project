/**
 * @file    test_limb_controller.cpp
 * @brief   LimbController 配置化测试
 * @details 从 YAML 文件加载配置，不再硬编码
 *
 * 用法：
 *   sudo ./test_limb_controller <yaml_path>
 *
 * 示例：
 *   sudo ./test_limb_controller config/right_arm.yaml
 */

#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <cstdlib>

#include "humanoid_hardware_interface/limb/limb_controller.hpp"
#include "humanoid_hardware_interface/limb/limb_config_loader.hpp"

void printLine(const std::string& title)
{
    std::cout << "\n======== " << title << " ========" << std::endl;
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cerr << "用法: " << argv[0] << " <yaml_path>" << std::endl;
        std::cerr << "示例: " << argv[0]
                  << " config/right_arm.yaml" << std::endl;
        return -1;
    }

    const std::string yaml_path = argv[1];

    printLine("LimbController 配置化测试");

    // ------------------------------------------------------------------
    // 1. 从 YAML 加载配置
    // ------------------------------------------------------------------
    printLine("步骤1: 加载配置");

    humanoid_hardware_interface::limb::LimbController::Config cfg;

    try {
        cfg = humanoid_hardware_interface::limb::LimbConfigLoader
              ::loadFromYaml(yaml_path);
    } catch (const std::exception& e) {
        std::cerr << "配置加载失败: " << e.what() << std::endl;
        return -1;
    }

    std::cout << "  肢体名称: " << cfg.limb_name << std::endl;
    std::cout << "  CAN接口:  " << cfg.can_config.interface_name << std::endl;
    std::cout << "  电机数量: " << cfg.motors.size() << std::endl;

    std::cout << "\n确认继续？输入 y 继续，其它键退出: ";
    std::string input;
    std::cin >> input;
    if (!(input == "y" || input == "Y")) {
        std::cout << "已取消。" << std::endl;
        return 0;
    }

    // ------------------------------------------------------------------
    // 2. 创建 LimbController
    // ------------------------------------------------------------------
    humanoid_hardware_interface::limb::LimbController limb(cfg);

    // 3. init
    printLine("步骤2: init()");
    if (!limb.init()) {
        std::cerr << "init() 失败" << std::endl;
        return -1;
    }

    // 4. pingAll
    printLine("步骤3: pingAll()");
    if (!limb.pingAll()) {
        std::cerr << "pingAll() 失败" << std::endl;
        limb.shutdown();
        return -1;
    }

    // 5. clearFaultAll
    printLine("步骤4: clearFaultAll()");
    if (!limb.clearFaultAll()) {
        std::cerr << "clearFaultAll() 失败" << std::endl;
        limb.shutdown();
        return -1;
    }

    // 6. configIpModeAll
    printLine("步骤5: configIpModeAll()");
    if (!limb.configIpModeAll(cfg.control_period_ms)) {
        std::cerr << "configIpModeAll() 失败" << std::endl;
        limb.shutdown();
        return -1;
    }

    // 7. readAllPositions
    printLine("步骤6: readAllPositions()");
    std::vector<double> start_pos;
    if (!limb.readAllPositions(start_pos)) {
        std::cerr << "readAllPositions() 失败" << std::endl;
        limb.shutdown();
        return -1;
    }

    std::cout << std::fixed << std::setprecision(6);
    for (std::size_t i = 0; i < start_pos.size(); ++i) {
        auto* m = limb.getMotor(i);
        std::cout << "  " << std::left << std::setw(24)
                  << (m ? m->getName() : "unknown")
                  << "= " << start_pos[i] << " rad" << std::endl;
    }

    // 8. enableAll
    printLine("步骤7: enableAll()");
    if (!limb.enableAll()) {
        std::cerr << "enableAll() 失败" << std::endl;
        limb.shutdown();
        return -1;
    }

    printLine("步骤7.1: printDiagnostics()");
    limb.printDiagnostics();

    // 9. hold
    printLine("步骤8: holdCurrentPositionAll()");
    if (!limb.holdCurrentPositionAll(1000)) {
        std::cerr << "holdCurrentPositionAll() 失败" << std::endl;
        limb.shutdown();
        return -1;
    }

    std::cout << "\n确认开始小角度组运动？输入 y 继续: ";
    std::cin >> input;
    if (!(input == "y" || input == "Y")) {
        std::cout << "已取消。" << std::endl;
        limb.shutdown();
        return 0;
    }

    // 10. moveByOffsetAll
    printLine("步骤9: moveByOffsetAll()");
    std::vector<double> offsets(cfg.motors.size(), 0.06);
    if (!limb.moveByOffsetAll(offsets, 2000)) {
        std::cerr << "moveByOffsetAll() 失败" << std::endl;
        limb.printDiagnostics();
        limb.shutdown();
        return -1;
    }

    // 11. hold target
    printLine("步骤10: hold target");
    if (!limb.holdCurrentPositionAll(1000)) {
        std::cerr << "hold target 失败" << std::endl;
        limb.shutdown();
        return -1;
    }

    // 12. moveAll back to start
    printLine("步骤11: moveAll() 回到起点");
    if (!limb.moveAll(start_pos, 2000)) {
        std::cerr << "moveAll(start_pos) 失败" << std::endl;
        limb.printDiagnostics();
        limb.shutdown();
        return -1;
    }

    // 13. final diagnostics
    printLine("步骤12: 最终诊断");
    limb.printDiagnostics();

    // 14. shutdown
    printLine("步骤13: shutdown()");
    limb.shutdown();

    std::cout << "\nLimbController 配置化测试完成 ✅" << std::endl;
    return 0;
}
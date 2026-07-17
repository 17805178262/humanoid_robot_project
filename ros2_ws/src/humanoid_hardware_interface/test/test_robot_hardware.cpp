/**
 * @file    test_robot_hardware.cpp
 * @brief   整机硬件管理测试
 *
 * 用法：
 *   sudo ./test_robot_hardware <robot_yaml_path>
 *
 * 示例：
 *   sudo ./test_robot_hardware src/humanoid_hardware_interface/config/robot.yaml
 *
 * robot.yaml 里哪些 limb 设为 enabled=true，就只初始化那些
 * 目前建议先只启用 right_arm 测试
 */

#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <csignal>
#include <cstdlib>

#include "humanoid_hardware_interface/robot/robot_hardware.hpp"

static volatile std::sig_atomic_t g_running = 1;

void signalHandler(int signum)
{
    (void)signum;
    g_running = 0;
    std::cout << "\n收到退出信号，准备安全关闭..." << std::endl;
}

void printLine(const std::string& title)
{
    std::cout << "\n======== " << title << " ========" << std::endl;
}

int main(int argc, char* argv[])
{
    std::signal(SIGINT, signalHandler);

    if (argc < 2) {
        std::cerr << "用法: " << argv[0] << " <robot_yaml_path>"
                  << std::endl;
        std::cerr << "示例: " << argv[0]
                  << " src/humanoid_hardware_interface/config/robot.yaml"
                  << std::endl;
        return -1;
    }

    const std::string robot_yaml = argv[1];

    printLine("整机硬件管理测试");

    namespace rb = humanoid_hardware_interface::robot;

    rb::RobotHardware robot;

    // ------------------------------------------------------------------
    // 1. 加载配置
    // ------------------------------------------------------------------
    printLine("步骤1: 加载 robot.yaml");

    if (!robot.loadConfig(robot_yaml)) {
        std::cerr << "loadConfig 失败" << std::endl;
        return -1;
    }

    std::cout << "  机器人名称: " << robot.getRobotName() << std::endl;
    std::cout << "  已启用 limb: ";
    for (const auto& name : robot.getEnabledLimbNames()) {
        std::cout << name << " ";
    }
    std::cout << std::endl;

    std::cout << "\n确认继续？输入 y 继续: ";
    std::string input;
    std::cin >> input;
    if (!(input == "y" || input == "Y")) {
        std::cout << "已取消。" << std::endl;
        return 0;
    }

    // ------------------------------------------------------------------
    // 2. initAll
    // ------------------------------------------------------------------
    printLine("步骤2: initAll()");

    if (!robot.initAll()) {
        std::cerr << "initAll() 失败" << std::endl;
        robot.shutdownAll();
        return -1;
    }

    // ------------------------------------------------------------------
    // 3. pingAll
    // ------------------------------------------------------------------
    printLine("步骤3: pingAll()");

    if (!robot.pingAll()) {
        std::cerr << "pingAll() 失败" << std::endl;
        robot.shutdownAll();
        return -1;
    }

    // ------------------------------------------------------------------
    // 4. clearFaultAll
    // ------------------------------------------------------------------
    printLine("步骤4: clearFaultAll()");

    if (!robot.clearFaultAll()) {
        std::cerr << "clearFaultAll() 失败" << std::endl;
        robot.shutdownAll();
        return -1;
    }

    // ------------------------------------------------------------------
    // 5. configIpModeAll
    // ------------------------------------------------------------------
    printLine("步骤5: configIpModeAll()");

    if (!robot.configIpModeAll(5)) {
        std::cerr << "configIpModeAll() 失败" << std::endl;
        robot.shutdownAll();
        return -1;
    }

    // ------------------------------------------------------------------
    // 6. enableAll
    // ------------------------------------------------------------------
    printLine("步骤6: enableAll()");

    if (!robot.enableAll()) {
        std::cerr << "enableAll() 失败" << std::endl;
        robot.shutdownAll();
        return -1;
    }

    // ------------------------------------------------------------------
    // 7. 打印诊断
    // ------------------------------------------------------------------
    printLine("步骤7: printDiagnosticsAll()");

    robot.printDiagnosticsAll();

    // ------------------------------------------------------------------
    // 8. holdAll
    // ------------------------------------------------------------------
    printLine("步骤8: holdAll()");

    if (!robot.holdAll(1000)) {
        std::cerr << "holdAll() 失败" << std::endl;
        robot.shutdownAll();
        return -1;
    }

    // ------------------------------------------------------------------
    // 9. 按 limb 名字做小角度运动
    // ------------------------------------------------------------------
    printLine("步骤9: 按 limb 做小角度运动");

    std::cout << "\n确认开始运动？输入 y 继续: ";
    std::cin >> input;
    if (!(input == "y" || input == "Y")) {
        std::cout << "跳过运动测试。" << std::endl;
    } else {
        // 对每条已启用的 limb 做 moveByOffsetAll
        for (const auto& name : robot.getEnabledLimbNames()) {
            auto* limb = robot.getLimb(name);
            if (!limb) continue;

            std::cout << "\n  [" << name << "] moveByOffsetAll +0.02 rad..."
                      << std::endl;

            // std::vector<double> offsets(limb->size(), 0.3);
            std::vector<double> offsets(limb->size());
            offsets[3] = 1.0;
            if (!limb->moveByOffsetAll(offsets, 2000)) {
                std::cerr << "  [" << name
                          << "] moveByOffsetAll 失败" << std::endl;
                limb->printDiagnostics();
            }

            // hold
            limb->holdCurrentPositionAll(500);

            // 回到起点
            std::vector<double> start_pos;
            limb->readAllPositions(start_pos);

            // 反向偏移回去
            std::vector<double> back_offsets(limb->size(), -0.02);
            if (!limb->moveByOffsetAll(back_offsets, 2000)) {
                std::cerr << "  [" << name
                          << "] moveByOffsetAll 回程失败" << std::endl;
                limb->printDiagnostics();
            }
        }
    }

    // ------------------------------------------------------------------
    // 10. 最终诊断
    // ------------------------------------------------------------------
    printLine("步骤10: 最终诊断");

    robot.printDiagnosticsAll();

    // ------------------------------------------------------------------
    // 11. shutdownAll
    // ------------------------------------------------------------------
    printLine("步骤11: shutdownAll()");

    robot.shutdownAll();

    std::cout << "\n整机硬件管理测试完成 ✅" << std::endl;
    return 0;
}
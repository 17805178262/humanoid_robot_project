/**
 * @file    test_motor_driver_motion.cpp
 * @brief   单电机小角度安全运动测试
 * @details 测试流程：
 *            1. Bringup canX
 *            2. 打开 CanBus
 *            3. 创建 MotorDriver
 *            4. ping / clearFault
 *            5. 配置完整 IP 模式
 *            6. enable
 *            7. 读取当前位置
 *            8. 从当前位置移动 +0.05 rad
 *            9. 再回到起始位置
 *
 * ⚠️ 注意：
 *   这个测试会让电机真实运动！
 *   第一次测试只允许 very small angle
 *
 * 用法：
 *   sudo ./test_motor_driver_motion <device_index> <node_id>
 *
 * 示例：
 *   sudo ./test_motor_driver_motion 3 1
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <algorithm>
#include <csignal>

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"
#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/driver/motor_driver.hpp"

static volatile std::sig_atomic_t g_running = 1;

void signalHandler(int signum)
{
    (void)signum;
    g_running = 0;
    std::cout << "\n收到退出信号，准备安全退出..." << std::endl;
}

void printLine(const std::string& title)
{
    std::cout << "\n======== " << title << " ========" << std::endl;
}

int main(int argc, char* argv[])
{
    std::signal(SIGINT, signalHandler);

    if (argc < 3) {
        std::cerr << "用法: " << argv[0]
                  << " <device_index> <node_id>" << std::endl;
        std::cerr << "示例: " << argv[0] << " 3 1" << std::endl;
        return -1;
    }

    const int device_index = std::atoi(argv[1]);
    const int node_id      = std::atoi(argv[2]);

    printLine("单电机小角度运动测试");
    std::cout << "  CAN接口: can" << device_index << std::endl;
    std::cout << "  电机节点: node " << node_id << std::endl;
    std::cout << "  ⚠️  本测试会让电机真实运动" << std::endl;

    // 再次确认
    std::cout << "\n确认继续？输入 y 继续，其它键退出: ";
    std::string input;
    std::cin >> input;
    if (!(input == "y" || input == "Y")) {
        std::cout << "已取消。" << std::endl;
        return 0;
    }

    namespace bu = humanoid_hardware_interface::bringup;

    // ----------------------------------------------------------------------
    // 1. Bringup
    // ----------------------------------------------------------------------
    printLine("步骤1: Bringup");

    bu::CanInterfaceConfig can_cfg;
    can_cfg.tty_device     = "/dev/can" + std::to_string(device_index);
    can_cfg.interface_name = "can" + std::to_string(device_index);
    can_cfg.bitrate        = 1000000;
    can_cfg.description    = "motor_motion_test";

    bu::CanBringup bringup;
    auto br = bringup.prepare(can_cfg);
    if (!br.success) {
        std::cerr << "Bringup 失败: " << br.message << std::endl;
        return -1;
    }

    std::cout << "Bringup 成功: " << br.message << std::endl;

    // ----------------------------------------------------------------------
    // 2. 打开总线
    // ----------------------------------------------------------------------
    printLine("步骤2: 打开 CanBus");

    humanoid_hardware_interface::hal::CanBus::Config bus_cfg;
    bus_cfg.device_index = device_index;
    bus_cfg.baudrate     = 1000;
    bus_cfg.name         = "can" + std::to_string(device_index);

    humanoid_hardware_interface::hal::CanBus bus(bus_cfg);

    humanoid_hardware_interface::driver::MotorDriver::Config motor_cfg;
    motor_cfg.node_id         = static_cast<uint8_t>(node_id);
    motor_cfg.reduction_ratio = 101;
    motor_cfg.direction       = 1.0;
    motor_cfg.name            = "node" + std::to_string(node_id);

    // 第一次运动测试，软限位保守一点
    motor_cfg.pos_limit_min   = -0.2;
    motor_cfg.pos_limit_max   =  0.2;

    motor_cfg.sdo_timeout_ms  = 1000;
    motor_cfg.sdo_interval_ms = 30;

    humanoid_hardware_interface::driver::MotorDriver driver(motor_cfg, bus);

    bus.setRecvCb([&driver](const humanoid_hardware_interface::hal::CanFrame& frame)
    {
        driver.onFrame(frame);
    });

    if (!bus.open()) {
        std::cerr << "CanBus 打开失败" << std::endl;
        return -1;
    }

    std::cout << "CanBus 打开成功，等待总线稳定..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(800));

    // ----------------------------------------------------------------------
    // 3. Ping / 清错
    // ----------------------------------------------------------------------
    printLine("步骤3: Ping / 清错");

    if (!driver.ping()) {
        std::cerr << "Ping 失败" << std::endl;
        bus.close();
        return -1;
    }

    driver.clearFault();
    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    // ----------------------------------------------------------------------
    // 4. 配置完整 IP 模式
    // ----------------------------------------------------------------------
    printLine("步骤4: 配置 IP 模式");

    if (!driver.configIpMode(5)) {
        std::cerr << "IP 模式配置失败" << std::endl;
        bus.close();
        return -1;
    }

    // ----------------------------------------------------------------------
    // 5. 使能
    // ----------------------------------------------------------------------
    printLine("步骤5: 使能");

    if (!driver.enable()) {
        std::cerr << "使能失败" << std::endl;
        bus.close();
        return -1;
    }

    // 再验证一次模式和状态字
    int8_t mode = 0;
    uint16_t status_word = 0;
    driver.readOperateMode(mode);
    driver.readStatusWord(status_word);

    std::cout << "  mode_display = " << static_cast<int>(mode) << std::endl;
    std::cout << "  status_word  = 0x" << std::hex << status_word
              << std::dec << std::endl;

    // ----------------------------------------------------------------------
    // 6. 读取当前位置
    // ----------------------------------------------------------------------
    printLine("步骤6: 读取当前位置");

    double start_pos = 0.0;
    if (!driver.readActualPosition(start_pos)) {
        std::cerr << "读取当前位置失败" << std::endl;
        driver.disable();
        bus.close();
        return -1;
    }

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "  当前起始位置 = " << start_pos << " rad" << std::endl;

    // 目标位移：+0.05rad（约2.8度）
    const double offset = 0.05;
    const double target_pos = std::clamp(
        start_pos + offset,
        motor_cfg.pos_limit_min,
        motor_cfg.pos_limit_max);

    std::cout << "  目标位置     = " << target_pos << " rad" << std::endl;
    std::cout << "  位移         = " << (target_pos - start_pos)
              << " rad" << std::endl;

    // 再确认一次
    std::cout << "\n确认开始运动？输入 y 开始，其它键退出: ";
    std::cin >> input;
    if (!(input == "y" || input == "Y")) {
        std::cout << "已取消运动测试。" << std::endl;
        driver.disable();
        bus.close();
        return 0;
    }

    // ----------------------------------------------------------------------
    // 7. 先保持当前位置 0.5 秒
    // ----------------------------------------------------------------------
    printLine("步骤7: 保持当前位置");

    for (int i = 0; i < 100 && g_running; ++i) {
        driver.sendPosition(start_pos);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    // ----------------------------------------------------------------------
    // 8. 向目标位置运动 1.5 秒
    // ----------------------------------------------------------------------
    printLine("步骤8: 向目标位置运动");

    int elapsed_ms = 0;
    while (elapsed_ms < 1500 && g_running) {
        driver.sendPosition(target_pos);

        // 每 100ms 主动读一次当前位置用于显示
        if (elapsed_ms % 100 == 0) {
            double pos = 0.0;
            if (driver.readActualPosition(pos)) {
                std::cout << "  t=" << std::setw(4) << elapsed_ms
                          << " ms, actual_pos=" << pos << " rad"
                          << std::endl;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        elapsed_ms += 5;
    }

    // ----------------------------------------------------------------------
    // 9. 保持目标位置 0.5 秒
    // ----------------------------------------------------------------------
    printLine("步骤9: 保持目标位置");

    for (int i = 0; i < 100 && g_running; ++i) {
        driver.sendPosition(target_pos);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    // ----------------------------------------------------------------------
    // 10. 回到起始位置 1.5 秒
    // ----------------------------------------------------------------------
    printLine("步骤10: 回到起始位置");

    elapsed_ms = 0;
    while (elapsed_ms < 1500 && g_running) {
        driver.sendPosition(start_pos);

        if (elapsed_ms % 100 == 0) {
            double pos = 0.0;
            if (driver.readActualPosition(pos)) {
                std::cout << "  t=" << std::setw(4) << elapsed_ms
                          << " ms, actual_pos=" << pos << " rad"
                          << std::endl;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        elapsed_ms += 5;
    }

    // ----------------------------------------------------------------------
    // 11. 最终读取位置
    // ----------------------------------------------------------------------
    printLine("步骤11: 最终位置");

    double final_pos = 0.0;
    if (driver.readActualPosition(final_pos)) {
        std::cout << "  最终位置 = " << final_pos << " rad" << std::endl;
    }

    // ----------------------------------------------------------------------
    // 12. 失能并关闭
    // ----------------------------------------------------------------------
    printLine("步骤12: 失能并关闭");

    driver.disable();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    bus.close();

    std::cout << "测试结束" << std::endl;
    return 0;
}
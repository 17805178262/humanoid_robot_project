/**
 * @file    test_motor_driver_safe.cpp
 * @brief   单电机驱动安全测试（不运动）
 * @details 只验证：
 *            1. Bringup
 *            2. CanBus 打开
 *            3. MotorDriver ping
 *            4. clearFault
 *            5. enable（可选）
 *            6. 读取当前反馈
 *
 *          不发送位置命令，不会主动让电机运动
 *
 * 用法：
 *   sudo ./test_motor_driver_safe <device_index> <node_id>
 *
 * 示例：
 *   sudo ./test_motor_driver_safe 3 1
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <iomanip>

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"
#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/driver/motor_driver.hpp"

void printLine(const std::string& title)
{
    std::cout << "\n======== " << title << " ========" << std::endl;
}

int main(int argc, char* argv[])
{
    if (argc < 3) {
        std::cerr << "用法: " << argv[0]
                  << " <device_index> <node_id>" << std::endl;
        std::cerr << "示例: " << argv[0] << " 3 1" << std::endl;
        return -1;
    }

    const int device_index = std::atoi(argv[1]);
    const int node_id      = std::atoi(argv[2]);

    printLine("单电机安全测试（不运动）");
    std::cout << "  CAN接口: can" << device_index << std::endl;
    std::cout << "  电机节点: node " << node_id << std::endl;

    namespace bu = humanoid_hardware_interface::bringup;

    // ----------------------------------------------------------------------
    // 1. Bringup
    // ----------------------------------------------------------------------
    printLine("步骤1: Bringup");

    bu::CanInterfaceConfig can_cfg;
    can_cfg.tty_device     = "/dev/can" + std::to_string(device_index);
    can_cfg.interface_name = "can" + std::to_string(device_index);
    can_cfg.bitrate        = 1000000;
    can_cfg.description    = "single_motor_test";

    bu::CanBringup bringup;
    auto br = bringup.prepare(can_cfg);

    if (!br.success) {
        std::cerr << "Bringup 失败: " << br.message << std::endl;
        return -1;
    }

    std::cout << "Bringup 成功: " << br.message << std::endl;

    // ----------------------------------------------------------------------
    // 2. 打开 CanBus
    // ----------------------------------------------------------------------
    printLine("步骤2: 打开 CanBus");

    humanoid_hardware_interface::hal::CanBus::Config bus_cfg;
    bus_cfg.device_index = device_index;
    bus_cfg.baudrate     = 1000;
    bus_cfg.name         = "can" + std::to_string(device_index);

    humanoid_hardware_interface::hal::CanBus bus(bus_cfg);

    // ----------------------------------------------------------------------
    // 3. 创建 MotorDriver
    // ----------------------------------------------------------------------
    printLine("步骤3: 创建 MotorDriver");

    humanoid_hardware_interface::driver::MotorDriver::Config motor_cfg;
    motor_cfg.node_id         = static_cast<uint8_t>(node_id);
    motor_cfg.reduction_ratio = 101;   // 先按 101 测
    motor_cfg.direction       = 1.0;
    motor_cfg.name            = "node" + std::to_string(node_id);
    motor_cfg.pos_limit_max   =  0.5;
    motor_cfg.pos_limit_min   = -0.5;
    motor_cfg.sdo_timeout_ms  = 500;
    motor_cfg.sdo_interval_ms = 30;

    humanoid_hardware_interface::driver::MotorDriver driver(motor_cfg, bus);

    // 回调转发给驱动
    bus.setRecvCb([&driver](const humanoid_hardware_interface::hal::CanFrame& frame)
    {
        std::cout << "[RAW RX] " << frame.toString() << std::endl;
        driver.onFrame(frame);
    });

    if (!bus.open()) {
        std::cerr << "CanBus::open() 失败" << std::endl;
        return -1;
    }

    std::cout << "CanBus 打开成功，等待总线稳定..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // ----------------------------------------------------------------------
    // 4. Ping
    // ----------------------------------------------------------------------
    printLine("步骤4: Ping");

    bool ping_ok = false;
    for (int i = 0; i < 3; ++i) {
        std::cout << "Ping 尝试 " << (i + 1) << "/3 ..." << std::endl;
        if (driver.ping()) {
            ping_ok = true;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    if (!ping_ok) {
        std::cerr << "Ping 失败：在超时时间内未收到 node "
                << node_id << " 的 SDO 响应" << std::endl;
        bus.close();
        return -1;
    }

    std::cout << "Ping 成功，当前状态: "
              << humanoid_hardware_interface::driver::motorStatusToString(
                     driver.getStatus())
              << std::endl;

    // ----------------------------------------------------------------------
    // 5. 清错
    // ----------------------------------------------------------------------
    printLine("步骤5: 清错");

    if (!driver.clearFault()) {
        std::cerr << "clearFault 返回失败" << std::endl;
    } else {
        std::cout << "clearFault 已发送" << std::endl;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    // ----------------------------------------------------------------------
    // 6. 打印当前反馈
    // ----------------------------------------------------------------------
    printLine("步骤6: 当前反馈");

    auto fb = driver.getFeedback();

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "  position        = " << fb.position << " rad" << std::endl;
    std::cout << "  velocity        = " << fb.velocity << " rad/s" << std::endl;
    std::cout << "  torque          = " << fb.torque << std::endl;
    std::cout << "  status_word     = 0x" << std::hex << fb.status_word << std::dec << std::endl;
    std::cout << "  error_code      = 0x" << std::hex << fb.error_code << std::dec << std::endl;
    std::cout << "  heartbeat_state = 0x" << std::hex
              << static_cast<int>(fb.heartbeat_state) << std::dec << std::endl;
    std::cout << "  tpdo1_received  = " << (fb.tpdo1_received ? "true" : "false") << std::endl;
    std::cout << "  tpdo2_received  = " << (fb.tpdo2_received ? "true" : "false") << std::endl;

    // ----------------------------------------------------------------------
    // 7. 询问是否继续使能（仍然不运动）
    // ----------------------------------------------------------------------
    printLine("步骤7: 是否使能（不发送运动命令）");

    std::cout << "是否继续测试 enable()？输入 y 继续，其它键退出: ";
    std::string input;
    std::cin >> input;

    if (input == "y" || input == "Y") {
        if (!driver.enable()) {
            std::cerr << "enable() 失败" << std::endl;
        } else {
            std::cout << "enable() 成功，当前状态: "
                      << humanoid_hardware_interface::driver::motorStatusToString(
                             driver.getStatus())
                      << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        auto fb2 = driver.getFeedback();
        std::cout << "使能后状态字: 0x"
                  << std::hex << fb2.status_word << std::dec << std::endl;

        std::cout << "现在不发送位置命令，只做失能..." << std::endl;
        driver.disable();
    } else {
        std::cout << "跳过 enable() 测试" << std::endl;
    }

    // ----------------------------------------------------------------------
    // 8. 关闭
    // ----------------------------------------------------------------------
    printLine("步骤8: 关闭");

    bus.close();

    std::cout << "测试结束" << std::endl;
    return 0;
}
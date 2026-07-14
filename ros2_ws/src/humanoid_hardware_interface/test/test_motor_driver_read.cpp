/**
 * @file    test_motor_driver_read.cpp
 * @brief   MotorDriver 第二版读取接口测试
 * @details 测试：
 *            1. bringup
 *            2. ping
 *            3. 读取设备类型
 *            4. 读取状态字
 *            5. 读取模式显示
 *            6. 读取位置/速度/力矩
 *            7. 可选：enable 后再读状态字
 *
 * 用法：
 *   sudo ./test_motor_driver_read <device_index> <node_id>
 *
 * 示例：
 *   sudo ./test_motor_driver_read 3 1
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

    printLine("MotorDriver 第二版读取测试");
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
    can_cfg.description    = "motor_read_test";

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
    motor_cfg.sdo_timeout_ms  = 1000;
    motor_cfg.sdo_interval_ms = 30;

    humanoid_hardware_interface::driver::MotorDriver driver(motor_cfg, bus);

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
    std::this_thread::sleep_for(std::chrono::milliseconds(800));

    // ----------------------------------------------------------------------
    // 3. Ping
    // ----------------------------------------------------------------------
    printLine("步骤3: Ping");

    if (!driver.ping()) {
        std::cerr << "Ping 失败" << std::endl;
        bus.close();
        return -1;
    }

    // ----------------------------------------------------------------------
    // 4. 主动读取
    // ----------------------------------------------------------------------
    printLine("步骤4: 读取对象字典");

    uint32_t device_type = 0;
    uint16_t status_word = 0;
    int8_t   operate_mode = 0;
    double   pos_rad = 0.0;
    double   vel_rad_s = 0.0;
    int16_t  torque = 0;

    bool ok_dev  = driver.readDeviceType(device_type);
    bool ok_sw   = driver.readStatusWord(status_word);
    bool ok_mode = driver.readOperateMode(operate_mode);
    bool ok_pos  = driver.readActualPosition(pos_rad);
    bool ok_vel  = driver.readActualVelocity(vel_rad_s);
    bool ok_tau  = driver.readActualTorque(torque);

    std::cout << std::hex;
    std::cout << "  device_type   : "
              << (ok_dev  ? "0x" + std::to_string(device_type) : "读取失败")
              << std::endl;
    std::cout << std::dec;

    std::cout << "  status_word   : ";
    if (ok_sw) {
        std::cout << "0x" << std::hex << status_word << std::dec;
    } else {
        std::cout << "读取失败";
    }
    std::cout << std::endl;

    std::cout << "  operate_mode  : ";
    if (ok_mode) {
        std::cout << static_cast<int>(operate_mode);
    } else {
        std::cout << "读取失败";
    }
    std::cout << std::endl;

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "  position      : "
              << (ok_pos ? std::to_string(pos_rad) + " rad" : "读取失败")
              << std::endl;

    std::cout << "  velocity      : "
              << (ok_vel ? std::to_string(vel_rad_s) + " rad/s" : "读取失败")
              << std::endl;

    std::cout << "  torque        : "
              << (ok_tau ? std::to_string(torque) : "读取失败")
              << std::endl;

    // ----------------------------------------------------------------------
    // 5. 可选：使能后再读状态字
    // ----------------------------------------------------------------------
    printLine("步骤5: 是否测试 enable 后状态字");

    std::cout << "输入 y 继续 enable() 并再次读取状态字，其它键退出: ";
    std::string input;
    std::cin >> input;

    if (input == "y" || input == "Y") {
        // 先清错
        driver.clearFault();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        // 再使能
        if (driver.enable()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(300));

            uint16_t sw2 = 0;
            if (driver.readStatusWord(sw2)) {
                std::cout << "  使能后状态字: 0x"
                          << std::hex << sw2 << std::dec << std::endl;
            } else {
                std::cout << "  使能后状态字读取失败" << std::endl;
            }

            driver.disable();
        } else {
            std::cout << "  enable() 失败" << std::endl;
        }
    }

    // ----------------------------------------------------------------------
    // 6. 关闭
    // ----------------------------------------------------------------------
    printLine("步骤6: 关闭");

    bus.close();

    std::cout << "测试结束" << std::endl;
    return 0;
}
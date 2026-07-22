/**
 * @file    test_torque_control.cpp
 * @brief   力控独立测试程序（使用已有驱动层）
 */

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"
#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/driver/motor_driver.hpp"
#include "humanoid_hardware_interface/protocol/canopen_protocol.hpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <csignal>
#include <atomic>

std::atomic<bool> g_stop {false};

void signalHandler(int)
{
    std::cout << "\n[Test] 收到 Ctrl+C，准备停止..." << std::endl;
    g_stop.store(true);
}

// ==========================================================================
// 配置（根据你的实际情况修改这里）
// ==========================================================================
namespace Config
{
    // CAN 接口配置（和 right_arm.yaml 保持一致）
    const std::string TTY_DEVICE     = "/dev/can3";
    const std::string INTERFACE_NAME = "can3";
    constexpr int     BITRATE        = 1000000;
    constexpr int     DEVICE_INDEX   = 3;

    // 第 5 个电机：Rarm_joint4
    constexpr uint8_t NODE_ID        = 5;
    constexpr int     REDUCTION      = 101;
    const std::string JOINT_NAME     = "Rarm_joint4";

    // 力矩参数（从小开始）
    constexpr int16_t TORQUE_VALUE   = -150;    // 额定 5%
    constexpr int     HOLD_MS        = 3000;  // 持续 3 秒
    constexpr int     SAMPLE_MS      = 200;   // 每 200ms 采样
}

int main()
{
    std::signal(SIGINT, signalHandler);

    std::cout << "=============================================" << std::endl;
    std::cout << "  力控独立测试程序" << std::endl;
    std::cout << "  关节: " << Config::JOINT_NAME
              << " node_id=" << static_cast<int>(Config::NODE_ID) << std::endl;
    std::cout << "  力矩: " << Config::TORQUE_VALUE
              << " (额定 " << Config::TORQUE_VALUE / 10.0 << "%)" << std::endl;
    std::cout << "=============================================" << std::endl;

    namespace bringup_ns = humanoid_hardware_interface::bringup;
    namespace hal_ns     = humanoid_hardware_interface::hal;
    namespace driver_ns  = humanoid_hardware_interface::driver;

    // ------------------------------------------------------------------
    // 1. CAN bringup
    // ------------------------------------------------------------------
    std::cout << "\n[Step 1] CAN bringup..." << std::endl;

    bringup_ns::CanBringup bringup;
    bringup_ns::CanInterfaceConfig can_cfg;
    can_cfg.tty_device      = Config::TTY_DEVICE;
    can_cfg.interface_name  = Config::INTERFACE_NAME;
    can_cfg.bitrate         = Config::BITRATE;
    can_cfg.description     = "torque_test";

    auto br = bringup.prepare(can_cfg);
    if (!br.success) {
        std::cerr << "[Step 1] 失败: " << br.message << std::endl;
        return 1;
    }
    std::cout << "[Step 1] 成功" << std::endl;

    // ------------------------------------------------------------------
    // 2. 创建 CanBus
    // ------------------------------------------------------------------
    std::cout << "\n[Step 2] 创建 CanBus..." << std::endl;

    hal_ns::CanBus::Config bus_cfg;
    bus_cfg.device_index = Config::DEVICE_INDEX;
    bus_cfg.baudrate     = Config::BITRATE / 1000;
    bus_cfg.name         = "torque_test";

    hal_ns::CanBus bus(bus_cfg);

    // ------------------------------------------------------------------
    // 3. 创建 MotorDriver
    // ------------------------------------------------------------------
    std::cout << "\n[Step 3] 创建 MotorDriver..." << std::endl;

    driver_ns::MotorDriver::Config motor_cfg;
    motor_cfg.node_id         = Config::NODE_ID;
    motor_cfg.reduction_ratio = Config::REDUCTION;
    motor_cfg.direction       = 1.0;
    motor_cfg.name            = Config::JOINT_NAME;
    motor_cfg.pos_limit_min   = -1.57;
    motor_cfg.pos_limit_max   =  1.57;
    motor_cfg.sdo_timeout_ms  = 1000;
    motor_cfg.sdo_interval_ms = 30;

    driver_ns::MotorDriver motor(motor_cfg, bus);

    // ------------------------------------------------------------------
    // 4. 注册回调 + 打开总线
    // ------------------------------------------------------------------
    bus.setRecvCb([&motor](const hal_ns::CanFrame& frame) {
        motor.onFrame(frame);
    });

    if (!bus.open()) {
        std::cerr << "[Step 4] CanBus::open() 失败" << std::endl;
        bringup.shutdown(can_cfg);
        return 1;
    }

    std::cout << "[Step 4] 总线打开成功，等待稳定..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // ------------------------------------------------------------------
    // 5. ping
    // ------------------------------------------------------------------
    std::cout << "\n[Step 5] ping..." << std::endl;
    if (!motor.ping()) {
        std::cerr << "[Step 5] ping 失败，节点不在线" << std::endl;
        goto cleanup;
    }
    std::cout << "[Step 5] 节点在线" << std::endl;

    // ------------------------------------------------------------------
    // 6. clearFault + enable
    // ------------------------------------------------------------------
    std::cout << "\n[Step 6] clearFault..." << std::endl;
    motor.clearFault();

    std::cout << "[Step 6] enable..." << std::endl;
    if (!motor.enable()) {
        std::cerr << "[Step 6] 使能失败" << std::endl;
        goto cleanup;
    }
    std::cout << "[Step 6] 使能成功" << std::endl;

    // ------------------------------------------------------------------
    // 7. 切换到力矩模式
    // ------------------------------------------------------------------
    std::cout << "\n[Step 7] 切换到力矩模式..." << std::endl;
    if (!motor.switchToTorqueMode()) {
        std::cerr << "[Step 7] 切换失败" << std::endl;
        goto cleanup;
    }

    // ------------------------------------------------------------------
    // 8. 读取当前位置（参考）
    // ------------------------------------------------------------------
    {
        double pos = 0.0;
        motor.readActualPosition(pos);
        std::cout << "\n[Step 8] 当前位置: " << pos << " rad" << std::endl;
    }

    // ------------------------------------------------------------------
    // 9. 安全确认
    // ------------------------------------------------------------------
    std::cout << "\n[Step 9] 即将施加力矩 " << Config::TORQUE_VALUE
              << " (额定 " << Config::TORQUE_VALUE / 10.0 << "%)" << std::endl;
    std::cout << "  持续: " << Config::HOLD_MS << " ms" << std::endl;
    std::cout << "  按 Enter 继续，Ctrl+C 取消..." << std::endl;
    std::cin.get();

    if (g_stop.load()) goto cleanup;

    // ------------------------------------------------------------------
    // 10. 施加力矩，实时采样
    // ------------------------------------------------------------------
    std::cout << "\n[Step 10] 施加力矩..." << std::endl;

    if (!motor.sendTorque(Config::TORQUE_VALUE)) {
        std::cerr << "[Step 10] 发送失败" << std::endl;
        goto cleanup;
    }

    std::cout << "  时间(ms) | 实际力矩 | 位置(rad)" << std::endl;
    std::cout << "  ---------|----------|----------" << std::endl;

    for (int t = 0; t < Config::HOLD_MS && !g_stop.load();
         t += Config::SAMPLE_MS)
    {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(Config::SAMPLE_MS));

        // 主动 SDO 读取实际力矩和位置
        int16_t actual_torque = 0;
        motor.readActualTorque(actual_torque);

        double actual_pos = 0.0;
        motor.readActualPosition(actual_pos);

        std::cout << "  " << t
                  << "ms | " << actual_torque
                  << " | " << actual_pos
                  << std::endl;
    }

cleanup:
    // ------------------------------------------------------------------
    // 清理：力矩清零 → 切回 IP 模式 → 失能
    // ------------------------------------------------------------------
    std::cout << "\n[Cleanup] 力矩清零..." << std::endl;
    motor.sendTorque(0);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::cout << "[Cleanup] 切回 IP 位置模式..." << std::endl;
    motor.switchToPositionMode(5);

    std::cout << "[Cleanup] 失能..." << std::endl;
    motor.disable();

    std::cout << "[Cleanup] 关闭总线..." << std::endl;
    bus.close();

    std::cout << "[Cleanup] 关闭 CAN 接口..." << std::endl;
    bringup.shutdown(can_cfg);

    std::cout << "\n测试完成。" << std::endl;
    return 0;
}
/**
 * @file    test_motor_driver.cpp
 * @brief   单电机驱动测试程序
 * @details 测试目标：
 *            1. bringup can3
 *            2. 打开 CanBus
 *            3. 创建 MotorDriver (node=1)
 *            4. ping 验证在线
 *            5. clearFault 清错
 *            6. enable 使能
 *            7. configIpMode 配置 IP 模式
 *            8. sendPosition 发小角度位置命令
 *            9. 观察反馈
 *
 * 用法：
 *   sudo ./test_motor_driver <device_index> <node_id>
 *
 * 示例：
 *   sudo ./test_motor_driver 3 1   # 测试 can3 上的 node1
 *
 * ⚠️ 警告：
 *   这个测试会让电机真实运动！
 *   运行前确保：
 *     1. 电机已上电
 *     2. 机械结构无阻碍
 *     3. 有人在旁边，随时可以断电
 *     4. 第一次运行用很小的角度（比如 0.1 rad ≈ 5.7 度）
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <csignal>
#include <cstdlib>
#include <iomanip>

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"
#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/hal/can_frame.hpp"
#include "humanoid_hardware_interface/driver/motor_driver.hpp"

// --------------------------------------------------------------------------
// Ctrl+C 退出
// --------------------------------------------------------------------------
static volatile std::sig_atomic_t g_running = 1;

void signalHandler(int signum)
{
    (void)signum;
    g_running = 0;
    std::cout << "\n收到退出信号，正在安全停止..." << std::endl;
}

void printLine(const std::string& title)
{
    std::cout << "\n======== " << title << " ========" << std::endl;
}

// --------------------------------------------------------------------------
// main
// --------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    std::signal(SIGINT, signalHandler);

    // ── 参数解析 ──
    if (argc < 3) {
        std::cerr << "用法: " << argv[0]
                  << " <device_index> <node_id>" << std::endl;
        std::cerr << "示例: " << argv[0] << " 3 1" << std::endl;
        std::cerr << "  device_index: 3 表示 can3（右臂）" << std::endl;
        std::cerr << "  node_id:      1~7 表示第几个电机" << std::endl;
        return -1;
    }

    const int device_index = std::atoi(argv[1]);
    const int node_id      = std::atoi(argv[2]);

    printLine("单电机驱动测试");
    std::cout << "  device_index = " << device_index
              << " (can" << device_index << ")" << std::endl;
    std::cout << "  node_id      = " << node_id << std::endl;

    // ======================================================================
    // 步骤1：Bringup CAN 接口
    // ======================================================================
    printLine("步骤1: Bringup");

    namespace bu = humanoid_hardware_interface::bringup;

    bu::CanInterfaceConfig can_cfg;
    can_cfg.tty_device      = "/dev/can" + std::to_string(device_index);
    can_cfg.interface_name  = "can" + std::to_string(device_index);
    can_cfg.bitrate         = 1000000;
    can_cfg.description     = "right_arm";

    bu::CanBringup bringup;
    auto br = bringup.prepare(can_cfg);

    if (!br.success) {
        std::cerr << "Bringup 失败: " << br.message << std::endl;
        return -1;
    }

    std::cout << "Bringup 成功: " << br.message << std::endl;

    // ======================================================================
    // 步骤2：打开 CanBus
    // ======================================================================
    printLine("步骤2: 打开 CanBus");

    humanoid_hardware_interface::hal::CanBus::Config bus_cfg;
    bus_cfg.device_index = device_index;
    bus_cfg.baudrate     = 1000;
    bus_cfg.name         = "can" + std::to_string(device_index);

    humanoid_hardware_interface::hal::CanBus bus(bus_cfg);

    // ======================================================================
    // 步骤3：创建 MotorDriver
    // ======================================================================
    printLine("步骤3: 创建 MotorDriver");

    humanoid_hardware_interface::driver::MotorDriver::Config motor_cfg;
    motor_cfg.node_id         = static_cast<uint8_t>(node_id);
    motor_cfg.reduction_ratio = 101;   // 先填101，后面根据实际调
    motor_cfg.direction       = 1.0;
    motor_cfg.name            = "node" + std::to_string(node_id);
    motor_cfg.pos_limit_max   =  0.5;  // 软限位：±0.5 rad ≈ ±28度
    motor_cfg.pos_limit_min   = -0.5;  // 第一次测试用小范围更安全
    motor_cfg.sdo_timeout_ms  = 200;
    motor_cfg.sdo_interval_ms = 30;

    humanoid_hardware_interface::driver::MotorDriver driver(motor_cfg, bus);

    // ── 注册 CanBus 回调，把帧转发给 MotorDriver ──
    bus.setRecvCb([&driver](
        const humanoid_hardware_interface::hal::CanFrame& frame)
    {
        driver.onFrame(frame);
    });

    // ── 打开 CanBus ──
    if (!bus.open()) {
        std::cerr << "CanBus::open() 失败" << std::endl;
        return -1;
    }

    std::cout << "CanBus 已打开" << std::endl;

    // ======================================================================
    // 步骤4：ping
    // ======================================================================
    printLine("步骤4: Ping");

    if (!driver.ping()) {
        std::cerr << "Ping 失败，电机可能离线" << std::endl;
        bus.close();
        return -1;
    }

    // ======================================================================
    // 步骤5：清错
    // ======================================================================
    printLine("步骤5: 清除故障");

    driver.clearFault();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // ======================================================================
    // 步骤6：使能
    // ======================================================================
    printLine("步骤6: 使能");

    if (!driver.enable()) {
        std::cerr << "使能失败" << std::endl;
        bus.close();
        return -1;
    }

    // ======================================================================
    // 步骤7：配置 IP 模式
    // ======================================================================
    printLine("步骤7: 配置 IP 模式");

    if (!driver.configIpMode(5)) {
        std::cerr << "IP 模式配置失败" << std::endl;
        bus.close();
        return -1;
    }

    // ======================================================================
    // 步骤8：发送位置命令
    // ⚠️ 电机会真实运动！
    // ======================================================================
    printLine("步骤8: 发送位置命令（电机将运动）");

    // 位置序列：先到 0.2rad，再到 -0.2rad，再回到 0
    struct PosStep {
        double pos_rad;
        int    hold_ms;
        const char* desc;
    };

    PosStep steps[] = {
        { 0.0,  500, "初始位置 0.0 rad"},
        { 0.2, 2000, "目标1: 0.2 rad (~11度)"},
        {-0.2, 2000, "目标2: -0.2 rad (~-11度)"},
        { 0.0, 1000, "回到零位 0.0 rad"},
    };

    for (const auto& step : steps) {
        if (!g_running) break;

        std::cout << "\n  [位置命令] " << step.desc << std::endl;

        // 每 5ms 发一次位置命令（IP 模式要求周期发送）
        int elapsed = 0;
        while (elapsed < step.hold_ms && g_running) {
            bool ok = driver.sendPosition(step.pos_rad);
            if (!ok) {
                std::cerr << "  发送位置命令失败" << std::endl;
                break;
            }

            // 打印当前状态
            auto fb = driver.getFeedback();
            std::cout << "\r  "
                      << "目标=" << std::fixed << std::setprecision(4)
                      << step.pos_rad << " rad  "
                      << "实际=" << fb.position << " rad  "
                      << "力矩=" << fb.torque << "  "
                      << "状态="
                      << humanoid_hardware_interface::driver
                         ::motorStatusToString(driver.getStatus())
                      << "    " << std::flush;

            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            elapsed += 5;
        }

        std::cout << std::endl;
    }

    // ======================================================================
    // 步骤9：失能
    // ======================================================================
    printLine("步骤9: 失能");

    driver.disable();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // ======================================================================
    // 步骤10：关闭
    // ======================================================================
    printLine("步骤10: 关闭");

    bus.close();

    // ── 最终状态 ──
    printLine("测试结果");

    auto fb = driver.getFeedback();
    std::cout << "  最终状态: "
              << humanoid_hardware_interface::driver
                 ::motorStatusToString(driver.getStatus())
              << std::endl;
    std::cout << "  最终位置: "
              << std::fixed << std::setprecision(4)
              << fb.position << " rad" << std::endl;
    std::cout << "  测试完成" << std::endl;

    return 0;
}
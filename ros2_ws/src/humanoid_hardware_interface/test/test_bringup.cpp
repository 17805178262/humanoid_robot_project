/**
 * @file    test_bringup.cpp
 * @brief   CAN Bringup 测试程序
 * @details 测试 CanBringup 模块：
 *            1. 准备 can2/can3/can4
 *            2. 验证接口状态
 *            3. 打开 CanBus 发送测试帧
 *            4. 验证通信是否正常
 *
 * 用法：
 *   sudo ./test_bringup
 *
 * 注意：需要 sudo 权限（slcand 和 ip link 需要 root）
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <csignal>
#include <vector>

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"
#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/hal/can_frame.hpp"

// Ctrl+C 退出
static volatile std::sig_atomic_t g_running = 1;

void signalHandler(int signum)
{
    (void)signum;
    g_running = 0;
    std::cout << "\n收到退出信号..." << std::endl;
}

void printLine(const std::string& title)
{
    std::cout << "\n======== " << title << " ========" << std::endl;
}

int main()
{
    std::signal(SIGINT, signalHandler);

    printLine("CAN Bringup 测试");

    // ======================================================================
    // 步骤1：配置三路 CAN
    // ======================================================================
    printLine("步骤1: 配置");

    namespace bu = humanoid_hardware_interface::bringup;

    // 根据你的机器人实际配置
    std::vector<bu::CanInterfaceConfig> can_configs = {
        {"/dev/can2", "can2", 1000000, "body"},
        {"/dev/can3", "can3", 1000000, "right_arm"},
        {"/dev/can4", "can4", 1000000, "left_arm"},
    };

    for (const auto& cfg : can_configs) {
        std::cout << "  " << cfg.interface_name
                  << " (" << cfg.description << ")"
                  << " tty=" << cfg.tty_device
                  << " bitrate=" << cfg.bitrate
                  << std::endl;
    }

    // ======================================================================
    // 步骤2：Bringup 所有接口
    // ======================================================================
    printLine("步骤2: Bringup");

    bu::CanBringup bringup;
    auto results = bringup.prepareAll(can_configs);

    // 检查结果
    bool all_ok = true;
    for (size_t i = 0; i < results.size(); ++i) {
        std::cout << "  " << can_configs[i].interface_name << ": "
                  << (results[i].success ? "✅ " : "❌ ")
                  << results[i].message << std::endl;

        if (!results[i].success) {
            all_ok = false;
        }
    }

    if (!all_ok) {
        std::cerr << "\n  部分接口准备失败，但继续测试已成功的接口"
                  << std::endl;
    }

    // ======================================================================
    // 步骤3：对每个成功的接口，打开 CanBus 并发送测试帧
    // ======================================================================
    printLine("步骤3: 通信测试");

    for (size_t i = 0; i < results.size(); ++i) {
        if (!results[i].success) {
            std::cout << "  跳过 " << can_configs[i].interface_name
                      << "（bringup 失败）" << std::endl;
            continue;
        }

        // 确定 device_index
        // 从 interface_name 提取数字
        // "can3" → 3
        int dev_idx = 0;
        std::string name = can_configs[i].interface_name;
        if (name.size() > 3) {
            dev_idx = std::stoi(name.substr(3));
        }

        std::cout << "\n  测试 " << name << " (device_index="
                  << dev_idx << ") ..." << std::endl;

        // 创建 CanBus
        humanoid_hardware_interface::hal::CanBus::Config bus_cfg;
        bus_cfg.device_index = dev_idx;
        bus_cfg.baudrate = 1000;
        bus_cfg.name = can_configs[i].description;

        humanoid_hardware_interface::hal::CanBus bus(bus_cfg);

        // 注册回调
        std::atomic<int> rx_count{0};
        bus.setRecvCb([&rx_count, &name](
            const humanoid_hardware_interface::hal::CanFrame& frame)
        {
            int count = rx_count.fetch_add(1) + 1;
            std::cout << "  [" << name << " RX #" << count << "] "
                      << frame.toString() << std::endl;
        });

        // 打开
        if (!bus.open()) {
            std::cerr << "  " << name << " CanBus::open() 失败"
                      << std::endl;
            continue;
        }

        // 发送 SDO 读请求给 node 1
        humanoid_hardware_interface::hal::CanFrame frame;
        frame.id      = 0x601;
        frame.len     = 8;
        frame.data[0] = 0x40;
        frame.data[1] = 0x00;
        frame.data[2] = 0x10;
        frame.data[3] = 0x00;

        bool ok = bus.send(frame);
        std::cout << "  " << name << " 发送SDO给node1: "
                  << (ok ? "成功" : "失败") << std::endl;

        // 等待1秒看回复
        std::this_thread::sleep_for(std::chrono::seconds(1));

        std::cout << "  " << name << " 收到 "
                  << rx_count.load() << " 帧" << std::endl;

        // 关闭
        bus.close();
    }

    // ======================================================================
    // 步骤4：总结
    // ======================================================================
    printLine("测试总结");

    for (size_t i = 0; i < results.size(); ++i) {
        std::cout << "  " << can_configs[i].interface_name
                  << " (" << can_configs[i].description << "): "
                  << (results[i].success ? "✅" : "❌")
                  << std::endl;
    }

    std::cout << "\n  测试完成" << std::endl;
    return 0;
}
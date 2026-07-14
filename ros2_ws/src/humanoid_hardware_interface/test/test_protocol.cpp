/**
 * @file    test_protocol.cpp
 * @brief   协议层测试程序
 * @details 测试目标：
 *            1. 配置电机 TPDO 自动上报
 *            2. 解析收到的位置/速度/力矩/状态
 *            3. 实时显示7个电机的状态
 *
 * 用法：
 *   ./test_protocol <device_index>
 *
 * 示例：
 *   ./test_protocol 3     测试右臂 can3
 *   ./test_protocol 2     测试身体 can2
 *   ./test_protocol 4     测试左臂 can4
 *
 * 注意：
 *   这个测试不会让电机运动
 *   只是配置 TPDO 然后被动接收解析数据
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <csignal>
#include <cstdlib>
#include <vector>
#include <mutex>
#include <iomanip>

#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/hal/can_frame.hpp"
#include "humanoid_hardware_interface/protocol/canopen_protocol.hpp"
#include "humanoid_hardware_interface/protocol/canopen_types.hpp"
#include "humanoid_hardware_interface/protocol/motor_feedback.hpp"

// --------------------------------------------------------------------------
// Ctrl+C 优雅退出
// --------------------------------------------------------------------------
static volatile std::sig_atomic_t g_running = 1;

void signalHandler(int signum)
{
    (void)signum;
    g_running = 0;
    std::cout << "\n收到退出信号，正在关闭..." << std::endl;
}

void printLine(const std::string& title)
{
    std::cout << "\n======== " << title << " ========" << std::endl;
}

// --------------------------------------------------------------------------
// 常量
// --------------------------------------------------------------------------

/// 右臂7个电机的减速比
/// 你需要根据实际电机修改这些值
/// 如果你不确定，先全部填101，后面再调
static const int MOTOR_REDUCTION_RATIOS[7] = {
    101,   // 关节1
    101,   // 关节2
    101,   // 关节3
    101,   // 关节4
    101,   // 关节5
    101,   // 关节6
    101    // 关节7
};

/// 电机数量
static const int MOTOR_COUNT = 7;

// --------------------------------------------------------------------------
// 主函数
// --------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    std::signal(SIGINT, signalHandler);

    // ── 解析命令行参数 ──
    if (argc < 2) {
        std::cerr << "用法: " << argv[0] << " <device_index>" << std::endl;
        std::cerr << "示例: " << argv[0] << " 3   (测试右臂 can3)" << std::endl;
        return -1;
    }

    const int device_index = std::atoi(argv[1]);

    // 根据 device_index 设置名称
    std::string bus_name;
    switch (device_index) {
        case 2: bus_name = "body";      break;
        case 3: bus_name = "right_arm"; break;
        case 4: bus_name = "left_arm";  break;
        default: bus_name = "can" + std::to_string(device_index); break;
    }

    printLine("协议层测试");
    std::cout << "  总线: can" << device_index
              << " (" << bus_name << ")" << std::endl;

    // ======================================================================
    // 步骤1：创建协议对象（每个电机一个）
    // ======================================================================
    printLine("步骤1: 创建协议对象");

    // 存放7个电机的协议对象
    std::vector<humanoid_hardware_interface::protocol::CanopenProtocol> protocols;

    for (int i = 0; i < MOTOR_COUNT; ++i) {
        humanoid_hardware_interface::protocol::CanopenProtocol::Config pcfg;
        pcfg.node_id         = i + 1;                  // 节点ID 1~7
        pcfg.reduction_ratio = MOTOR_REDUCTION_RATIOS[i];
        pcfg.direction       = 1.0;                    // 正方向

        protocols.emplace_back(pcfg);

        std::cout << "  电机 " << (i + 1)
                  << ": node_id=" << pcfg.node_id
                  << " rdc=" << pcfg.reduction_ratio
                  << std::endl;
    }

    // 存放7个电机的反馈数据
    std::vector<humanoid_hardware_interface::protocol::MotorFeedback> feedbacks(MOTOR_COUNT);

    // 保护反馈数据的互斥锁（回调线程写，主线程读）
    std::mutex fb_mutex;

    // ======================================================================
    // 步骤2：创建并打开 CAN 总线
    // ======================================================================
    printLine("步骤2: 打开 CAN 总线");

    humanoid_hardware_interface::hal::CanBus::Config bus_cfg;
    bus_cfg.device_index = device_index;
    bus_cfg.baudrate     = 1000;
    bus_cfg.name         = bus_name;

    humanoid_hardware_interface::hal::CanBus bus(bus_cfg);

    // ── 注册接收回调 ──
    // 回调里用协议对象解析帧，更新反馈数据
    bus.setRecvCb([&protocols, &feedbacks, &fb_mutex](
        const humanoid_hardware_interface::hal::CanFrame& frame)
    {
        std::lock_guard<std::mutex> lock(fb_mutex);

        // 尝试让每个协议对象解析这一帧
        // 只有帧ID匹配的那个对象会返回 true
        for (int i = 0; i < MOTOR_COUNT; ++i) {
            if (protocols[i].parseFrame(frame, feedbacks[i])) {
                break;  // 已经被某个电机解析了，不需要继续
            }
        }
    });

    // ── 打开总线 ──
    if (!bus.open()) {
        std::cerr << "打开 can" << device_index << " 失败！" << std::endl;
        return -1;
    }

    std::cout << "  总线已打开" << std::endl;

    // ======================================================================
    // 步骤3：配置 TPDO（让电机自动上报位置/力矩）
    // ======================================================================
    printLine("步骤3: 配置 TPDO");

    // TPDO 配置需要通过 SDO 写入，每帧之间要留间隔
    const int SDO_DELAY_MS = 20;

    for (int i = 0; i < MOTOR_COUNT; ++i) {
        std::cout << "  配置电机 " << (i + 1) << " TPDO ..." << std::endl;

        // 先重置节点（让 TPDO 配置生效需要先重置）
        auto nmt_reset = protocols[i].buildNmtCmd(
            humanoid_hardware_interface::protocol::NmtCommand::RESET_NODE);
        bus.send(nmt_reset);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // 启动节点
        auto nmt_start = protocols[i].buildNmtCmd(
            humanoid_hardware_interface::protocol::NmtCommand::START_NODE);
        bus.send(nmt_start);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        // 发送 TPDO 配置序列（每100ms上报一次）
        auto tpdo_seq = protocols[i].buildTpdoConfigSeq(100);

        for (const auto& frame : tpdo_seq) {
            bus.send(frame);
            std::this_thread::sleep_for(
                std::chrono::milliseconds(SDO_DELAY_MS));
        }

        std::cout << "  电机 " << (i + 1)
                  << " TPDO 配置完成（"
                  << tpdo_seq.size() << " 帧）" << std::endl;
    }

    std::cout << "\n  所有电机 TPDO 配置完成" << std::endl;

    // ======================================================================
    // 步骤4：实时显示电机状态
    // ======================================================================
    printLine("步骤4: 实时显示 (Ctrl+C 退出)");

    std::cout << "\n"
              << std::left
              << std::setw(8)  << "电机"
              << std::setw(14) << "位置(rad)"
              << std::setw(14) << "速度(rad/s)"
              << std::setw(10) << "力矩"
              << std::setw(10) << "错误"
              << std::setw(8)  << "TPDO1"
              << std::setw(8)  << "TPDO2"
              << std::endl;

    std::cout << std::string(72, '-') << std::endl;

    int display_count = 0;
    while (g_running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        display_count++;

        // 每次刷新清屏效果：打印分隔线
        if (display_count > 1) {
            // 光标上移 MOTOR_COUNT 行（覆盖之前的输出）
            for (int i = 0; i < MOTOR_COUNT; ++i) {
                std::cout << "\033[A";  // ANSI 转义码：光标上移一行
            }
        }

        // 加锁读取反馈数据
        std::lock_guard<std::mutex> lock(fb_mutex);

        for (int i = 0; i < MOTOR_COUNT; ++i) {
            const auto& fb = feedbacks[i];

            std::cout << std::left
                      << std::setw(8)  << ("M" + std::to_string(i + 1))
                      << std::right << std::fixed << std::setprecision(4)
                      << std::setw(12) << fb.position << "  "
                      << std::setw(12) << fb.velocity << "  "
                      << std::setw(8)  << fb.torque   << "  "
                      << std::left
                      << std::setw(10) << (fb.hasError() ? fb.errorString() : "OK")
                      << std::setw(8)  << (fb.tpdo1_received ? "Y" : "-")
                      << std::setw(8)  << (fb.tpdo2_received ? "Y" : "-")
                      << std::endl;
        }
    }

    // ======================================================================
    // 步骤5：关闭
    // ======================================================================
    printLine("步骤5: 关闭");

    bus.close();

    // ── 最终统计 ──
    printLine("测试结果");

    {
        std::lock_guard<std::mutex> lock(fb_mutex);

        int tpdo1_count = 0;
        int tpdo2_count = 0;

        for (int i = 0; i < MOTOR_COUNT; ++i) {
            if (feedbacks[i].tpdo1_received) tpdo1_count++;
            if (feedbacks[i].tpdo2_received) tpdo2_count++;
        }

        std::cout << "  收到 TPDO1 的电机数: " << tpdo1_count
                  << " / " << MOTOR_COUNT << std::endl;
        std::cout << "  收到 TPDO2 的电机数: " << tpdo2_count
                  << " / " << MOTOR_COUNT << std::endl;

        if (tpdo1_count == MOTOR_COUNT && tpdo2_count == MOTOR_COUNT) {
            std::cout << "  结论: 协议层完全正常 ✅" << std::endl;
        } else if (tpdo1_count > 0 || tpdo2_count > 0) {
            std::cout << "  结论: 部分电机通信正常" << std::endl;
        } else {
            std::cout << "  结论: 未收到 TPDO 数据" << std::endl;
            std::cout << "  可能原因:" << std::endl;
            std::cout << "    1. TPDO 配置未生效（电机可能不支持这种配置方式）" << std::endl;
            std::cout << "    2. 电机需要先使能才能上报" << std::endl;
            std::cout << "    3. 减速比配置不对" << std::endl;
        }
    }

    std::cout << std::endl;
    return 0;
}
/**
 * @file    test_can_bus.cpp
 * @brief   CAN总线测试程序（支持命令行参数）
 *
 * 用法：
 *   ./test_can_bus <device_index>
 *
 * 示例：
 *   ./test_can_bus 3        测试 can3（右臂）
 *   ./test_can_bus 2        测试 can2（身体）
 *   ./test_can_bus 4        测试 can4（左臂）
 *
 * 你的机器人CAN分配：
 *   can2 = 身体
 *   can3 = 右臂（7个电机，node_id 1~7）
 *   can4 = 左臂（7个电机，node_id 1~7）
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <csignal>
#include <cstdlib>     // std::atoi

#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/hal/can_frame.hpp"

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
// 主函数
// --------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    // 注册 Ctrl+C 处理
    std::signal(SIGINT, signalHandler);

    // ── 解析命令行参数 ──
    if (argc < 2) {
        std::cerr << "用法: " << argv[0] << " <device_index>" << std::endl;
        std::cerr << std::endl;
        std::cerr << "示例:" << std::endl;
        std::cerr << "  " << argv[0] << " 2    测试 can2（身体）" << std::endl;
        std::cerr << "  " << argv[0] << " 3    测试 can3（右臂）" << std::endl;
        std::cerr << "  " << argv[0] << " 4    测试 can4（左臂）" << std::endl;
        return -1;
    }

    // 第一个参数：device_index
    int device_index = std::atoi(argv[1]);

    // 根据 device_index 自动设置名称
    std::string bus_name;
    switch (device_index) {
        case 2: bus_name = "body";      break;
        case 3: bus_name = "right_arm"; break;
        case 4: bus_name = "left_arm";  break;
        default: bus_name = "can" + std::to_string(device_index); break;
    }

    printLine("CAN 总线测试");

    // ── 步骤1：配置 ──
    printLine("步骤1: 配置");

    humanoid_hardware_interface::hal::CanBus::Config cfg;
    cfg.device_index = device_index;
    cfg.baudrate     = 1000;
    cfg.name         = bus_name;

    std::cout << "  device_index = " << cfg.device_index
              << " (对应 can" << cfg.device_index << ")" << std::endl;
    std::cout << "  baudrate     = " << cfg.baudrate << std::endl;
    std::cout << "  name         = " << cfg.name << std::endl;

    // ── 步骤2：创建 CanBus 对象 ──
    printLine("步骤2: 创建 CanBus");

    humanoid_hardware_interface::hal::CanBus bus(cfg);
    std::cout << "  CanBus 对象已创建" << std::endl;

    // ── 步骤3：注册接收回调 ──
    printLine("步骤3: 注册接收回调");

    std::atomic<int> recv_count{0};

    bus.setRecvCb([&recv_count](
        const humanoid_hardware_interface::hal::CanFrame& frame)
    {
        int count = recv_count.fetch_add(1) + 1;

        // 解析 CANopen 帧类型
        int node_id = frame.id & 0x7F;         // 低7位是节点ID
        int func_code = frame.id & 0x780;       // 高4位是功能码

        std::string frame_type;
        switch (func_code) {
            case 0x080: frame_type = "EMCY";     break;  // 紧急帧
            case 0x180: frame_type = "TPDO1";    break;  // 位置+速度
            case 0x280: frame_type = "TPDO2";    break;  // 力矩+状态+错误
            case 0x580: frame_type = "SDO_RESP"; break;  // SDO响应
            case 0x700: frame_type = "HEARTBEAT"; break; // 心跳
            default:    frame_type = "OTHER";    break;
        }

        std::cout << "  [RX #" << std::dec << count << "] "
                  << frame_type
                  << " node=" << node_id
                  << " " << frame.toString()
                  << std::endl;
    });

    std::cout << "  回调已注册" << std::endl;

    // ── 步骤4：打开设备 ──
    printLine("步骤4: 打开设备");

    if (!bus.open()) {
        std::cerr << "\n  !! 打开失败 !!" << std::endl;
        std::cerr << "  请检查：" << std::endl;
        std::cerr << "    1. USB转CAN设备是否已插入" << std::endl;
        std::cerr << "    2. 是否需要 sudo 权限" << std::endl;
        std::cerr << "    3. can" << device_index
                  << " 是否已通过 slcand 创建" << std::endl;
        std::cerr << "    4. 是否已运行 set_can_ruls.sh" << std::endl;
        return -1;
    }

    std::cout << "  设备已打开" << std::endl;

    // ── 步骤5：向所有7个电机发送 SDO 读请求 ──
    // 读取每个电机的设备类型（对象字典 0x1000）
    // 如果电机在线，会回复 SDO 响应帧
    printLine("步骤5: 向 node 1~7 发送 SDO 读请求");

    for (int node_id = 1; node_id <= 7; ++node_id) {
        humanoid_hardware_interface::hal::CanFrame frame;
        frame.id      = 0x600 + node_id;   // SDO 请求 COB-ID
        frame.len     = 8;
        frame.data[0] = 0x40;              // SDO 读请求命令字
        frame.data[1] = 0x00;              // 索引低字节 (0x1000)
        frame.data[2] = 0x10;              // 索引高字节
        frame.data[3] = 0x00;              // 子索引
        frame.data[4] = 0x00;
        frame.data[5] = 0x00;
        frame.data[6] = 0x00;
        frame.data[7] = 0x00;

        bool ok = bus.send(frame);
        std::cout << "  node " << node_id << ": "
                  << (ok ? "发送成功" : "发送失败") << std::endl;

        // 每个电机之间稍等一下，避免总线拥堵
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    // ── 步骤6：等待接收 ──
    printLine("步骤6: 等待接收 (Ctrl+C 退出, 最长30秒)");

    std::cout << "  如果电机在线且已上电，应该能收到 SDO 响应" << std::endl;
    std::cout << "  如果电机配置了 TPDO，还会持续收到位置/力矩数据" << std::endl;
    std::cout << std::endl;

    int seconds = 0;
    while (g_running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        seconds++;
        std::cout << "  [" << seconds << "s] "
                  << "已收到 " << recv_count.load() << " 帧"
                  << std::endl;
        if (seconds >= 30) {
            std::cout << "  30秒到，自动退出" << std::endl;
            break;
        }
    }

    // ── 步骤7：关闭设备 ──
    printLine("步骤7: 关闭设备");

    bus.close();

    // ── 结果 ──
    printLine("测试结果");

    int total = recv_count.load();
    std::cout << "  测试总线: can" << device_index
              << " (" << bus_name << ")" << std::endl;
    std::cout << "  总共收到: " << total << " 帧" << std::endl;

    if (total > 0) {
        std::cout << "  结论: CAN通道正常，电机在线 ✅" << std::endl;
    } else {
        std::cout << "  结论: 未收到数据" << std::endl;
        std::cout << "  可能原因:" << std::endl;
        std::cout << "    1. 电机未上电" << std::endl;
        std::cout << "    2. can" << device_index
                  << " 上没有 node 1~7 的电机" << std::endl;
        std::cout << "    3. CAN线没接好" << std::endl;
        std::cout << "    4. 波特率不匹配" << std::endl;
    }

    std::cout << std::endl;
    return 0;
}
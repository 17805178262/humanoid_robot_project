/**
 * @file    can_bringup.cpp
 * @brief   CAN接口系统级准备模块（实现）
 * @details 通过系统命令（slcand / ip link）准备 CAN 硬件环境
 */

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>    // std::system
#include <cstdio>     // popen / pclose
#include <fstream>    // std::ifstream（检查文件存在）
#include <sstream>

namespace humanoid_hardware_interface {
namespace bringup {

// ==========================================================================
// prepare - 准备单路 CAN 接口
// ==========================================================================
BringupResult CanBringup::prepare(const CanInterfaceConfig& config)
{
    BringupResult result;

    std::cout << "[CanBringup] 准备 " << config.interface_name
              << " (" << config.description << ")" << std::endl;

    // ------------------------------------------------------------------
    // 第1步：检查 tty 设备是否存在
    // ------------------------------------------------------------------
    std::cout << "[CanBringup] 检查设备 " << config.tty_device
              << " ..." << std::endl;

    if (!fileExists(config.tty_device)) {
        result.success = false;
        result.message = "设备不存在: " + config.tty_device +
                         "，请检查 USB-CAN 是否插入,udev 规则是否正确";
        std::cerr << "[CanBringup] " << result.message << std::endl;
        return result;
    }

    std::cout << "[CanBringup] 设备存在: " << config.tty_device
              << std::endl;

    // ------------------------------------------------------------------
    // 第2步：清理可能残留的 slcand 进程
    // ------------------------------------------------------------------
    std::cout << "[CanBringup] 清理残留 slcand 进程 ("
              << config.interface_name << ") ..." << std::endl;

    // 先尝试把接口 down 掉（如果还存在的话）
    {
        std::string cmd = "sudo ip link set " +
                          config.interface_name + " down 2>/dev/null";
        execCommand(cmd);
    }

    // 杀掉匹配的 slcand 进程
    {
        std::string cmd = "sudo pkill -f 'slcand.*" +
                          config.interface_name + "' 2>/dev/null";
        execCommand(cmd);
    }

    // 等一下让系统回收资源
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // ------------------------------------------------------------------
    // 第3步：启动 slcand
    // ------------------------------------------------------------------
    std::string slcand_s = bitrateToSlcandParam(config.bitrate);

    std::string slcand_cmd = "sudo slcand -o -c -f -s" + slcand_s +
                             " -S " + std::to_string(config.bitrate) +
                             " " + config.tty_device +
                             " " + config.interface_name;

    std::cout << "[CanBringup] 启动 slcand: " << slcand_cmd << std::endl;

    int ret = execCommand(slcand_cmd);
    if (ret != 0) {
        result.success = false;
        result.message = "slcand 启动失败，命令: " + slcand_cmd +
                         "，返回码: " + std::to_string(ret);
        std::cerr << "[CanBringup] " << result.message << std::endl;
        return result;
    }

    // 等待 slcand 创建接口
    std::cout << "[CanBringup] 等待接口 " << config.interface_name
              << " 出现 ..." << std::endl;

    bool appeared = false;
    for (int i = 0; i < 10; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        if (interfaceExists(config.interface_name)) {
            appeared = true;
            break;
        }
    }

    if (!appeared) {
        result.success = false;
        result.message = "slcand 启动后接口 " + config.interface_name +
                         " 未出现（等待2秒超时）";
        std::cerr << "[CanBringup] " << result.message << std::endl;
        return result;
    }

    std::cout << "[CanBringup] 接口 " << config.interface_name
              << " 已出现" << std::endl;

    // ------------------------------------------------------------------
    // 第4步：拉起接口
    // ------------------------------------------------------------------
    std::string up_cmd = "sudo ip link set " +
                         config.interface_name + " up";

    std::cout << "[CanBringup] 拉起接口: " << up_cmd << std::endl;

    ret = execCommand(up_cmd);
    if (ret != 0) {
        result.success = false;
        result.message = "ip link set up 失败，命令: " + up_cmd +
                         "，返回码: " + std::to_string(ret);
        std::cerr << "[CanBringup] " << result.message << std::endl;
        return result;
    }

    // 等一下让状态生效
    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    // ------------------------------------------------------------------
    // 第5步：验证接口状态
    // ------------------------------------------------------------------
    std::cout << "[CanBringup] 验证接口状态 ..." << std::endl;

    if (!isInterfaceUp(config.interface_name)) {
        result.success = false;
        result.message = "接口 " + config.interface_name +
                         " 拉起后状态仍不是 UP";
        std::cerr << "[CanBringup] " << result.message << std::endl;
        return result;
    }

    // ------------------------------------------------------------------
    // 成功
    // ------------------------------------------------------------------
    result.success = true;
    result.message = config.interface_name + " (" +
                     config.description + ") 准备就绪";

    std::cout << "[CanBringup] ✅ " << result.message << std::endl;
    return result;
}

// ==========================================================================
// prepareAll - 准备多路 CAN 接口
// ==========================================================================
std::vector<BringupResult> CanBringup::prepareAll(
    const std::vector<CanInterfaceConfig>& configs)
{
    std::vector<BringupResult> results;
    results.reserve(configs.size());

    std::cout << "[CanBringup] 准备 " << configs.size()
              << " 路 CAN 接口" << std::endl;

    for (const auto& cfg : configs) {
        results.push_back(prepare(cfg));
    }

    // 打印总结
    int success_count = 0;
    for (const auto& r : results) {
        if (r.success) {
            success_count++;
        }
    }

    std::cout << "\n[CanBringup] 总结: " << success_count
              << "/" << configs.size() << " 路准备成功"
              << std::endl;

    return results;
}

// ==========================================================================
// shutdown - 关闭单路 CAN 接口
// ==========================================================================
BringupResult CanBringup::shutdown(const CanInterfaceConfig& config)
{
    BringupResult result;

    std::cout << "[CanBringup] 关闭 " << config.interface_name
              << " (" << config.description << ")" << std::endl;

    // 拉下接口
    {
        std::string cmd = "sudo ip link set " +
                          config.interface_name + " down 2>/dev/null";
        execCommand(cmd);
    }

    // 杀 slcand
    {
        std::string cmd = "sudo pkill -f 'slcand.*" +
                          config.interface_name + "' 2>/dev/null";
        execCommand(cmd);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    result.success = true;
    result.message = config.interface_name + " 已关闭";

    std::cout << "[CanBringup] " << result.message << std::endl;
    return result;
}

// ==========================================================================
// shutdownAll - 关闭所有 CAN 接口
// ==========================================================================
std::vector<BringupResult> CanBringup::shutdownAll(
    const std::vector<CanInterfaceConfig>& configs)
{
    std::vector<BringupResult> results;
    results.reserve(configs.size());

    for (const auto& cfg : configs) {
        results.push_back(shutdown(cfg));
    }

    return results;
}

// ==========================================================================
// isInterfaceUp - 检查接口是否 UP
// ==========================================================================
bool CanBringup::isInterfaceUp(const std::string& interface_name)
{
    // 读取 /sys/class/net/<interface>/operstate
    // 或者用 ip link show 的输出来判断
    //
    // 对 slcan 设备，operstate 可能是 "unknown"
    // 所以我们用另一种方式：检查 flags 里有没有 UP
    //
    // 方法：读取 /sys/class/net/<interface>/flags
    //   flags 是一个十六进制数
    //   IFF_UP = 0x1
    //   如果 flags & 0x1 != 0，说明接口是 UP 的

    std::string flags_path = "/sys/class/net/" +
                             interface_name + "/flags";

    std::ifstream ifs(flags_path);
    if (!ifs.is_open()) {
        // 文件不存在 → 接口不存在
        return false;
    }

    std::string flags_str;
    std::getline(ifs, flags_str);
    ifs.close();

    if (flags_str.empty()) {
        return false;
    }

    // flags_str 类似 "0x1003" 或 "0x41"
    unsigned long flags = 0;
    try {
        flags = std::stoul(flags_str, nullptr, 16);
    } catch (...) {
        return false;
    }

    // IFF_UP = 0x1
    return (flags & 0x1) != 0;
}

// ==========================================================================
// 内部工具函数
// ==========================================================================

int CanBringup::execCommand(const std::string& cmd)
{
    // std::system 执行 shell 命令
    // 返回值是命令的退出码
    // 注意：这个函数会阻塞直到命令执行完毕
    int ret = std::system(cmd.c_str());

    // std::system 返回的是 waitpid 的结果
    // 需要用 WEXITSTATUS 提取真正的退出码
    if (ret == -1) {
        return -1;  // fork 失败
    }
    return WEXITSTATUS(ret);
}

bool CanBringup::fileExists(const std::string& path)
{
    std::ifstream ifs(path);
    return ifs.good();
}

bool CanBringup::interfaceExists(const std::string& interface_name)
{
    // 检查 /sys/class/net/<interface> 目录是否存在
    std::string sysfs_path = "/sys/class/net/" + interface_name;
    return fileExists(sysfs_path + "/flags");
}

std::string CanBringup::bitrateToSlcandParam(int bitrate)
{
    // slcand -s 参数对照表：
    //   s0 = 10k
    //   s1 = 20k
    //   s2 = 50k
    //   s3 = 100k
    //   s4 = 125k
    //   s5 = 250k
    //   s6 = 500k
    //   s7 = 800k
    //   s8 = 1M
    switch (bitrate) {
        case 10000:    return "0";
        case 20000:    return "1";
        case 50000:    return "2";
        case 100000:   return "3";
        case 125000:   return "4";
        case 250000:   return "5";
        case 500000:   return "6";
        case 800000:   return "7";
        case 1000000:  return "8";
        default:
            std::cerr << "[CanBringup] 未知波特率: " << bitrate
                      << "，默认使用 s8 (1Mbps)" << std::endl;
            return "8";
    }
}

} // namespace bringup
} // namespace humanoid_hardware_interface
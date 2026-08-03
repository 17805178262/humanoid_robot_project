/**
 * @file    can_bus.cpp
 * @brief   CAN总线管理类（实现）
 * @details 所有厂商库相关的代码都在这个文件里
 *
 * 关键设计：
 *   1. 厂商头文件只在这里包含，不污染 .hpp
 *   2. 全局回调函数只在这里定义，对外不可见
 *   3. 全局注册表只在这里使用，用匿名命名空间隐藏
 *
 * 回调数据流：
 *   厂商库内部线程收到CAN数据
 *     → globalRecvCb()（本文件中的全局C函数）
 *       → g_registry[devIndex].cb（注册表里存的回调副本）
 *         → 用户的 lambda / 函数（上层业务逻辑）
 */

// --------------------------------------------------------------------------
// 头文件
// --------------------------------------------------------------------------

// 我们自己的头文件（放在最前面）
#include "humanoid_hardware_interface/hal/can_bus.hpp"

// 厂商头文件（只在 .cpp 里包含，.hpp 里不包含）
#include "humanoid_hardware_interface/hal/harmonic/eu_harmonic.h"

// 标准库
#include <cstring>      // std::memcpy
#include <iostream>     // std::cout, std::cerr
#include <array>

namespace humanoid_hardware_interface {
namespace hal {

// ==========================================================================
// 匿名命名空间
//
// 这里面的所有东西只在当前 .cpp 文件内可见
// 其他 .cpp 文件看不到，链接时也不会冲突
// 等价于 C 语言的 static 全局变量/函数
//
// 放在这里的内容：
//   - 全局注册表（多路CAN设备的路由表）
//   - 辅助转换函数
//   - 注册给厂商库的全局回调函数
// ==========================================================================
namespace{

/// 最大支持的 CAN 设备数量
/// constexpr：编译期常量，比 #define 更安全（有类型检查）
constexpr unsigned int kMaxDevices = 8;

/**
 * @brief 全局注册表条目
 *
 * 为什么需要这个？
 *   厂商库只支持注册一个全局回调函数
 *   但我们有多个 CanBus 对象（左臂、右臂、身体各一个）
 *   回调来了只知道 devIndex（第几个设备）
 *   需要一个表来查找"devIndex 对应哪个 CanBus"
 *
 * 为什么要存回调副本（cb）？
 *   因为全局回调函数在匿名命名空间里
 *   不能直接访问 CanBus 的 private 成员（recv_cb_）
 *   所以在 setRecvCb() 时把回调同步到这个表里
 *   全局回调直接调用表里的副本，不需要访问 private
 */
struct BusEntry
{
    CanBus*      bus {nullptr};   // 对应的 CanBus 对象指针
    CanReceiveCb cb;              // 接收回调的副本
};

/// 全局注册表
/// g_registry[0] = 第0个设备
/// g_registry[1] = 第1个设备
/// ...
BusEntry g_registry[kMaxDevices] = {};

// --------------------------------------------------------------------------
// 辅助函数
// --------------------------------------------------------------------------

/**
 * @brief 将 int 波特率转换为厂商枚举值
 *
 * @param baudrate 整数波特率（如 1000）
 * @return 厂商枚举值
 *
 * 为什么需要这个函数？
 *   我们的 Config 用 int 存波特率（通用，不依赖厂商）
 *   但厂商 API 要求传入 harmonic_Baudrate 枚举值
 *   这个函数做转换
 */
constexpr std::array<std::pair<int, harmonic_Baudrate>, 7> kRateMap = {{
    {10, harmonic_Baudrate_10},
    {20, harmonic_Baudrate_20},
    {50, harmonic_Baudrate_50},
    {100, harmonic_Baudrate_100},
    {250, harmonic_Baudrate_250},
    {500, harmonic_Baudrate_500},
    {1000, harmonic_Baudrate_1000}
}};

constexpr harmonic_Baudrate kDefaultBaudrate = harmonic_Baudrate_1000;



harmonic_Baudrate toBaudrate(int baudrate)
{
    // 手动循环（确保在 C++17 中也能用作 constexpr）
    for (const auto& [key, value] : kRateMap) {
        if (key == baudrate) {
            return value;
        }
    }

    // 如果没找到，打印警告并返回默认值
    std::cerr << "[CanBus] unknown baudrate: " << baudrate
              << ", using default 1Mbps" << std::endl;
    return kDefaultBaudrate;
}

// 原写写法
// harmonic_Baudrate toBaudrate(int baudrate)
// {
//     switch (baudrate) {
//         case 10:   return harmonic_Baudrate_10;
//         case 20:   return harmonic_Baudrate_20;
//         case 50:   return harmonic_Baudrate_50;
//         case 100:  return harmonic_Baudrate_100;
//         case 250:  return harmonic_Baudrate_250;
//         case 500:  return harmonic_Baudrate_500;
//         case 1000: return harmonic_Baudrate_1000;
//         default:
//             std::cerr << "[CanBus] unknown baudrate: " << baudrate
//                       << ", using default 1Mbps" << std::endl;
//             return harmonic_Baudrate_1000;
//     }
// }

/**
 * @brief 将厂商返回值转换为可读字符串
 *
 * @param ret 厂商函数返回值
 * @return 对应的错误描述
 *
 * 调试时很有用：
 *   看到 "OPEN_FAILED" 比看到数字 "2" 有意义得多
 */
const char* errStr(int ret)
{
    switch (ret) {
        case HARMONIC_SUCCESS:               return "成功";
        case HARMONIC_FAILED_DEVICEDISABLED: return "设备已禁用";
        case HARMONIC_FAILED_OPENFAILED:     return "打开失败";
        case HARMONIC_FAILED_CANSEND:        return "can_发送";
        case HARMONIC_FAILED_CANRECEIVE:     return "can_接收";
        case HARMONIC_FAILED_NoRespondR:     return "未回应读";
        case HARMONIC_FAILED_NoRespondW:     return "未回应写";
        case HARMONIC_FAILED_UNKNOWN:        return "未知";
        default:                             return "未定义";
    }
}

/**
 * @brief 检查设备索引是否在合法范围内
 *
 * @param idx 设备索引
 * @return true 合法 / false 不合法
 */
bool isValidIndex(int idx)
{
    return (idx >= 0) && (static_cast<unsigned int>(idx) < kMaxDevices);
}

/**
 * @brief 全局接收回调函数
 *
 * 这是唯一注册给厂商库的回调入口
 * 厂商库收到任何 CAN 数据都会调用这个函数
 *
 * @param devIndex 哪个设备收到的数据（0/1/2/...）
 * @param msg      收到的 CAN 帧（厂商格式 harmonic_CanMsg）
 *
 * 注意：这个函数在厂商库的内部线程中被调用，不在主线程
 *
 * 这个函数做3件事：
 *   1. 通过 devIndex 在注册表里找到对应的回调
 *   2. 把厂商格式 harmonic_CanMsg 转成我们的 CanFrame
 *   3. 调用用户注册的回调函数
 * 
 * 主动接受电机发来消息的方法，所有消息都走这里
 *
 * 函数签名必须和厂商定义完全一致：
 *   typedef void (*harmonic_ReceiveDataCallBack)(
 *       huint8 devIndex, const harmonic_CanMsg *msg);
 */
void globalRecvCb(huint8 devIndex, const harmonic_CanMsg* msg)
{
    // 安全检查：设备索引是否越界
    if (devIndex >= kMaxDevices) {
        return;
    }

    // 安全检查：消息指针是否有效
    if (msg == nullptr) {
        return;
    }

    // 从注册表取出对应条目
    BusEntry& entry = g_registry[devIndex];

    // 检查是否有注册回调
    // 如果用户没调用 setRecvCb()，cb 是空的
    if (!entry.cb) {
        return;
    }

    // 厂商格式 → 我们的统一格式
    CanFrame frame;
    frame.id = static_cast<uint32_t>(msg->canId);

    // 安全截断长度（防止厂商返回异常值）
    const uint8_t safe_len = (msg->len <= 8) ? static_cast<uint8_t>(msg->len) : static_cast<uint8_t>(8);
    frame.len = safe_len;

    // 复制数据
    if (safe_len > 0) {
        std::memcpy(frame.data, msg->data, safe_len);
    }

    // 调用用户回调
    entry.cb(frame);
}

} // anonymous namespace

// ==========================================================================
// CanBus 成员函数实现
// ==========================================================================

// --------------------------------------------------------------------------
// 构造函数
// --------------------------------------------------------------------------
CanBus::CanBus(const Config& config)
    : config_(config)    // 保存配置
    , is_open_(false)    // 初始状态：未打开
    , recv_cb_()         // 初始状态：无回调
{
    // 把自己注册到全局表
    // 这样厂商回调来了能通过 devIndex 找到我
    if (isValidIndex(config_.device_index)) {
        g_registry[config_.device_index].bus = this;
    } else {
        std::cerr << "[CanBus:" << config_.name << "] "
                  << "device_index=" << config_.device_index
                  << " out of range [0," << kMaxDevices << ")"
                  << std::endl;
    }
}

// --------------------------------------------------------------------------
// 析构函数
// --------------------------------------------------------------------------
CanBus::~CanBus()
{
    // 确保设备被关闭
    // close() 内部有 is_open_ 检查，多次调用安全
    close();

    // 从全局表注销自己
    // 清空指针和回调，防止悬空访问
    if (isValidIndex(config_.device_index)) {
        g_registry[config_.device_index].bus = nullptr;
        g_registry[config_.device_index].cb  = nullptr;
    }
}

// --------------------------------------------------------------------------
// open()
// --------------------------------------------------------------------------
bool CanBus::open()
{
    // 已经打开了，不重复操作
    if (is_open_.load()) {
        std::cout << "[CanBus:" << config_.name << "] "
                  << "already open" << std::endl;
        return true;
    }

    // 检查 device_index 是否合法
    if (!isValidIndex(config_.device_index)) {
        std::cerr << "[CanBus:" << config_.name << "] "
                  << "invalid device_index=" << config_.device_index
                  << std::endl;
        return false;
    }

    std::cout << "[CanBus:" << config_.name << "] "
              << "opening device_index=" << config_.device_index
              << " baudrate=" << config_.baudrate
              << " ..." << std::endl;

    // 调用厂商库初始化
    // harmonic_initDLL 参数：
    //   第1个：设备类型（你用的是 canable）
    //   第2个：设备索引（第几个插入的USB转CAN）
    //   第3个：波特率枚举
    const int ret = harmonic_initDLL(
        harmonic_DeviceType_Canable,
        static_cast<huint8>(config_.device_index),
        toBaudrate(config_.baudrate)
    );

    if (ret != HARMONIC_SUCCESS) {
        std::cerr << "[CanBus:" << config_.name << "] "
                  << "harmonic_initDLL failed: "
                  << errStr(ret) << " (" << ret << ")"
                  << std::endl;
        return false;
    }

    // 注册全局接收回调
    // 注意：厂商库全局只有一个回调入口
    // 多次调用会覆盖前一次，但因为所有设备共用同一个 globalRecvCb
    // 所以覆盖不影响功能
    harmonic_setReceiveDataCallBack(globalRecvCb);

    // 标记为已打开
    is_open_.store(true);

    std::cout << "[CanBus:" << config_.name << "] "
              << "open success" << std::endl;
    return true;
}

// --------------------------------------------------------------------------
// close()
// --------------------------------------------------------------------------
void CanBus::close()
{
    // 没有打开，不需要关闭
    if (!is_open_.load()) {
        return;
    }

    std::cout << "[CanBus:" << config_.name << "] "
              << "closing ..." << std::endl;

    // 先标记为关闭
    // 这样其他线程调用 send() 会立即返回 false
    // 避免在释放设备的过程中还有数据发送
    is_open_.store(false);

    // 调用厂商库释放设备资源
    const int ret = harmonic_freeDLL(
        static_cast<huint8>(config_.device_index)
    );

    if (ret != HARMONIC_SUCCESS) {
        std::cerr << "[CanBus:" << config_.name << "] "
                  << "harmonic_freeDLL failed: "
                  << errStr(ret) << " (" << ret << ")"
                  << std::endl;
    }

    std::cout << "[CanBus:" << config_.name << "] "
              << "closed" << std::endl;
}

// --------------------------------------------------------------------------
// isOpen()
// --------------------------------------------------------------------------
bool CanBus::isOpen() const
{
    // atomic::load() 是线程安全的读取操作
    return is_open_.load();
}

// --------------------------------------------------------------------------
// send()
// --------------------------------------------------------------------------
bool CanBus::send(const CanFrame& frame)
{
    // 检查设备是否已打开
    if (!is_open_.load()) {
        std::cerr << "[CanBus:" << config_.name << "] "
                  << "send failed: not open" << std::endl;
        return false;
    }

    // 检查数据长度
    if (frame.len > 8) {
        std::cerr << "[CanBus:" << config_.name << "] "
                  << "send failed: len=" << static_cast<int>(frame.len)
                  << " > 8" << std::endl;
        return false;
    }

    // 调用厂商库发送
    // harmonic_writeCanData 参数：
    //   第1个：设备索引
    //   第2个：CAN帧ID
    //   第3个：数据指针
    //   第4个：数据长度
    const int ret = harmonic_writeCanData(
        static_cast<huint8>(config_.device_index),
        static_cast<huint16>(frame.id),
        frame.data,
        static_cast<huint8>(frame.len)
    );

    if (ret != HARMONIC_SUCCESS) {
        std::cerr << "[CanBus:" << config_.name << "] "
                  << "send failed: " << errStr(ret)
                  << " frame=" << frame.toString()
                  << std::endl;
        return false;
    }

    return true;
}

// --------------------------------------------------------------------------
// setRecvCb()
// --------------------------------------------------------------------------
void CanBus::setRecvCb(CanReceiveCb cb)
{
    // 保存到成员变量
    recv_cb_ = cb;

    // 同步到全局注册表
    // 这样 globalRecvCb() 就能直接调用 g_registry[i].cb
    // 不需要访问 CanBus 的 private 成员
    if (isValidIndex(config_.device_index)) {
        g_registry[config_.device_index].cb = cb;
    }
}

// --------------------------------------------------------------------------
// getConfig()
// --------------------------------------------------------------------------
const CanBus::Config& CanBus::getConfig() const
{
    return config_;
}

} // namespace hal
} // namespace humanoid_hardware_interface
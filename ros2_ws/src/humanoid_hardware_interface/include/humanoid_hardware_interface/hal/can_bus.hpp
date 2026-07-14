/**
 * @file    can_bus.hpp
 * @brief   CAN总线管理类（头文件/接口声明）
 * @details 封装厂商CAN库，对外只暴露统一接口
 *
 * 设计要点：
 *   1. 这个头文件里不出现任何厂商类型（huint8, harmonic_CanMsg 等）
 *   2. 厂商头文件只在 can_bus.cpp 里包含
 *   3. 上层代码只需要 include 这个文件就够了
 *   4. 将来换厂商库，只改 can_bus.cpp，上层零修改
 *
 * 使用示例：
 *   CanBus::Config cfg;
 *   cfg.device_index = 0;
 *   cfg.baudrate = 1000;
 *   cfg.name = "left_arm_can";
 *
 *   CanBus bus(cfg);
 *
 *   bus.setRecvCb([](const CanFrame& f) {
 *       std::cout << f.toString() << std::endl;
 *   });
 *
 *   bus.open();
 *   bus.send(some_frame);
 *   bus.close();
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_HAL_CAN_BUS_HPP
#define HUMANOID_HARDWARE_INTERFACE_HAL_CAN_BUS_HPP

// 我们自己定义的 CAN 帧结构
#include "humanoid_hardware_interface/hal/can_frame.hpp"

// std::function：通用可调用对象包装器
// 比 C 函数指针更灵活：可以存 lambda、普通函数、成员函数
#include <functional>

// std::atomic：线程安全的基本类型
// CAN 接收回调在厂商库的内部线程里触发
// is_open_ 可能被主线程和回调线程同时访问
// 所以必须用 atomic 保证读写不会冲突
#include <atomic>

// std::string：Config 里的 name 字段
#include <string>

namespace humanoid_hardware_interface {
namespace hal {

/**
 * @brief 接收回调类型
 *
 * 定义一种函数类型：参数是 const CanFrame&，返回 void
 * 上层代码可以用 lambda / 普通函数 / 成员函数 来实现
 *
 * 为什么用 std::function 而不是 C 函数指针？
 *   C 函数指针不能捕获外部变量（没有闭包能力）
 *   std::function 可以存带捕获的 lambda
 *   上层使用更灵活
 */
using CanReceiveCb = std::function<void(const CanFrame&)>;

/**
 * @brief CAN总线管理类
 *
 * 一个 CanBus 对象 = 一路物理 CAN 接口
 *
 * 用 class 而不是 struct 的原因：
 *   它是"资源管理者"，不是纯数据
 *   它要管理设备的打开/关闭（资源生命周期）
 *   它要保护内部状态（is_open_ 不能被外部随意修改）
 *   它要提供行为接口（open / close / send）
 *
 * 使用示例（3路CAN总线）：
 *   CanBus left_arm_bus(left_arm_config);    // 左臂
 *   CanBus right_arm_bus(right_arm_config);   // 右臂
 *   CanBus body_bus(body_config);             // 身体
 */
class CanBus
{
public:

    /**
     * @brief 配置结构体
     *
     * 嵌套在 CanBus 内部，表示"这个配置专属于 CanBus"
     * 用 struct 是因为它只是一组配置参数的集合，没有行为
     *
     * 使用示例：
     *   CanBus::Config cfg;
     *   cfg.device_index = 0;
     *   cfg.baudrate = 1000;
     *   cfg.name = "left_arm_can";
     */
    struct Config
    {
        /// 厂商库的设备索引
        /// 注意：这不是 Linux 的 can0/can1 名字
        /// 而是 USB 转 CAN 设备的插入顺序：
        ///   第1个插入 = 0
        ///   第2个插入 = 1
        ///   第3个插入 = 2
        int device_index {0};

        /// 波特率
        /// 1000 表示 1Mbps（和电机配置必须一致）
        /// 常用值：250, 500, 1000
        int baudrate {1000};

        /// 调试用名称
        /// 不影响任何功能，只用于日志输出
        /// 例如 "left_arm_can" / "right_arm_can" / "body_can"
        std::string name;
    };

    // ------------------------------------------------------------------
    // 构造 / 析构
    // ------------------------------------------------------------------

    /**
     * @brief 构造函数
     *
     * @param config 配置参数
     *
     * explicit：禁止隐式类型转换
     *   CanBus bus = some_config;  ← 编译报错（防止意外转换）
     *   CanBus bus(some_config);   ← 正确写法
     *
     * 构造函数做的事：
     *   1. 保存配置到成员变量
     *   2. 把自己注册到全局设备表（.cpp 里的实现细节）
     *   注意：构造不会打开设备，open() 才会
     */
    explicit CanBus(const Config& config);

    /**
     * @brief 析构函数
     *
     * 做的事：
     *   1. 如果设备还开着，自动调用 close()
     *   2. 从全局设备表注销自己
     *
     * 这是 RAII 原则（Resource Acquisition Is Initialization）：
     *   资源在构造函数获取（注册）
     *   资源在析构函数释放（注销 + 关闭设备）
     *   即使使用者忘了调 close()，析构时也会自动处理
     */
    ~CanBus();

    // ------------------------------------------------------------------
    // 禁止拷贝
    // ------------------------------------------------------------------

    /**
     * @brief 禁止拷贝构造和拷贝赋值
     *
     * 原因：一个 CanBus 对象对应一个物理设备
     * 如果允许拷贝：
     *   CanBus bus1(cfg);
     *   CanBus bus2 = bus1;   ← 两个对象操作同一个设备
     *   bus1.close();          ← bus2 的设备也被关了
     *
     * = delete 让编译器在拷贝时直接报错
     */
    CanBus(const CanBus&) = delete;
    CanBus& operator=(const CanBus&) = delete;

    // ------------------------------------------------------------------
    // 对外接口
    // ------------------------------------------------------------------

    /**
     * @brief 打开 CAN 设备
     *
     * @return true 打开成功 / false 打开失败
     *
     * 内部做的事：
     *   1. 调用厂商库初始化设备（harmonic_initDLL）
     *   2. 注册全局接收回调
     *   3. 标记 is_open_ = true
     *
     * 注意：
     *   - 重复调用 open() 是安全的（已打开则直接返回 true）
     *   - 建议在 open() 之前先调用 setRecvCb() 注册回调
     *   - 失败原因会打印到 stderr
     */
    bool open();

    /**
     * @brief 关闭 CAN 设备
     *
     * 内部做的事：
     *   1. 标记 is_open_ = false（阻止新的 send 调用）
     *   2. 调用厂商库释放设备资源（harmonic_freeDLL）
     *
     * 注意：
     *   - 重复调用 close() 是安全的（未打开则直接返回）
     *   - 析构函数会自动调用 close()，一般不需要手动调
     */
    void close();

    /**
     * @brief 查询设备是否已打开
     *
     * @return true 已打开 / false 未打开
     *
     * 线程安全：内部用 atomic，多线程调用安全
     */
    bool isOpen() const;

    /**
     * @brief 发送一帧 CAN 数据
     *
     * @param frame 要发送的帧（ID + 数据 + 长度）
     * @return true 发送成功 / false 发送失败
     *
     * 失败原因：
     *   - 设备未打开
     *   - 数据长度 > 8
     *   - 厂商库发送失败（超时、总线错误等）
     *
     * 线程安全：多个线程同时调用 send() 是安全的
     */
    bool send(const CanFrame& frame);

    /**
     * @brief 注册接收回调
     *
     * @param cb 回调函数（收到数据时自动调用）
     *
     * 注意：
     *   - 回调在厂商库的内部线程中执行，不在主线程
     *   - 回调内不要做耗时操作（会阻塞后续数据接收）
     *   - 回调内不要调用 close()（可能死锁）
     *   - 建议在 open() 之前注册，这样打开后立即能收数据
     *
     * 使用示例：
     *   bus.setRecvCb([](const CanFrame& frame) {
     *       std::cout << frame.toString() << std::endl;
     *   });
     */
    void setRecvCb(CanReceiveCb cb);

    /**
     * @brief 获取当前配置（只读）
     *
     * @return 配置的 const 引用
     */
    const Config& getConfig() const;

private:

    /// 配置信息（构造时传入，之后不变）
    Config config_;

    /// 设备是否已打开
    /// 用 atomic 是因为多线程会同时读写：
    ///   主线程调用 open()/close() 写
    ///   回调线程（厂商库内部）可能读
    ///   send() 里也要读
    std::atomic<bool> is_open_ {false};

    /// 用户注册的接收回调函数
    /// 当收到 CAN 数据时，在全局回调里调用它
    /// 通常只在初始化阶段设置一次，运行中不修改
    CanReceiveCb recv_cb_;
};

} // namespace hal
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_HAL_CAN_BUS_HPP
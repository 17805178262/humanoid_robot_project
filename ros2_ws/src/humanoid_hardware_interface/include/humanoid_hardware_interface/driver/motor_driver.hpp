/**
 * @file    motor_driver.hpp
 * @brief   单个电机驱动类（头文件）
 * @details 第二版：
 *            1. 支持主动读取对象字典
 *            2. 支持更严格的 SDO 响应等待
 *            3. 为后续“状态闭环验证”和“安全运动”打基础
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_DRIVER_MOTOR_DRIVER_HPP
#define HUMANOID_HARDWARE_INTERFACE_DRIVER_MOTOR_DRIVER_HPP

#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/hal/can_frame.hpp"
#include "humanoid_hardware_interface/protocol/canopen_protocol.hpp"
#include "humanoid_hardware_interface/protocol/motor_feedback.hpp"
#include "humanoid_hardware_interface/safety/safety_checker.hpp"

#include <string>
#include <mutex>
#include <atomic>
#include <condition_variable>

namespace humanoid_hardware_interface {
namespace driver {

/**
 * @brief 电机驱动状态枚举
 */
enum class MotorStatus
{
    UNINITIALIZED,
    OFFLINE,
    ONLINE,
    FAULT,
    ENABLED,
    RUNNING,
};

/// 状态转字符串
std::string motorStatusToString(MotorStatus status);

/**
 * @brief 单个电机驱动类
 */
class MotorDriver
{
public:
    /**
     * @brief 单电机配置
     */
    struct Config
    {
        uint8_t     node_id {1};             // CANopen 节点ID
        int         reduction_ratio {1};     // 减速比
        double      direction {1.0};         // 方向：1.0 / -1.0
        std::string name;                    // 调试名称

        double pos_limit_max { 3.14};        // 位置软限位（弧度）
        double pos_limit_min {-3.14};

        int sdo_timeout_ms  {500};           // SDO 等待超时（建议第二版默认大一点）
        int sdo_interval_ms {30};            // SDO 帧间隔

        // 这个电机在所属 limb 里是第几个关节（从0开始）
        // 用于 SafetyChecker 的通信时间戳更新
        std::size_t joint_index {0};
    };

    MotorDriver(const Config& config, hal::CanBus& bus);
    ~MotorDriver();

    MotorDriver(const MotorDriver&)            = delete;
    MotorDriver& operator=(const MotorDriver&) = delete;

    // ------------------------------------------------------------------
    // 生命周期接口
    // ------------------------------------------------------------------

    bool ping();
    bool clearFault();
    bool enable();
    bool disable();
    bool configIpMode(int period_ms = 5);

    // ------------------------------------------------------------------
    // 主动读取接口
    // ------------------------------------------------------------------

    /**
     * @brief 读取设备类型（对象字典 0x1000）
     */
    bool readDeviceType(uint32_t& value);

    /**
     * @brief 读取状态字（对象字典 0x6041）
     */
    bool readStatusWord(uint16_t& value);

    /**
     * @brief 读取错误码（对象字典 0x603F）
     */
    bool readErrorCode(uint16_t& value);

    /**
     * @brief 读取当前操作模式显示（对象字典 0x6061）
     */
    bool readOperateMode(int8_t& value);

    /**
     * @brief 读取当前位置（对象字典 0x6064）
     * @param value_rad 输出：弧度值
     */
    bool readActualPosition(double& value_rad);

    /**
     * @brief 读取当前速度（对象字典 0x606C）
     * @param value_rad_s 输出：弧度/秒
     */
    bool readActualVelocity(double& value_rad_s);

    /**
     * @brief 读取当前力矩（对象字典 0x6077）
     */
    bool readActualTorque(int16_t& value);
    

    // ------------------------------------------------------------------
    // 控制接口
    // ------------------------------------------------------------------

    bool sendPosition(double pos_rad);


    // ------------------------------------------------------------------
    // 力矩控制接口
    // ------------------------------------------------------------------

    /**
     * @brief 切换到轮廓力矩模式（ProfileTorque，mode=4）
     *
     * 切换前需要电机处于使能状态。
     * 切换成功后，调用 sendTorque() 发送力矩命令。
     *
     * @return true 成功切换 / false 失败
     */
    bool switchToTorqueMode();

    /**
     * @brief 发送目标力矩命令（SDO 写入对象字典 0x6071）
     *
     * 必须先调用 switchToTorqueMode() 进入力矩模式。
     *
     * @param torque_permille 目标力矩（额定力矩千分之一）
     *                        正值正向，负值反向
     *                        建议从小值开始测试（如 50 = 5% 额定）
     * @return true 成功 / false 失败
     */
    bool sendTorque(int16_t torque_permille);

    /**
     * @brief 切回 IP 插补位置模式（InterpolatedPosition，mode=7）
     *
     * 内部流程：
     *   1. 发送 0 力矩
     *   2. 等待 200ms
     *   3. 调用 configIpMode() 重新配置 TPDO/RPDO 并切回 IP 模式
     *
     * @param period_ms 插补周期（毫秒），默认 5ms
     * @return true 成功 / false 失败
     */
    bool switchToPositionMode(int period_ms = 5);


    // ------------------------------------------------------------------
    // 状态查询接口
    // ------------------------------------------------------------------

    protocol::MotorFeedback getFeedback() const;
    MotorStatus getStatus() const;
    uint8_t getNodeId() const { return config_.node_id; }
    const std::string& getName() const { return config_.name; }
    const Config& getConfig() const { return config_; }
    bool hasError() const;
    bool isEnabled() const;

    // ------------------------------------------------------------------
    // 回调接口（由 CanBus 回调调用）
    // ------------------------------------------------------------------

    void onFrame(const hal::CanFrame& frame);


    // 注入安全检查器
    // 由 LimbController 在创建完 SafetyChecker 后调用
    void setSafetyChecker(safety::SafetyChecker* checker);


    // ------------------------------------------------------------------
    // 发送诊断接口
    // ------------------------------------------------------------------

    /// 位置命令发送成功次数
    uint64_t getSendSuccessCount() const;

    /// 位置命令发送失败次数
    uint64_t getSendFailCount() const;

    /// 最近一次位置命令发送是否成功
    bool getLastSendOk() const;

    /// 最近一次位置命令发送失败原因
    std::string getLastSendErrorMessage() const;

private:

    /**
     * @brief SDO 响应结构体
     *
     * 用于保存一次完整的 SDO 响应结果
     */
    struct SdoReply
    {
        bool     valid {false};         // 是否收到有效响应
        bool     abort {false};         // 是否是 abort 响应（0x80）
        uint8_t  cmd {0};               // SDO 命令字（如 0x43 / 0x4B / 0x60）
        uint16_t index {0};             // 对象字典索引
        uint8_t  sub {0};               // 子索引
        uint8_t  data[4] {};            // 响应数据（最多 4 字节）
        uint8_t  size {0};              // 有效数据字节数
        uint32_t abort_code {0};        // abort 码（如果 abort=true）
    };

    // ------------------------------------------------------------------
    // 内部 SDO 工具
    // ------------------------------------------------------------------

    /**
     * @brief 发送一帧 SDO，并等待匹配的响应
     *
     * @param frame          要发送的 SDO 帧
     * @param expected_index 期待响应的对象字典索引
     * @param expected_sub   期待响应的子索引
     * @param out_reply      输出：收到的 SDO 响应
     * @param timeout_ms     超时时间
     * @return true 成功收到匹配响应
     * @return false 超时、发送失败或收到 abort
     */
    bool sendSdoAndWait(const hal::CanFrame& frame, uint16_t expected_index, uint8_t expected_sub, SdoReply& out_reply,int timeout_ms);

    /**
     * @brief 发送 SDO 写命令并等待确认（0x60）
     */
    bool sendSdoWriteAndWaitAck(const hal::CanFrame& frame, uint16_t expected_index, uint8_t expected_sub, int timeout_ms);

    /**
     * @brief 读取 1 字节无符号对象
     */
    bool readObjectU8(uint16_t index, uint8_t sub, uint8_t& value);

    /**
     * @brief 读取 2 字节无符号对象
     */
    bool readObjectU16(uint16_t index, uint8_t sub, uint16_t& value);

    /**
     * @brief 读取 4 字节无符号对象
     */
    bool readObjectU32(uint16_t index, uint8_t sub, uint32_t& value);

    /**
     * @brief 读取 1 字节有符号对象
     */
    bool readObjectI8(uint16_t index, uint8_t sub, int8_t& value);

    /**
     * @brief 读取 2 字节有符号对象
     */
    bool readObjectI16(uint16_t index, uint8_t sub, int16_t& value);

    /**
     * @brief 读取 4 字节有符号对象
     */
    bool readObjectI32(uint16_t index, uint8_t sub, int32_t& value);

    // ------------------------------------------------------------------
    // 内部辅助函数
    // ------------------------------------------------------------------

    bool checkPositionLimit(double pos_rad) const;
    void sdoDelay() const;

    // 配置
    Config config_;

    // 引用外部总线（不拥有）
    hal::CanBus& bus_;

    // 协议对象
    protocol::CanopenProtocol protocol_;

    // 实时反馈（TPDO/Heartbeat 更新）
    mutable std::mutex feedback_mtx_;
    protocol::MotorFeedback feedback_;

    // 驱动状态
    std::atomic<MotorStatus> status_;

    // SDO 等待机制（第二版新增）
    mutable std::mutex sdo_mtx_;
    std::condition_variable sdo_cv_;
    SdoReply last_sdo_reply_;

    // 调试用
    double last_cmd_pos_rad_ {0.0};


    //新增：安全检查器指针（不拥有，只借用）
    safety::SafetyChecker* safety_checker_ {nullptr};


    // ------------------------------------------------------------------
    // 发送诊断信息（P1-1 Step 3）
    // ------------------------------------------------------------------

    /// 位置命令发送成功次数
    std::atomic<uint64_t> send_success_count_ {0};

    /// 位置命令发送失败次数
    std::atomic<uint64_t> send_fail_count_ {0};

    /// 最近一次位置命令发送是否成功
    std::atomic<bool> last_send_ok_ {true};

    /// 最近一次发送失败原因（字符串需要互斥保护）
    mutable std::mutex send_diag_mtx_;
    std::string last_send_error_message_;


    /// CanBus 的设备索引（用于调用厂商高级 API）
    int bus_device_index_ {0};
};

} // namespace driver
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_DRIVER_MOTOR_DRIVER_HPP
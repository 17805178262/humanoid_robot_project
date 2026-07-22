/**
 * @file    canopen_protocol.hpp
 * @brief   CANopen 协议解析与构造类（头文件）
 * @details 负责：
 *            1. 解析收到的 CAN 帧 → 有意义的电机数据
 *            2. 构造要发送的 CAN 帧 → 原始字节
 *
 *          上层（驱动层）只需要调用这个类的方法
 *          不需要知道任何字节级别的细节
 *
 * 使用示例（解析）：
 *   CanopenProtocol proto(node_id=1, rdc=101, direction=1.0);
 *   MotorFeedback fb;
 *   bool updated = proto.parseFrame(can_frame, fb);
 *
 * 使用示例（构造）：
 *   CanFrame cmd = proto.buildPositionCmd(1.57);  // 目标90度
 *   bus.send(cmd);
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_PROTOCOL_CANOPEN_PROTOCOL_HPP
#define HUMANOID_HARDWARE_INTERFACE_PROTOCOL_CANOPEN_PROTOCOL_HPP

#include "humanoid_hardware_interface/hal/can_frame.hpp"
#include "humanoid_hardware_interface/protocol/motor_feedback.hpp"
#include "humanoid_hardware_interface/protocol/canopen_types.hpp"

#include <cstdint>
#include <vector>
#include <string>

namespace humanoid_hardware_interface {
namespace protocol {

/**
 * @brief CANopen 协议处理类
 *
 * 一个实例对应一个电机节点
 * 构造时传入：节点ID、减速比、方向
 * 这三个参数决定了帧解析和命令构造的换算方式
 */
class CanopenProtocol
{
public:

    /**
     * @brief 电机协议配置
     */
    struct Config
    {
        uint8_t node_id          {1};     // CANopen 节点ID（1~127）
        int     reduction_ratio  {1};     // 减速比（电机输出轴转数/编码器转数）
        double  direction        {1.0};   // 方向：1.0 正向，-1.0 反向
    };

    /**
     * @brief 构造函数
     * @param config 电机协议配置
     */
    explicit CanopenProtocol(const Config& config);

    ~CanopenProtocol() = default;

    // ------------------------------------------------------------------
    // 解析方向：电机发来的CAN帧 → 电机信息
    // ------------------------------------------------------------------

    /**
     * @brief 解析一帧 CAN 数据，更新电机反馈
     *
     * @param frame    收到的 CAN 帧
     * @param feedback 输出：更新后的电机反馈数据
     * @return true  帧属于本节点且解析成功
     * @return false 帧不属于本节点，或无法识别
     *
     * 内部判断帧类型：
     *   0x180+node_id → TPDO1 → 解析位置+速度
     *   0x280+node_id → TPDO2 → 解析力矩+状态+错误
     *   0x700+node_id → 心跳  → 解析节点状态
     *   其他          → 返回 false
     */
    bool parseFrame(const hal::CanFrame& frame, MotorFeedback& feedback) const;

    // ------------------------------------------------------------------
    // 构造方向：给电机的控制信息 → CAN帧发送给电机
    // ------------------------------------------------------------------

    /**
     * @brief 构造 IP 插补位置命令帧
     *
     * @param position_rad 目标位置（弧度）
     * @return 构造好的 CAN 帧，发送到总线即可
     *
     * IP 模式下命令帧格式：
     *   COB-ID = 0x200 + node_id
     *   data[0~3] = 目标位置脉冲数（小端 int32）
     */
    hal::CanFrame buildPositionCmd(double position_rad) const;


    /**
     * @brief 构造 SDO 读请求帧
     *
     * @param index 对象字典索引（如 0x6041）
     * @param sub   子索引（通常 0x00）
     * @return 构造好的 SDO 读请求帧
     *
     * 帧格式：
     *   COB-ID = 0x600 + node_id
     *   data[0] = 0x40   (SDO read command)
     *   data[1] = index low
     *   data[2] = index high
     *   data[3] = sub
     *   data[4..7] = 0
     */
    hal::CanFrame buildSdoReadCmd(uint16_t index, uint8_t sub) const;
    

    /**
     * @brief 构造控制字帧（SDO 写入 0x6040）
     *
     * @param control_word 控制字（见 ControlWord 命名空间）
     * @return 构造好的 SDO 写入帧
     *
     * 使用示例：
     *   auto frame = proto.buildControlWordCmd(ControlWord::ENABLE_OPERATION);
     *   bus.send(frame);
     */
    hal::CanFrame buildControlWordCmd(uint16_t control_word) const;


    /**
     * @brief 构造设置操作模式的 SDO 写入帧（对象字典 0x6060）
     *
     * @param mode 操作模式值（见 OperateMode 命名空间）
     *             常用值：
     *               OperateMode::PROFILE_TORQUE      = 4
     *               OperateMode::INTERPOLATED_POS    = 7
     * @return 构造好的 SDO 写入帧
     */
    hal::CanFrame buildSetOperateModeCmd(int8_t mode) const;

    /**
     * @brief 构造设置目标力矩的 SDO 写入帧（对象字典 0x6071）
     *
     * @param torque 目标力矩（额定力矩千分之一，有符号）
     *               正值正向，负值反向
     *               例如：100 = 额定 10%，-200 = 额定 -20%
     * @return 构造好的 SDO 写入帧
     */
    hal::CanFrame buildSetTargetTorqueCmd(int16_t torque) const;

    /**
     * @brief 构造使能电机的帧序列
     *
     * @return 需要按顺序发送的帧列表
     *
     * 序列：
     *   SHUTDOWN(0x06) → SWITCH_ON(0x07) →
     *   ENABLE_OPERATION(0x0F) → ENABLE_IP_MODE(0x1F)
     */
    std::vector<hal::CanFrame> buildEnableSeq() const;

    /**
     * @brief 构造清除错误的帧
     *
     * @return 清除错误帧
     */
    hal::CanFrame buildClearErrorCmd() const;

    /**
     * @brief 构造 NMT 命令帧
     *
     * @param command NMT命令字（见 NmtCommand 命名空间）
     * @return 构造好的 NMT 帧
     */
    hal::CanFrame buildNmtCmd(uint8_t command) const;

    /**
     * @brief 构造 TPDO 配置帧序列
     *
     * @param interval_ms TPDO 上报间隔（毫秒）
     * @return 需要按顺序发送的 SDO 写入帧列表
     *
     * 配置内容：
     *   TPDO1: 映射位置(0x6064) + 速度(0x606C)，定时上报
     *   TPDO2: 映射力矩(0x6077) + 状态字(0x6041) + 错误(0x603F)，定时上报
     */
    std::vector<hal::CanFrame> buildTpdoConfigSeq(int interval_ms) const;

    /**
     * @brief 构造 IP 模式配置帧序列
     *
     * @param period_ms 插补周期（毫秒），常用值：5
     * @return 需要按顺序发送的帧列表
     */
    std::vector<hal::CanFrame> buildIpModeConfigSeq(int period_ms) const;

    // ------------------------------------------------------------------
    // 工具方法
    // ------------------------------------------------------------------

    /// 获取节点ID
    uint8_t getNodeId() const { return config_.node_id; }

    /// 获取配置
    const Config& getConfig() const { return config_; }

    /**
     * @brief 弧度 → 编码器脉冲数
     * @param rad 弧度值
     * @return 脉冲数（int32，有符号）
     */
    int32_t radToPulse(double rad) const;

    /**
     * @brief 编码器脉冲数 → 弧度
     * @param pulse 脉冲数
     * @return 弧度值
     */
    double pulseToRad(int32_t pulse) const;

private:

    // ------------------------------------------------------------------
    // 内部辅助函数
    // ------------------------------------------------------------------

    /**
     * @brief 构造 SDO 写入帧（写2字节）
     *
     * @param index   对象字典索引（16位）
     * @param sub     子索引（8位）
     * @param value   要写入的值（16位）
     * @return 构造好的 SDO 帧
     */
    hal::CanFrame buildSdoWrite2(uint16_t index, uint8_t sub, uint16_t value) const;

    /**
     * @brief 构造 SDO 写入帧（写4字节）
     *
     * @param index   对象字典索引（16位）
     * @param sub     子索引（8位）
     * @param value   要写入的值（32位）
     * @return 构造好的 SDO 帧
     */
    hal::CanFrame buildSdoWrite4(uint16_t index, uint8_t sub, uint32_t value) const;

    /**
     * @brief 构造 SDO 写入帧（写1字节）
     *
     * @param index   对象字典索引（16位）
     * @param sub     子索引（8位）
     * @param value   要写入的值（8位）
     * @return 构造好的 SDO 帧
     */
    hal::CanFrame buildSdoWrite1(uint16_t index,uint8_t sub, uint8_t value) const;

    /**
     * @brief 从字节数组中解包 int32（小端序）
     * @param data 数据指针
     * @param offset 起始偏移
     * @return 解包出的 int32 值
     */
    static int32_t unpackInt32Le(const uint8_t* data, int offset);

    /**
     * @brief 将 int32 打包到字节数组（小端序）
     * @param data   目标数组
     * @param offset 起始偏移
     * @param value  要打包的值
     */
    static void packInt32Le(uint8_t* data, int offset, int32_t value);

    /**
     * @brief 将 uint16 打包到字节数组（小端序）
     */
    static void packUint16Le(uint8_t* data, int offset, uint16_t value);

    // 配置
    Config config_;

    // 预计算的 COB-ID（避免每次计算）
    uint32_t cob_tpdo1_;    // 0x180 + node_id
    uint32_t cob_tpdo2_;    // 0x280 + node_id
    uint32_t cob_heartbeat_; // 0x700 + node_id
    uint32_t cob_rpdo1_;    // 0x200 + node_id（位置命令）
    uint32_t cob_sdo_req_;  // 0x600 + node_id（SDO请求）
};

} // namespace protocol
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_PROTOCOL_CANOPEN_PROTOCOL_HPP
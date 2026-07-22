/**
 * @file    canopen_protocol.cpp
 * @brief   CANopen 协议解析与构造类（实现）
 */

#include "humanoid_hardware_interface/protocol/canopen_protocol.hpp"

#include <cmath>    // std::round
#include <cstring>  // std::memcpy

namespace humanoid_hardware_interface {
namespace protocol {

// ==========================================================================
// 构造函数
// ==========================================================================
CanopenProtocol::CanopenProtocol(const Config& config)
    : config_(config)
{
    // 预计算各类帧的 COB-ID，避免每次运行时重复计算
    cob_tpdo1_    = CobId::TPDO1    + config_.node_id;
    cob_tpdo2_    = CobId::TPDO2    + config_.node_id;
    cob_heartbeat_= CobId::HEARTBEAT+ config_.node_id;
    cob_rpdo1_    = CobId::RPDO1    + config_.node_id;
    cob_sdo_req_  = CobId::SDO_REQ  + config_.node_id;
}

// ==========================================================================
// parseFrame - 解析收到的 CAN 帧
// ==========================================================================
bool CanopenProtocol::parseFrame(const hal::CanFrame& frame, MotorFeedback& feedback) const
{
    // ------------------------------------------------------------------
    // TPDO1：位置 + 速度
    // 帧格式（8字节）：
    //   data[0..3] = 实际位置（int32，小端序，单位：脉冲）
    //   data[4..7] = 实际速度（int32，小端序，单位：脉冲/s）
    // ------------------------------------------------------------------
    if (frame.id == cob_tpdo1_) {
        const int32_t pos_pulse = unpackInt32Le(frame.data, 0);
        const int32_t vel_pulse = unpackInt32Le(frame.data, 4);

        feedback.position = pulseToRad(pos_pulse);
        feedback.velocity = pulseToRad(vel_pulse);
        feedback.tpdo1_received = true;
        return true;
    }

    // ------------------------------------------------------------------
    // TPDO2：力矩 + 状态字 + 错误码
    // 帧格式（6字节）：
    //   data[0..1] = 实际力矩（int16，小端序，单位：额定力矩千分之一）
    //   data[2..3] = 状态字（uint16，小端序）
    //   data[4..5] = 错误码（uint16，小端序）
    // ------------------------------------------------------------------
    if (frame.id == cob_tpdo2_) {
        // 力矩：int16 小端序
        feedback.torque = static_cast<int16_t>(
            (static_cast<uint16_t>(frame.data[1]) << 8) |
             static_cast<uint16_t>(frame.data[0])
        );

        // 状态字：uint16 小端序
        feedback.status_word =
            (static_cast<uint16_t>(frame.data[3]) << 8) |
             static_cast<uint16_t>(frame.data[2]);

        // 错误码：uint16 小端序
        feedback.error_code =
            (static_cast<uint16_t>(frame.data[5]) << 8) |
             static_cast<uint16_t>(frame.data[4]);

        feedback.tpdo2_received = true;
        return true;
    }

    // ------------------------------------------------------------------
    // 心跳帧：节点状态
    // 帧格式（1字节）：
    //   data[0] = 节点状态
    //     0x00 boot-up
    //     0x05 Operational
    //     0x7F Pre-Operational
    //     0x04 Stopped
    // ------------------------------------------------------------------
    if (frame.id == cob_heartbeat_) {
        feedback.heartbeat_state = frame.data[0];
        return true;
    }

    // 不是本节点的帧，或者无法识别
    return false;
}

// ==========================================================================
// buildPositionCmd - 构造 IP 模式位置命令帧
// ==========================================================================
hal::CanFrame CanopenProtocol::buildPositionCmd(double position_rad) const
{
    hal::CanFrame frame;
    frame.id  = cob_rpdo1_;    // 0x200 + node_id
    frame.len = 4;             // IP模式位置命令只需要4字节

    // 弧度 → 脉冲
    const int32_t pulse = radToPulse(position_rad);

    // 打包为小端序
    packInt32Le(frame.data, 0, pulse);

    return frame;
}

// ==========================================================================
// buildSdoReadCmd - 构造 SDO 读请求帧
// ==========================================================================
hal::CanFrame CanopenProtocol::buildSdoReadCmd(uint16_t index, uint8_t sub) const
{
    hal::CanFrame frame;
    frame.id      = cob_sdo_req_;         // 0x600 + node_id
    frame.len     = 8;
    frame.data[0] = SdoCommand::READ;     // 0x40
    frame.data[1] = index & 0xFF;         // 索引低字节
    frame.data[2] = (index >> 8) & 0xFF;  // 索引高字节
    frame.data[3] = sub;                  // 子索引
    frame.data[4] = 0x00;
    frame.data[5] = 0x00;
    frame.data[6] = 0x00;
    frame.data[7] = 0x00;
    return frame;
}

// ==========================================================================
// buildControlWordCmd - 构造控制字 SDO 写入帧
// ==========================================================================
hal::CanFrame CanopenProtocol::buildControlWordCmd(uint16_t control_word) const
{
    // 控制字在对象字典中是 0x6040，子索引 0x00，2字节
    return buildSdoWrite2(ObjDict::CONTROL_WORD, 0x00, control_word);
}

// ==========================================================================
// buildEnableSeq - 构造使能帧序列
// ==========================================================================
std::vector<hal::CanFrame> CanopenProtocol::buildEnableSeq() const
{
    std::vector<hal::CanFrame> seq;

    // CANopen 驱动状态机使能序列：
    // Not Ready → Switch On Disabled → Ready To Switch On
    // → Switched On → Operation Enabled

    // 第1步：Shutdown（进入 Ready To Switch On）
    seq.push_back(buildControlWordCmd(ControlWord::SHUTDOWN));

    // 第2步：Switch On（进入 Switched On）
    seq.push_back(buildControlWordCmd(ControlWord::SWITCH_ON));

    // 第3步：Enable Operation（进入 Operation Enabled）
    seq.push_back(buildControlWordCmd(ControlWord::ENABLE_OPERATION));

    // 第4步：激活 IP 插补模式（控制字第4位置1）
    seq.push_back(buildControlWordCmd(ControlWord::ENABLE_IP_MODE));

    return seq;
}


// ==========================================================================
// buildSetOperateModeCmd - 设置操作模式
// ==========================================================================
hal::CanFrame CanopenProtocol::buildSetOperateModeCmd(int8_t mode) const
{
    // 操作模式写入对象字典 0x6060，子索引 0x00，1 字节
    return buildSdoWrite1(
        ObjDict::OPERATE_MODE,
        0x00,
        static_cast<uint8_t>(mode));
}

// ==========================================================================
// buildSetTargetTorqueCmd - 设置目标力矩
// ==========================================================================
hal::CanFrame CanopenProtocol::buildSetTargetTorqueCmd(int16_t torque) const
{
    // 目标力矩写入对象字典 0x6071，子索引 0x00，2 字节
    // uint16_t 重新解释 int16_t 的位模式，用于 SDO 传输
    return buildSdoWrite2(
        ObjDict::TARGET_TORQUE,
        0x00,
        static_cast<uint16_t>(torque));
}

// ==========================================================================
// buildClearErrorCmd - 构造清除错误帧
// ==========================================================================
hal::CanFrame CanopenProtocol::buildClearErrorCmd() const
{
    return buildControlWordCmd(ControlWord::FAULT_RESET);
}

// ==========================================================================
// buildNmtCmd - 构造 NMT 命令帧
// ==========================================================================
hal::CanFrame CanopenProtocol::buildNmtCmd(uint8_t command) const
{
    hal::CanFrame frame;
    frame.id      = CobId::NMT;        // NMT 固定是 0x000
    frame.len     = 2;
    frame.data[0] = command;            // NMT 命令字
    frame.data[1] = config_.node_id;   // 目标节点（0=广播所有节点）
    return frame;
}

// ==========================================================================
// buildTpdoConfigSeq - 构造 TPDO 配置帧序列
// ==========================================================================
std::vector<hal::CanFrame> CanopenProtocol::buildTpdoConfigSeq(int interval_ms) const
{
    std::vector<hal::CanFrame> seq;

    // 把间隔毫秒转换成 uint16（TPDO 事件定时器单位就是 ms）
    const uint16_t timer = static_cast<uint16_t>(interval_ms);

    // ------------------------------------------------------------------
    // 配置 TPDO1（位置 + 速度）
    // 对象字典：0x1800（参数），0x1A00（映射）
    // ------------------------------------------------------------------

    // 1. 禁用 TPDO1（COB-ID 最高位置1表示禁用）
    seq.push_back(buildSdoWrite4(ObjDict::TPDO1_PARAM, 0x01,
        0x80000000 | (CobId::TPDO1 + config_.node_id)));

    // 2. 设置传输类型为 0xFF（事件驱动，有变化就发）
    seq.push_back(buildSdoWrite1(ObjDict::TPDO1_PARAM, 0x02, 0xFF));

    // 3. 设置事件定时器（定时发送间隔）
    seq.push_back(buildSdoWrite2(ObjDict::TPDO1_PARAM, 0x05, timer));

    // 4. 清空映射（先写0，再写具体映射，是 CANopen 规范要求的步骤）
    seq.push_back(buildSdoWrite1(ObjDict::TPDO1_MAP, 0x00, 0x00));

    // 5. 映射第1个对象：实际位置 0x6064，子索引0x00，32位
    //    映射值格式：高16位=索引，中8位=子索引，低8位=位数
    //    0x60640020 = 索引0x6064，子索引0x00，32位
    seq.push_back(buildSdoWrite4(ObjDict::TPDO1_MAP, 0x01, 0x60640020));

    // 6. 映射第2个对象：实际速度 0x606C，子索引0x00，32位
    seq.push_back(buildSdoWrite4(ObjDict::TPDO1_MAP, 0x02, 0x606C0020));

    // 7. 设置映射数量为2
    seq.push_back(buildSdoWrite1(ObjDict::TPDO1_MAP, 0x00, 0x02));

    // 8. 启用 TPDO1（COB-ID 最高位清0）
    seq.push_back(buildSdoWrite4(ObjDict::TPDO1_PARAM, 0x01,
        CobId::TPDO1 + config_.node_id));

    // ------------------------------------------------------------------
    // 配置 TPDO2（力矩 + 状态字 + 错误码）
    // 对象字典：0x1801（参数），0x1A01（映射）
    // ------------------------------------------------------------------

    // 1. 禁用 TPDO2
    seq.push_back(buildSdoWrite4(ObjDict::TPDO2_PARAM, 0x01,
        0x80000000 | (CobId::TPDO2 + config_.node_id)));

    // 2. 设置传输类型
    seq.push_back(buildSdoWrite1(ObjDict::TPDO2_PARAM, 0x02, 0xFF));

    // 3. 设置事件定时器
    seq.push_back(buildSdoWrite2(ObjDict::TPDO2_PARAM, 0x05, timer));

    // 4. 清空映射
    seq.push_back(buildSdoWrite1(ObjDict::TPDO2_MAP, 0x00, 0x00));

    // 5. 映射第1个：实际力矩 0x6077，子索引0x00，16位
    seq.push_back(buildSdoWrite4(ObjDict::TPDO2_MAP, 0x01, 0x60770010));

    // 6. 映射第2个：状态字 0x6041，子索引0x00，16位
    seq.push_back(buildSdoWrite4(ObjDict::TPDO2_MAP, 0x02, 0x60410010));

    // 7. 映射第3个：错误码 0x603F，子索引0x00，16位
    seq.push_back(buildSdoWrite4(ObjDict::TPDO2_MAP, 0x03, 0x603F0010));

    // 8. 设置映射数量为3
    seq.push_back(buildSdoWrite1(ObjDict::TPDO2_MAP, 0x00, 0x03));

    // 9. 启用 TPDO2
    seq.push_back(buildSdoWrite4(ObjDict::TPDO2_PARAM, 0x01,
        CobId::TPDO2 + config_.node_id));

    return seq;
}

// ==========================================================================
// buildIpModeConfigSeq - 构造完整 IP 插补模式配置帧序列
// ==========================================================================
std::vector<hal::CanFrame> CanopenProtocol::buildIpModeConfigSeq(int period_ms) const
{
    std::vector<hal::CanFrame> seq;

    // 1. 设置操作模式为 IP 插补位置模式（7）
    seq.push_back(buildSdoWrite1(
        ObjDict::OPERATE_MODE,
        0x00,
        static_cast<uint8_t>(OperateMode::INTERPOLATED_POS)));

    // 2. 设置插补周期（0x60C2:01）
    seq.push_back(buildSdoWrite1(
        ObjDict::IP_TIME_PERIOD,
        0x01,
        static_cast<uint8_t>(period_ms)));

    // 3. 设置 Sync Counter = 0（不使用同步帧）
    seq.push_back(buildSdoWrite1(
        ObjDict::SYNC_COUNTER,
        0x00,
        0x00));

    // ------------------------------------------------------------------
    // 配置 RPDO1，让主机发送到 0x200+node_id 的4字节数据
    // 映射到电机的 0x60C1:01（插补位置数据）
    // ------------------------------------------------------------------

    // 4. 禁用 RPDO1（设置 COB-ID 最高位为1）
    seq.push_back(buildSdoWrite4(
        ObjDict::RPDO1_PARAM,
        0x01,
        0x80000000 | cob_rpdo1_));

    // 5. 清空 RPDO1 映射数量
    seq.push_back(buildSdoWrite1(
        ObjDict::RPDO1_MAP,
        0x00,
        0x00));

    // 6. 设置 RPDO1 传输类型 = 0xFF（异步事件方式）
    seq.push_back(buildSdoWrite1(
        ObjDict::RPDO1_PARAM,
        0x02,
        0xFF));

    // 7. 映射 0x60C1:01，长度32位
    // 映射值格式：index(16) | subindex(8) | bitlen(8)
    // 0x60C10120 = 0x60C1:01, 32bit
    seq.push_back(buildSdoWrite4(
        ObjDict::RPDO1_MAP,
        0x01,
        0x60C10120));

    // 8. 设置映射数量 = 1
    seq.push_back(buildSdoWrite1(
        ObjDict::RPDO1_MAP,
        0x00,
        0x01));

    // 9. 启用 RPDO1（清掉 COB-ID 最高位）
    seq.push_back(buildSdoWrite4(
        ObjDict::RPDO1_PARAM,
        0x01,
        cob_rpdo1_));

    return seq;
}

// ==========================================================================
// 换算工具函数
// ==========================================================================

int32_t CanopenProtocol::radToPulse(double rad) const
{
    // 公式：脉冲 = 弧度 / (2π) × 编码器分辨率 × 减速比 × 方向
    return static_cast<int32_t>(std::round(
        config_.direction * rad
        * Encoder::RESOLUTION
        * config_.reduction_ratio
        / Encoder::TWO_PI
    ));
}

double CanopenProtocol::pulseToRad(int32_t pulse) const
{
    // 公式：弧度 = 脉冲 × 2π / (编码器分辨率 × 减速比) × 方向
    return config_.direction
           * static_cast<double>(pulse)
           * Encoder::TWO_PI
           / (Encoder::RESOLUTION * config_.reduction_ratio);
}

// ==========================================================================
// SDO 帧构造内部函数
// ==========================================================================

hal::CanFrame CanopenProtocol::buildSdoWrite1(uint16_t index, uint8_t  sub, uint8_t  value) const
{
    hal::CanFrame frame;
    frame.id      = cob_sdo_req_;          // 0x600 + node_id
    frame.len     = 8;
    frame.data[0] = SdoCommand::WRITE_1BYTE; // 0x2F
    frame.data[1] = index & 0xFF;           // 索引低字节
    frame.data[2] = (index >> 8) & 0xFF;   // 索引高字节
    frame.data[3] = sub;                   // 子索引
    frame.data[4] = value;                 // 数据
    frame.data[5] = 0x00;
    frame.data[6] = 0x00;
    frame.data[7] = 0x00;
    return frame;
}

hal::CanFrame CanopenProtocol::buildSdoWrite2(uint16_t index, uint8_t  sub, uint16_t value) const
{
    hal::CanFrame frame;
    frame.id      = cob_sdo_req_;
    frame.len     = 8;
    frame.data[0] = SdoCommand::WRITE_2BYTE; // 0x2B
    frame.data[1] = index & 0xFF;
    frame.data[2] = (index >> 8) & 0xFF;
    frame.data[3] = sub;
    frame.data[4] = value & 0xFF;           // 数据低字节
    frame.data[5] = (value >> 8) & 0xFF;   // 数据高字节
    frame.data[6] = 0x00;
    frame.data[7] = 0x00;
    return frame;
}

hal::CanFrame CanopenProtocol::buildSdoWrite4(uint16_t index, uint8_t  sub, uint32_t value) const
{
    hal::CanFrame frame;
    frame.id      = cob_sdo_req_;
    frame.len     = 8;
    frame.data[0] = SdoCommand::WRITE_4BYTE; // 0x23
    frame.data[1] = index & 0xFF;
    frame.data[2] = (index >> 8) & 0xFF;
    frame.data[3] = sub;
    // 数据4字节小端序
    frame.data[4] = (value)       & 0xFF;
    frame.data[5] = (value >> 8)  & 0xFF;
    frame.data[6] = (value >> 16) & 0xFF;
    frame.data[7] = (value >> 24) & 0xFF;
    return frame;
}

// ==========================================================================
// 字节序工具函数
// ==========================================================================

int32_t CanopenProtocol::unpackInt32Le(const uint8_t* data, int offset)
{
    // 小端序：低字节在低地址
    return static_cast<int32_t>(
        (static_cast<uint32_t>(data[offset + 3]) << 24) |
        (static_cast<uint32_t>(data[offset + 2]) << 16) |
        (static_cast<uint32_t>(data[offset + 1]) << 8)  |
        (static_cast<uint32_t>(data[offset + 0]))
    );
}

void CanopenProtocol::packInt32Le(uint8_t* data, int offset, int32_t value)
{
    data[offset + 0] = static_cast<uint8_t>((value)       & 0xFF);
    data[offset + 1] = static_cast<uint8_t>((value >> 8)  & 0xFF);
    data[offset + 2] = static_cast<uint8_t>((value >> 16) & 0xFF);
    data[offset + 3] = static_cast<uint8_t>((value >> 24) & 0xFF);
}

void CanopenProtocol::packUint16Le(uint8_t* data, int offset, uint16_t value)
{
    data[offset + 0] = static_cast<uint8_t>((value)      & 0xFF);
    data[offset + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
}

} // namespace protocol
} // namespace humanoid_hardware_interface
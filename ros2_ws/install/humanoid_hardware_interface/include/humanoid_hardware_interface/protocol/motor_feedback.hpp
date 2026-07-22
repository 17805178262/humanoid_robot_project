/**
 * @file    motor_feedback.hpp
 * @brief   电机反馈数据结构
 * @details 协议层解析 CAN 帧后输出的统一格式
 *          驱动层和上层通过这个结构体获取电机状态
 *          不依赖任何厂商库，是纯粹的数据载体
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_PROTOCOL_MOTOR_FEEDBACK_HPP
#define HUMANOID_HARDWARE_INTERFACE_PROTOCOL_MOTOR_FEEDBACK_HPP

#include <cstdint>
#include <string>
#include <sstream>
#include <iomanip>

namespace humanoid_hardware_interface {
namespace protocol {

/**
 * @brief 电机实时反馈数据
 *
 * 用 struct 是因为它只是数据载体
 * 所有字段都可以被外部直接读取
 *
 * 数据来源：
 *   position, velocity  ← 来自 TPDO1 (0x180 + node_id)
 *   torque, status_word,
 *   error_code          ← 来自 TPDO2 (0x280 + node_id)
 *   heartbeat_state     ← 来自 心跳帧 (0x700 + node_id)
 */
struct MotorFeedback
{
    /// 关节位置，单位：弧度（rad）
    /// 由编码器脉冲数换算而来
    double position {0.0};

    /// 关节速度，单位：弧度/秒（rad/s）
    double velocity {0.0};

    /// 实际力矩，单位：额定力矩的千分之一
    /// 正值表示正向，负值表示反向
    int16_t torque {0};

    /// CANopen 状态字（来自对象字典 0x6041）
    /// 用于判断电机当前处于哪个状态机状态
    uint16_t status_word {0};

    /// 错误码（来自对象字典 0x603F）
    /// 0 表示无错误
    /// 常见错误码：
    ///   0x8611 位置误差过大
    ///   0x3210 过压
    ///   0x3220 欠压
    ///   0x7121 堵转
    uint16_t error_code {0};

    /// 心跳帧状态字节
    /// 0x00 boot-up（刚上电）
    /// 0x05 Operational
    /// 0x7F Pre-Operational
    /// 0x04 Stopped
    uint8_t heartbeat_state {0};

    /// TPDO1 是否已收到过至少一帧
    bool tpdo1_received {false};

    /// TPDO2 是否已收到过至少一帧
    bool tpdo2_received {false};

    // ------------------------------------------------------------------
    // 工具函数
    // ------------------------------------------------------------------

    /// 是否有错误
    bool hasError() const
    {
        return error_code != 0;
    }

    /// 错误码转可读字符串
    std::string errorString() const
    {
        switch (error_code) {
            case 0x0000: return "无错误";
            case 0x8611: return "位置误差过大";
            case 0x3210: return "过压保护";
            case 0x3220: return "欠压保护";
            case 0x3230: return "过载保护";
            case 0x4210: return "温度过高";
            case 0x7121: return "电机堵转";
            case 0x7310: return "电机超速";
            case 0x8130: return "心跳掉线";
            case 0x8500: return "速度误差过大";
            default: {
                std::ostringstream oss;
                oss << "未知错误(0x"
                    << std::hex << std::uppercase
                    << error_code << ")";
                return oss.str();
            }
        }
    }

    /// 调试打印
    std::string toString() const
    {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(4);
        oss << "pos=" << position << "rad"
            << " vel=" << velocity << "rad/s"
            << " tau=" << torque
            << " status=0x" << std::hex << status_word
            << " err=" << errorString();
        return oss.str();
    }
};

} // namespace protocol
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_PROTOCOL_MOTOR_FEEDBACK_HPP
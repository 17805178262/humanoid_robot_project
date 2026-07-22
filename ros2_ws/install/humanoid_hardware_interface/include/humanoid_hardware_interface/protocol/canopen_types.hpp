/**
 * @file    canopen_types.hpp
 * @brief   CANopen 协议常量和类型定义
 * @details 集中定义所有 CANopen 相关的：
 *            - COB-ID 偏移量
 *            - 控制字
 *            - 对象字典索引
 *            - 操作模式
 *          这样修改常量只需要改这一个文件
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_PROTOCOL_CANOPEN_TYPES_HPP
#define HUMANOID_HARDWARE_INTERFACE_PROTOCOL_CANOPEN_TYPES_HPP

#include <cstdint>

namespace humanoid_hardware_interface {
namespace protocol {

// ==========================================================================
// COB-ID 基地址
// CANopen 规定了不同功能的帧 ID 范围
// 实际 ID = 基地址 + node_id
// ==========================================================================
namespace CobId
{
    constexpr uint32_t NMT         = 0x000; // 网络管理帧
    constexpr uint32_t SYNC        = 0x080; // 同步帧
    constexpr uint32_t EMCY        = 0x080; // 紧急帧（EMCY）
    constexpr uint32_t TPDO1       = 0x180; // 电机→主机 位置+速度
    constexpr uint32_t TPDO2       = 0x280; // 电机→主机 力矩+状态+错误
    constexpr uint32_t RPDO1       = 0x200; // 主机→电机 位置命令（IP模式）
    constexpr uint32_t SDO_REQ     = 0x600; // SDO 请求（主机→电机）
    constexpr uint32_t SDO_RESP    = 0x580; // SDO 响应（电机→主机）
    constexpr uint32_t HEARTBEAT   = 0x700; // 心跳帧
} // namespace CobId

// ==========================================================================
// CANopen 控制字（写入对象字典 0x6040）
// 用于驱动电机状态机
// ==========================================================================
namespace ControlWord
{
    constexpr uint16_t SHUTDOWN              = 0x0006; // 准备
    constexpr uint16_t SWITCH_ON             = 0x0007; // 就绪
    constexpr uint16_t ENABLE_OPERATION      = 0x000F; // 使能
    constexpr uint16_t ENABLE_IP_MODE        = 0x001F; // 激活IP插补模式
    constexpr uint16_t FAULT_RESET           = 0x0080; // 清除错误
    constexpr uint16_t QUICK_STOP           = 0x0002; // 快速停止
} // namespace ControlWord

// ==========================================================================
// NMT 命令字
// ==========================================================================
namespace NmtCommand
{
    constexpr uint8_t START_NODE            = 0x01; // 启动节点
    constexpr uint8_t STOP_NODE             = 0x02; // 停止节点
    constexpr uint8_t ENTER_PRE_OP          = 0x80; // 进入预操作
    constexpr uint8_t RESET_NODE            = 0x81; // 重置节点
    constexpr uint8_t RESET_COMM            = 0x82; // 重置通信
} // namespace NmtCommand

// ==========================================================================
// SDO 命令字（写入 SDO 请求帧的第一个字节）
// ==========================================================================
namespace SdoCommand
{
    constexpr uint8_t WRITE_1BYTE  = 0x2F; // 写1字节
    constexpr uint8_t WRITE_2BYTE  = 0x2B; // 写2字节
    constexpr uint8_t WRITE_4BYTE  = 0x23; // 写4字节
    constexpr uint8_t READ         = 0x40; // 读请求
} // namespace SdoCommand

// ==========================================================================
// 常用对象字典索引
// ==========================================================================
namespace ObjDict
{
    // 控制和状态
    constexpr uint16_t ERROR_CODE       = 0x603F; // 错误码
    constexpr uint16_t CONTROL_WORD     = 0x6040; // 控制字
    constexpr uint16_t STATUS_WORD      = 0x6041; // 状态字
    constexpr uint16_t OPERATE_MODE     = 0x6060; // 操作模式设置
    constexpr uint16_t OPERATE_MODE_DIS = 0x6061; // 操作模式显示

    // 位置
    constexpr uint16_t ACTUAL_POSITION  = 0x6064; // 实际位置（只读）
    constexpr uint16_t TARGET_POSITION  = 0x607A; // 目标位置

    // 速度
    constexpr uint16_t ACTUAL_VELOCITY  = 0x606C; // 实际速度（只读）

    // 力矩
    constexpr uint16_t ACTUAL_TORQUE    = 0x6077; // 实际力矩（只读）
    constexpr uint16_t TARGET_TORQUE    = 0x6071; // 目标力矩

    // IP插补位置
    constexpr uint16_t IP_DATA          = 0x60C1; // 插补位置数据
    constexpr uint16_t IP_TIME_PERIOD   = 0x60C2; // 插补周期

    // RPDO 参数（0x1400 = RPDO1）
    constexpr uint16_t RPDO1_PARAM      = 0x1400;

    // RPDO 映射（0x1600 = RPDO1 映射）
    constexpr uint16_t RPDO1_MAP        = 0x1600;

    // 同步计数器
    constexpr uint16_t SYNC_COUNTER     = 0x1019;

    // TPDO 参数（0x1800 = TPDO1, 0x1801 = TPDO2）
    constexpr uint16_t TPDO1_PARAM      = 0x1800;
    constexpr uint16_t TPDO2_PARAM      = 0x1801;

    // TPDO 映射（0x1A00 = TPDO1映射, 0x1A01 = TPDO2映射）
    constexpr uint16_t TPDO1_MAP        = 0x1A00;
    constexpr uint16_t TPDO2_MAP        = 0x1A01;
} // namespace ObjDict

// ==========================================================================
// 操作模式值（写入 ObjDict::OPERATE_MODE）
// ==========================================================================
namespace OperateMode
{
    constexpr int8_t PROFILE_POSITION    = 1;  // 轮廓位置模式
    constexpr int8_t PROFILE_VELOCITY    = 3;  // 轮廓速度模式
    constexpr int8_t PROFILE_TORQUE      = 4;  // 轮廓力矩模式
    constexpr int8_t HOMING              = 6;  // 归零模式
    constexpr int8_t INTERPOLATED_POS    = 7;  // IP插补位置模式（我们用这个）
    constexpr int8_t CYCLIC_SYNC_POS     = 8;  // CSP同步位置模式
} // namespace OperateMode

// ==========================================================================
// 编码器和换算相关
// ==========================================================================
namespace Encoder
{
    /// 编码器分辨率：65536 counts/revolution（16位编码器）
    constexpr double RESOLUTION = 65536.0;

    /// 2π 常量（弧度换算用）
    constexpr double TWO_PI = 6.283185307179586;
} // namespace Encoder

} // namespace protocol
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_PROTOCOL_CANOPEN_TYPES_HPP
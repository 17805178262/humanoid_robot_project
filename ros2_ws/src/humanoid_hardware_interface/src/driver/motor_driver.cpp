/**
 * @file    motor_driver.cpp
 * @brief   单个电机驱动类（实现）
 * @details 第二版：
 *            1. 支持主动读取对象字典
 *            2. 支持更严格的 SDO 响应等待
 *            3. enable/config 模式支持“写后确认”
 */

#include "humanoid_hardware_interface/driver/motor_driver.hpp"

#include <iostream>
#include <thread>
#include <chrono>

namespace humanoid_hardware_interface {
namespace driver {

// ==========================================================================
// 状态枚举转字符串
// ==========================================================================
std::string motorStatusToString(MotorStatus status)
{
    switch (status) {
        case MotorStatus::UNINITIALIZED: return "UNINITIALIZED";
        case MotorStatus::OFFLINE:       return "OFFLINE";
        case MotorStatus::ONLINE:        return "ONLINE";
        case MotorStatus::FAULT:         return "FAULT";
        case MotorStatus::ENABLED:       return "ENABLED";
        case MotorStatus::RUNNING:       return "RUNNING";
        default:                         return "UNKNOWN";
    }
}

// ==========================================================================
// 构造 / 析构
// ==========================================================================
MotorDriver::MotorDriver(const Config& config, hal::CanBus& bus)
    : config_(config)
    , bus_(bus)
    , protocol_(protocol::CanopenProtocol::Config{
          config.node_id,
          config.reduction_ratio,
          config.direction
      })
    , status_(MotorStatus::UNINITIALIZED)
    , last_cmd_pos_rad_(0.0)
{
    std::cout << "[MotorDriver:" << config_.name << "] "
              << "创建完成 node=" << static_cast<int>(config_.node_id)
              << " rdc=" << config_.reduction_ratio
              << std::endl;
}

MotorDriver::~MotorDriver()
{
    if (isEnabled()) {
        std::cout << "[MotorDriver:" << config_.name << "] "
                  << "析构时自动失能" << std::endl;
        disable();
    }
}

// ==========================================================================
// 生命周期接口
// ==========================================================================

bool MotorDriver::ping()
{
    std::cout << "[MotorDriver:" << config_.name << "] "
              << "ping node=" << static_cast<int>(config_.node_id)
              << " ..." << std::endl;

    uint32_t device_type = 0;
    bool ok = readDeviceType(device_type);

    if (ok) {
        status_.store(MotorStatus::ONLINE);
        std::cout << "[MotorDriver:" << config_.name << "] "
                  << "ping 成功，device_type=0x"
                  << std::hex << device_type << std::dec
                  << std::endl;
    } else {
        status_.store(MotorStatus::OFFLINE);
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "ping 失败：未收到设备类型响应" << std::endl;
    }

    return ok;
}

bool MotorDriver::clearFault()
{
    std::cout << "[MotorDriver:" << config_.name << "] "
              << "清除故障 ..." << std::endl;

    hal::CanFrame frame = protocol_.buildClearErrorCmd();

    bool ok = sendSdoWriteAndWaitAck(
        frame,
        protocol::ObjDict::CONTROL_WORD,
        0x00,
        config_.sdo_timeout_ms);

    if (!ok) {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "clearFault 失败" << std::endl;
        return false;
    }

    // 给驱动一点时间清错
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::cout << "[MotorDriver:" << config_.name << "] "
              << "清除故障命令已确认" << std::endl;

    return true;
}

bool MotorDriver::enable()
{
    std::cout << "[MotorDriver:" << config_.name << "] "
              << "使能电机 ..." << std::endl;

    auto seq = protocol_.buildEnableSeq();

    for (size_t i = 0; i < seq.size(); ++i) {
        bool ok = sendSdoWriteAndWaitAck(
            seq[i],
            protocol::ObjDict::CONTROL_WORD,
            0x00,
            config_.sdo_timeout_ms);

        if (!ok) {
            std::cerr << "[MotorDriver:" << config_.name << "] "
                      << "使能序列第 " << (i + 1) << "/" << seq.size()
                      << " 步失败" << std::endl;
            return false;
        }

        std::cout << "[MotorDriver:" << config_.name << "] "
                  << "使能序列 " << (i + 1) << "/" << seq.size()
                  << " 确认成功" << std::endl;

        sdoDelay();
    }

    status_.store(MotorStatus::ENABLED);

    std::cout << "[MotorDriver:" << config_.name << "] "
              << "使能完成 ✅" << std::endl;

    return true;
}

bool MotorDriver::disable()
{
    std::cout << "[MotorDriver:" << config_.name << "] "
              << "失能电机 ..." << std::endl;

    hal::CanFrame frame = protocol_.buildControlWordCmd(
        protocol::ControlWord::SHUTDOWN);

    bool ok = sendSdoWriteAndWaitAck(
        frame,
        protocol::ObjDict::CONTROL_WORD,
        0x00,
        config_.sdo_timeout_ms);

    if (!ok) {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "失能失败" << std::endl;
        return false;
    }

    status_.store(MotorStatus::ONLINE);

    std::cout << "[MotorDriver:" << config_.name << "] "
              << "失能完成" << std::endl;
    return true;
}

bool MotorDriver::configIpMode(int period_ms)
{
    std::cout << "[MotorDriver:" << config_.name << "] "
              << "配置完整 IP 模式 period=" << period_ms << "ms ..."
              << std::endl;

    // --------------------------------------------------------------
    // 1. 进入 Pre-Operational（PDO 映射修改建议在这个状态下做）
    // --------------------------------------------------------------
    {
        hal::CanFrame nmt_preop = protocol_.buildNmtCmd(
            protocol::NmtCommand::ENTER_PRE_OP);

        if (!bus_.send(nmt_preop)) {
            std::cerr << "[MotorDriver:" << config_.name << "] "
                      << "发送 NMT Pre-Op 失败" << std::endl;
            return false;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // --------------------------------------------------------------
    // 2. 发送完整 IP 配置序列
    // --------------------------------------------------------------
    auto seq = protocol_.buildIpModeConfigSeq(period_ms);

    for (size_t i = 0; i < seq.size(); ++i) {
        const hal::CanFrame& frame = seq[i];

        // 从 SDO 帧里直接取 index/sub，作为确认目标
        const uint16_t expected_index =
            static_cast<uint16_t>(frame.data[1]) |
            (static_cast<uint16_t>(frame.data[2]) << 8);
        const uint8_t expected_sub = frame.data[3];

        bool ok = sendSdoWriteAndWaitAck(
            frame,
            expected_index,
            expected_sub,
            config_.sdo_timeout_ms);

        if (!ok) {
            std::cerr << "[MotorDriver:" << config_.name << "] "
                      << "IP 配置第 " << (i + 1) << "/" << seq.size()
                      << " 步失败，index=0x"
                      << std::hex << expected_index
                      << " sub=0x" << static_cast<int>(expected_sub)
                      << std::dec << std::endl;
            return false;
        }

        std::cout << "[MotorDriver:" << config_.name << "] "
                  << "IP 配置 " << (i + 1) << "/" << seq.size()
                  << " 确认成功" << std::endl;

        sdoDelay();
    }

    // --------------------------------------------------------------
    // 3. 启动节点（进入 Operational）
    // --------------------------------------------------------------
    {
        hal::CanFrame nmt_start = protocol_.buildNmtCmd(
            protocol::NmtCommand::START_NODE);

        if (!bus_.send(nmt_start)) {
            std::cerr << "[MotorDriver:" << config_.name << "] "
                      << "发送 NMT Start 失败" << std::endl;
            return false;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // --------------------------------------------------------------
    // 4. 主动读取模式显示，确认已经切换成 7（IP模式）
    // --------------------------------------------------------------
    int8_t mode_display = 0;
    if (!readOperateMode(mode_display)) {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "读取模式显示失败" << std::endl;
        return false;
    }

    std::cout << "[MotorDriver:" << config_.name << "] "
              << "当前模式显示 = " << static_cast<int>(mode_display)
              << std::endl;

    if (mode_display != protocol::OperateMode::INTERPOLATED_POS) {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "模式未切换到 IP(7)" << std::endl;
        return false;
    }

    std::cout << "[MotorDriver:" << config_.name << "] "
              << "完整 IP 模式配置完成 ✅" << std::endl;

    return true;
}

// ==========================================================================
// 主动读取接口（第二版重点）
// ==========================================================================

bool MotorDriver::readDeviceType(uint32_t& value)
{
    return readObjectU32(0x1000, 0x00, value);
}

bool MotorDriver::readStatusWord(uint16_t& value)
{
    return readObjectU16(protocol::ObjDict::STATUS_WORD, 0x00, value);
}

bool MotorDriver::readErrorCode(uint16_t& value)
{
    return readObjectU16(protocol::ObjDict::ERROR_CODE, 0x00, value);
}

bool MotorDriver::readOperateMode(int8_t& value)
{
    return readObjectI8(protocol::ObjDict::OPERATE_MODE_DIS, 0x00, value);
}

bool MotorDriver::readActualPosition(double& value_rad)
{
    int32_t pulse = 0;
    bool ok = readObjectI32(protocol::ObjDict::ACTUAL_POSITION, 0x00, pulse);
    if (!ok) {
        return false;
    }

    value_rad = protocol_.pulseToRad(pulse);

    // 同步更新 feedback_
    {
        std::lock_guard<std::mutex> lock(feedback_mtx_);
        feedback_.position = value_rad;
    }

    return true;
}

bool MotorDriver::readActualVelocity(double& value_rad_s)
{
    int32_t pulse = 0;
    bool ok = readObjectI32(protocol::ObjDict::ACTUAL_VELOCITY, 0x00, pulse);
    if (!ok) {
        return false;
    }

    value_rad_s = protocol_.pulseToRad(pulse);

    {
        std::lock_guard<std::mutex> lock(feedback_mtx_);
        feedback_.velocity = value_rad_s;
    }

    return true;
}

bool MotorDriver::readActualTorque(int16_t& value)
{
    bool ok = readObjectI16(protocol::ObjDict::ACTUAL_TORQUE, 0x00, value);
    if (!ok) {
        return false;
    }

    {
        std::lock_guard<std::mutex> lock(feedback_mtx_);
        feedback_.torque = value;
    }

    return true;
}

// ==========================================================================
// 控制接口
// ==========================================================================

bool MotorDriver::sendPosition(double pos_rad)
{
    MotorStatus s = status_.load();
    if (s != MotorStatus::ENABLED && s != MotorStatus::RUNNING) {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "sendPosition 失败：电机未使能（当前状态: "
                  << motorStatusToString(s) << "）" << std::endl;
        return false;
    }

    if (!checkPositionLimit(pos_rad)) {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "sendPosition 失败：超出限位范围 ["
                  << config_.pos_limit_min << ", "
                  << config_.pos_limit_max << "] "
                  << "目标=" << pos_rad << " rad"
                  << std::endl;
        return false;
    }

    hal::CanFrame frame = protocol_.buildPositionCmd(pos_rad);

    bool ok = bus_.send(frame);
    if (ok) {
        last_cmd_pos_rad_ = pos_rad;
        status_.store(MotorStatus::RUNNING);
    } else {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "sendPosition 发送失败" << std::endl;
    }

    return ok;
}

// ==========================================================================
// 状态查询接口
// ==========================================================================

protocol::MotorFeedback MotorDriver::getFeedback() const
{
    std::lock_guard<std::mutex> lock(feedback_mtx_);
    return feedback_;
}

MotorStatus MotorDriver::getStatus() const
{
    return status_.load();
}

bool MotorDriver::hasError() const
{
    std::lock_guard<std::mutex> lock(feedback_mtx_);
    return feedback_.hasError();
}

bool MotorDriver::isEnabled() const
{
    MotorStatus s = status_.load();
    return s == MotorStatus::ENABLED || s == MotorStatus::RUNNING;
}

// ==========================================================================
// onFrame - 处理收到的帧
// ==========================================================================

void MotorDriver::onFrame(const hal::CanFrame& frame)
{
    // --------------------------------------------------------------
    // 1. 先检查是否是本节点的 SDO 响应
    // --------------------------------------------------------------
    const uint32_t sdo_resp_id = 0x580 + config_.node_id;

    if (frame.id == sdo_resp_id && frame.len >= 4) {
        SdoReply reply;
        reply.valid = true;
        reply.cmd   = frame.data[0];
        reply.index = static_cast<uint16_t>(frame.data[1]) |
                     (static_cast<uint16_t>(frame.data[2]) << 8);
        reply.sub   = frame.data[3];

        // abort 响应：0x80
        if (reply.cmd == 0x80 && frame.len >= 8) {
            reply.abort = true;
            reply.abort_code =
                static_cast<uint32_t>(frame.data[4]) |
               (static_cast<uint32_t>(frame.data[5]) << 8) |
               (static_cast<uint32_t>(frame.data[6]) << 16) |
               (static_cast<uint32_t>(frame.data[7]) << 24);
        }
        // 写确认：0x60
        else if (reply.cmd == 0x60) {
            reply.size = 0;
        }
        // 读响应：expedited upload
        else if (reply.cmd == 0x4F) {  // 1 byte
            reply.size = 1;
            reply.data[0] = frame.data[4];
        }
        else if (reply.cmd == 0x4B) {  // 2 bytes
            reply.size = 2;
            reply.data[0] = frame.data[4];
            reply.data[1] = frame.data[5];
        }
        else if (reply.cmd == 0x47) {  // 3 bytes
            reply.size = 3;
            reply.data[0] = frame.data[4];
            reply.data[1] = frame.data[5];
            reply.data[2] = frame.data[6];
        }
        else if (reply.cmd == 0x43) {  // 4 bytes
            reply.size = 4;
            reply.data[0] = frame.data[4];
            reply.data[1] = frame.data[5];
            reply.data[2] = frame.data[6];
            reply.data[3] = frame.data[7];
        }

        {
            std::lock_guard<std::mutex> lock(sdo_mtx_);
            last_sdo_reply_ = reply;
        }
        sdo_cv_.notify_all();
    }

    // --------------------------------------------------------------
    // 2. 再尝试解析 TPDO / HEARTBEAT
    // --------------------------------------------------------------
    std::lock_guard<std::mutex> lock(feedback_mtx_);
    const bool parsed = protocol_.parseFrame(frame, feedback_);

    if (!parsed) {
        return;
    }

    if (feedback_.error_code != 0) {
        status_.store(MotorStatus::FAULT);
    }
}

// ==========================================================================
// 内部 SDO 工具
// ==========================================================================

bool MotorDriver::sendSdoAndWait(const hal::CanFrame& frame,
                                  uint16_t             expected_index,
                                  uint8_t              expected_sub,
                                  SdoReply&            out_reply,
                                  int                  timeout_ms)
{
    // 清空上次结果
    {
        std::lock_guard<std::mutex> lock(sdo_mtx_);
        last_sdo_reply_ = SdoReply{};
    }

    // 发送
    if (!bus_.send(frame)) {
        return false;
    }

    // 等待匹配的响应
    std::unique_lock<std::mutex> lock(sdo_mtx_);
    bool ok = sdo_cv_.wait_for(
        lock,
        std::chrono::milliseconds(timeout_ms),
        [this, expected_index, expected_sub]() {
            return last_sdo_reply_.valid &&
                   last_sdo_reply_.index == expected_index &&
                   last_sdo_reply_.sub   == expected_sub;
        });

    if (!ok) {
        return false;  // 超时
    }

    out_reply = last_sdo_reply_;

    if (out_reply.abort) {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "SDO abort: index=0x" << std::hex << expected_index
                  << " sub=0x" << static_cast<int>(expected_sub)
                  << " abort=0x" << out_reply.abort_code
                  << std::dec << std::endl;
        return false;
    }

    return true;
}

bool MotorDriver::sendSdoWriteAndWaitAck(const hal::CanFrame& frame,
                                          uint16_t             expected_index,
                                          uint8_t              expected_sub,
                                          int                  timeout_ms)
{
    SdoReply reply;
    bool ok = sendSdoAndWait(frame, expected_index, expected_sub,
                             reply, timeout_ms);
    if (!ok) {
        return false;
    }

    if (reply.cmd != 0x60) {
        std::cerr << "[MotorDriver:" << config_.name << "] "
                  << "收到的不是 SDO 写确认，cmd=0x"
                  << std::hex << static_cast<int>(reply.cmd)
                  << std::dec << std::endl;
        return false;
    }

    return true;
}

bool MotorDriver::readObjectU8(uint16_t index, uint8_t sub, uint8_t& value)
{
    hal::CanFrame req = protocol_.buildSdoReadCmd(index, sub);

    SdoReply reply;
    bool ok = sendSdoAndWait(req, index, sub, reply, config_.sdo_timeout_ms);
    if (!ok) {
        return false;
    }

    if (reply.size < 1) {
        return false;
    }

    value = reply.data[0];
    return true;
}

bool MotorDriver::readObjectU16(uint16_t index, uint8_t sub, uint16_t& value)
{
    hal::CanFrame req = protocol_.buildSdoReadCmd(index, sub);

    SdoReply reply;
    bool ok = sendSdoAndWait(req, index, sub, reply, config_.sdo_timeout_ms);
    if (!ok) {
        return false;
    }

    if (reply.size < 2) {
        return false;
    }

    value = static_cast<uint16_t>(reply.data[0]) |
           (static_cast<uint16_t>(reply.data[1]) << 8);
    return true;
}

bool MotorDriver::readObjectU32(uint16_t index, uint8_t sub, uint32_t& value)
{
    hal::CanFrame req = protocol_.buildSdoReadCmd(index, sub);

    SdoReply reply;
    bool ok = sendSdoAndWait(req, index, sub, reply, config_.sdo_timeout_ms);
    if (!ok) {
        return false;
    }

    if (reply.size < 4) {
        return false;
    }

    value = static_cast<uint32_t>(reply.data[0]) |
           (static_cast<uint32_t>(reply.data[1]) << 8) |
           (static_cast<uint32_t>(reply.data[2]) << 16) |
           (static_cast<uint32_t>(reply.data[3]) << 24);
    return true;
}

bool MotorDriver::readObjectI8(uint16_t index, uint8_t sub, int8_t& value)
{
    uint8_t tmp = 0;
    bool ok = readObjectU8(index, sub, tmp);
    if (!ok) {
        return false;
    }

    value = static_cast<int8_t>(tmp);
    return true;
}

bool MotorDriver::readObjectI16(uint16_t index, uint8_t sub, int16_t& value)
{
    uint16_t tmp = 0;
    bool ok = readObjectU16(index, sub, tmp);
    if (!ok) {
        return false;
    }

    value = static_cast<int16_t>(tmp);
    return true;
}

bool MotorDriver::readObjectI32(uint16_t index, uint8_t sub, int32_t& value)
{
    uint32_t tmp = 0;
    bool ok = readObjectU32(index, sub, tmp);
    if (!ok) {
        return false;
    }

    value = static_cast<int32_t>(tmp);
    return true;
}

// ==========================================================================
// 内部辅助函数
// ==========================================================================

bool MotorDriver::checkPositionLimit(double pos_rad) const
{
    return pos_rad >= config_.pos_limit_min &&
           pos_rad <= config_.pos_limit_max;
}

void MotorDriver::sdoDelay() const
{
    std::this_thread::sleep_for(
        std::chrono::milliseconds(config_.sdo_interval_ms));
}

} // namespace driver
} // namespace humanoid_hardware_interface
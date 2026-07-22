/**
 * @file    limb_controller.hpp
 * @brief   肢体级控制器（头文件）
 *
 * @details 一个实例对应机器人的一条肢体（右臂/左臂/躯干等）。
 *          内部拥有：
 *            - CanBringup：负责 CAN 接口系统级准备
 *            - CanBus：负责 CAN 总线收发
 *            - MotorDriver × N：负责各关节电机驱动
 *            - SafetyChecker：负责安全检查
 *
 * 设计原则：
 *   1. 降级运行：单个电机故障不影响其他电机，自动跳过
 *   2. 安全优先：所有位置命令都经过 SafetyChecker 检查
 *   3. 状态透明：提供完整的诊断接口给上层
 *
 * 调用关系：
 *   RobotHardware
 *       └── LimbController × N
 *               ├── CanBringup（系统级 CAN 准备）
 *               ├── CanBus（总线收发）
 *               ├── MotorDriver × N（单电机驱动）
 *               └── SafetyChecker（安全检查）
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONTROLLER_HPP
#define HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONTROLLER_HPP

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"
#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/driver/motor_driver.hpp"
#include "humanoid_hardware_interface/safety/safety_checker.hpp"

#include <string>
#include <vector>
#include <memory>
#include <atomic>
#include <mutex>

namespace humanoid_hardware_interface {
namespace limb {

/**
 * @brief 肢体级控制器
 */
class LimbController
{
public:

    // ------------------------------------------------------------------
    // 配置结构体
    // ------------------------------------------------------------------

    /**
     * @brief 肢体配置
     *
     * 通常由 LimbConfigLoader::loadFromYaml() 从 YAML 文件加载。
     */
    struct Config
    {
        /// 肢体名称，如 "right_arm"
        std::string limb_name;

        /// CAN 接口配置（tty 设备、接口名、波特率等）
        bringup::CanInterfaceConfig can_config;

        /// USB-CAN 设备索引（0 表示第一个插入的设备）
        int can_device_index {0};

        /// 该肢体下每个电机的配置列表（按关节顺序）
        std::vector<driver::MotorDriver::Config> motors;

        /// 控制周期（毫秒），和 ros2_control update_rate 对应
        int control_period_ms {5};

        /// CAN 总线打开后的预热等待时间（毫秒）
        int bus_warmup_ms {800};

        /// 肢体级安全参数（通信超时、速度/力矩检查开关等）
        safety::LimbSafetyConfig safety_config;
    };

    // ------------------------------------------------------------------
    // 构造 / 析构
    // ------------------------------------------------------------------

    explicit LimbController(const Config& config);

    /// 析构时自动调用 shutdown()
    ~LimbController();

    /// 禁止拷贝
    LimbController(const LimbController&)            = delete;
    LimbController& operator=(const LimbController&) = delete;

    // ------------------------------------------------------------------
    // 生命周期接口
    // ------------------------------------------------------------------

    /**
     * @brief 初始化肢体
     *
     * 按顺序执行：
     *   1. CAN bringup（slcand + ip link up）
     *   2. 创建 CanBus
     *   3. 创建各 MotorDriver（带 joint_index）
     *   4. 注册 CAN 回调
     *   5. 打开总线
     *   6. 等待总线稳定
     *   7. 创建 SafetyChecker 并注入各 MotorDriver
     *   8. 初始化命令位置缓存
     *
     * @return true 成功 / false 失败
     */
    bool init();

    /**
     * @brief 关闭肢体
     *
     * 按顺序执行：
     *   1. disableAll()（失能所有电机）
     *   2. 关闭并释放 CanBus
     *   3. 释放 SafetyChecker
     */
    void shutdown();

    /**
     * @brief 查询是否已初始化
     */
    bool isInitialized() const { return initialized_.load(); }

    // ------------------------------------------------------------------
    // 组级操作
    // ------------------------------------------------------------------

    /**
     * @brief ping 所有电机，确认在线
     * @return true 全部在线 / false 至少一个离线
     */
    bool pingAll();

    /**
     * @brief 清除所有电机故障
     * @return true 成功 / false 至少一个失败
     */
    bool clearFaultAll();

    /**
     * @brief 配置所有电机为 IP 插补位置模式
     *
     * 内部会同时配置 TPDO（让电机开始发送状态）
     * 和 RPDO（配置位置命令接收方式）。
     *
     * @param period_ms 插补周期（毫秒），默认 5ms
     * @return true 成功 / false 至少一个失败
     */
    bool configIpModeAll(int period_ms = 5);

    /**
     * @brief 使能所有电机
     *
     * 急停状态下拒绝使能。
     *
     * @return true 成功 / false 失败或处于急停
     */
    bool enableAll();

    /**
     * @brief 失能所有当前已使能的电机
     * @return true 全部成功 / false 至少一个失败
     */
    bool disableAll();

    // ------------------------------------------------------------------
    // 状态读取
    // ------------------------------------------------------------------

    /**
     * @brief 通过 SDO 主动读取所有电机的实际位置
     *
     * 注意：这是阻塞式 SDO 读取，不适合在实时控制周期内使用。
     * 实时路径请使用 MotorDriver::getFeedback()（TPDO 缓存）。
     *
     * @param positions 输出：各关节位置（弧度），长度 = 电机数
     * @return true 成功 / false 至少一个读取失败
     */
    bool readAllPositions(std::vector<double>& positions);

    /**
     * @brief 检查是否有电机处于故障状态
     *
     * 降级运行策略：
     *   - 部分电机故障（但不是全部）→ 返回 false（允许降级运行）
     *   - 全部电机故障 → 返回 true
     *   - 处于急停状态 → 返回 true
     *
     * @return true 整条 limb 不可用 / false 至少部分可用
     */
    bool anyFault() const;

    /**
     * @brief 执行一轮反馈安全检查
     *
     * 逐电机检查（跳过已知故障电机）：
     *   - 电机 error_code 是否为 0
     *   - 速度是否超限
     *   - 力矩是否超限
     *   - 位置跟踪误差是否过大
     *
     * @return true 全部正常 / false 检测到异常
     */
    bool checkFeedbackSafety();

    /**
     * @brief 检查是否存在通信超时的关节
     * @return true 存在超时 / false 正常
     */
    bool hasCommunicationTimeout() const;

    // ------------------------------------------------------------------
    // 运动控制
    // ------------------------------------------------------------------

    /**
     * @brief 保持当前位置一段时间
     *
     * 读取当前实际位置作为保持目标，
     * 在 hold_ms 时间内持续发送这个位置命令。
     *
     * @param hold_ms 保持时间（毫秒）
     * @return true 成功 / false 发送失败或检测到故障
     */
    bool holdCurrentPositionAll(int hold_ms);

    /**
     * @brief 线性插值运动到目标位置
     *
     * 从当前实际位置出发，在 move_ms 时间内线性插值到目标。
     * 发送前会 clamp 到软件限位范围内。
     *
     * @param target_positions 目标位置（弧度），长度 = 电机数
     * @param move_ms          运动时间（毫秒）
     * @return true 成功 / false 安全检查失败或发送失败
     */
    bool moveAll(const std::vector<double>& target_positions, int move_ms);

    /**
     * @brief 在当前位置基础上增量运动
     *
     * @param offsets  各关节增量（弧度），长度 = 电机数
     * @param move_ms  运动时间（毫秒）
     * @return true 成功 / false 失败
     */
    bool moveByOffsetAll(const std::vector<double>& offsets, int move_ms);

    // ------------------------------------------------------------------
    // 急停接口
    // ------------------------------------------------------------------

    /**
     * @brief 触发急停
     *
     * 执行：
     *   1. SafetyChecker::triggerEmergencyStop()（标记急停状态）
     *   2. disableAll()（立即失能所有电机）
     *
     * 急停后所有运动命令会被拒绝，
     * 需要调用 resetEmergencyStop() 才能恢复。
     *
     * @param reason 急停原因（用于诊断记录）
     */
    void emergencyStop(const std::string& reason = "manual");

    /**
     * @brief 是否处于急停状态
     */
    bool isEmergencyStopped() const;

    /**
     * @brief 重置急停状态
     *
     * 只清除急停标志，不会自动使能电机。
     * 调用后需要手动调用 clearFaultAll() + enableAll() 才能恢复运动。
     */
    void resetEmergencyStop();

    // ------------------------------------------------------------------
    // ROS2 接口（供 HumanoidSystem / RobotHardware 使用）
    // ------------------------------------------------------------------

    /**
     * @brief 通过肢体级安全路径发送一组关节位置命令
     *
     * 这是 HumanoidSystem::write() 调用的统一命令入口。
     * 所有来自 ros2_control 的命令都应该走这个接口，
     * 不应直接调用 MotorDriver::sendPosition()。
     *
     * 内部流程：
     *   1. 检查初始化状态
     *   2. 检查急停状态
     *   3. safeSendAllPositions()
     *      a. SafetyChecker::checkAllPositionCommands()
     *      b. 跳过故障/离线电机
     *      c. 逐电机 sendPosition()
     *      d. 判定 limb 整体是否可用
     *
     * @param positions 目标关节位置（弧度），长度必须等于电机数
     * @return true 至少一个电机发送成功 / false 全部失败或急停
     */
    bool sendJointGroupCommand(const std::vector<double>& positions);

    // ------------------------------------------------------------------
    // 诊断接口
    // ------------------------------------------------------------------

    /**
     * @brief 打印所有电机的诊断信息到 stdout
     *
     * 通过 SDO 主动读取：状态字、错误码、模式、位置、力矩
     * 注意：这是阻塞式读取，不适合在实时控制周期内调用。
     */
    void printDiagnostics();

    /**
     * @brief 获取最近一次命令发送失败的关节名
     */
    std::string getLastFailedJoint() const;

    /**
     * @brief 获取最近一次命令发送失败的原因
     */
    std::string getLastFailureReason() const;

    // ------------------------------------------------------------------
    // 基本信息查询
    // ------------------------------------------------------------------

    /// 获取肢体名称
    const std::string& getName() const { return config_.limb_name; }

    /// 获取电机数量
    std::size_t size() const { return drivers_.size(); }

    /// 获取某个电机的驱动指针（可写）
    driver::MotorDriver* getMotor(std::size_t index);

    /// 获取某个电机的驱动指针（只读）
    const driver::MotorDriver* getMotor(std::size_t index) const;

    /// 获取肢体配置
    const Config& getConfig() const { return config_; }

private:

    // ------------------------------------------------------------------
    // 内部辅助函数
    // ------------------------------------------------------------------

    /**
     * @brief 带安全检查和降级策略的位置命令发送
     *
     * 和之前版本的区别：
     *   - 跳过 FAULT/OFFLINE/UNINITIALIZED 状态的电机
     *   - 只要有一个电机发送成功，整条 limb 就判定为可用
     *   - 只有当所有非跳过电机都失败时才返回 false
     *
     * @param positions 目标位置（弧度），长度 = 电机数
     * @return true 至少一个发送成功 / false 全部失败
     */
    bool safeSendAllPositions(const std::vector<double>& positions);

    /**
     * @brief 检查向量长度是否等于电机数
     * @param vec  待检查的向量
     * @param name 向量名称（用于错误日志）
     * @return true 长度匹配 / false 不匹配
     */
    bool checkVectorSize(const std::vector<double>& vec,
                         const std::string& name) const;

    /**
     * @brief 把目标位置 clamp 到软件限位范围内
     * @param targets 原始目标位置
     * @return clamp 后的目标位置
     */
    std::vector<double> clampToLimits(
        const std::vector<double>& targets) const;

    /**
     * @brief 从 MotorDriver::Config 自动构造 SafetyChecker
     *
     * 安全层的限位参数和驱动层保持一致（同一套数据）。
     * 构造完成后把 SafetyChecker 指针注入每个 MotorDriver，
     * 这样 MotorDriver 收到 TPDO 时能直接更新通信时间戳。
     */
    void buildSafetyChecker();

    // ------------------------------------------------------------------
    // 成员变量
    // ------------------------------------------------------------------

    /// 肢体配置（构造时传入，之后不变）
    Config config_;

    /// CAN 接口系统级准备
    bringup::CanBringup bringup_;

    /// CAN 总线（init 时创建）
    std::unique_ptr<hal::CanBus> bus_;

    /// 各关节电机驱动（init 时创建，顺序和 config_.motors 一致）
    std::vector<std::unique_ptr<driver::MotorDriver>> drivers_;

    /// 安全检查器（init 时创建）
    std::unique_ptr<safety::SafetyChecker> safety_checker_;

    /// 初始化状态标志
    std::atomic<bool> initialized_ {false};

    /// 最近一次发给各电机的命令位置（用于跟踪误差检查）
    std::vector<double> last_cmd_positions_;

    /// 最近一次命令发送失败的关节名和原因（诊断用）
    mutable std::mutex last_failure_mtx_;
    std::string last_failed_joint_;
    std::string last_failure_reason_;

    /// 预分配的 feedback 缓存（避免 checkFeedbackSafety 每次堆分配）
    std::vector<protocol::MotorFeedback> feedback_cache_;
};

} // namespace limb
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONTROLLER_HPP
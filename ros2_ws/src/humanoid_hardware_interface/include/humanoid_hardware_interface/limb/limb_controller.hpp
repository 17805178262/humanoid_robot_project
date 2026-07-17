/**
 * @file    limb_controller.hpp
 * @brief   肢体级控制器（头文件）
 * @details 第二版：集成 SafetyChecker
 *
 *          新增能力：
 *            1. 发位置命令前做安全检查
 *            2. 运动过程中做反馈检查
 *            3. 支持急停接口
 *            4. 安全参数从 YAML 已加载的 MotorDriver::Config 自动复用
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

namespace humanoid_hardware_interface {
namespace limb {

/**
 * @brief 肢体控制器
 *
 * 一个实例对应一条肢体
 * 内部拥有 CanBus + MotorDrivers + SafetyChecker
 */
class LimbController
{
public:

    /**
     * @brief 肢体配置
     */
    struct Config
    {
        std::string limb_name;

        bringup::CanInterfaceConfig can_config;
        int can_device_index {0};

        std::vector<driver::MotorDriver::Config> motors;

        int control_period_ms {5};
        int bus_warmup_ms {800};

        /// 安全参数（肢体级）
        /// 可以从 YAML 读取，也可以用默认值
        safety::LimbSafetyConfig safety_config;
    };

    explicit LimbController(const Config& config);
    ~LimbController();

    LimbController(const LimbController&)            = delete;
    LimbController& operator=(const LimbController&) = delete;

    // ------------------------------------------------------------------
    // 生命周期
    // ------------------------------------------------------------------

    bool init();
    void shutdown();
    bool isInitialized() const { return initialized_.load(); }

    // ------------------------------------------------------------------
    // 组级操作
    // ------------------------------------------------------------------

    bool pingAll();
    bool clearFaultAll();
    bool configIpModeAll(int period_ms = 5);
    bool enableAll();
    bool disableAll();

    // ------------------------------------------------------------------
    // 状态读取
    // ------------------------------------------------------------------

    bool readAllPositions(std::vector<double>& positions);
    bool anyFault() const;
    void printDiagnostics();

    // ------------------------------------------------------------------
    // 组运动
    // ------------------------------------------------------------------

    bool holdCurrentPositionAll(int hold_ms);
    bool moveAll(const std::vector<double>& target_positions, int move_ms);
    bool moveByOffsetAll(const std::vector<double>& offsets, int move_ms);

    // ------------------------------------------------------------------
    // 急停接口（新增）
    // ------------------------------------------------------------------

    /**
     * @brief 触发急停
     *
     * 急停后所有运动命令会被拒绝
     * 并且立即失能所有电机
     */
    void emergencyStop(const std::string& reason = "manual");

    /**
     * @brief 是否处于急停状态
     */
    bool isEmergencyStopped() const;

    /**
     * @brief 重置急停状态
     *
     * 重置后需要重新 clearFault + enable 才能恢复运动
     */
    void resetEmergencyStop();

    // ------------------------------------------------------------------
    // 基本信息
    // ------------------------------------------------------------------

    const std::string& getName() const { return config_.limb_name; }
    std::size_t size() const { return drivers_.size(); }
    driver::MotorDriver* getMotor(std::size_t index);
    const Config& getConfig() const { return config_; }

private:

    /**
     * @brief 带安全检查的位置命令发送
     *
     * 和原来 sendAllPositions 的区别：
     *   先做安全检查，不安全就拒绝发送
     */
    bool safeSendAllPositions(const std::vector<double>& positions);

    bool checkVectorSize(const std::vector<double>& vec,
                         const std::string& name) const;

    std::vector<double> clampToLimits(
        const std::vector<double>& targets) const;

    /**
     * @brief 从 MotorDriver::Config 自动构造 SafetyChecker
     *
     * 这样安全层的限位和驱动层的限位是同一套数据
     */
    void buildSafetyChecker();

private:
    Config config_;

    bringup::CanBringup bringup_;
    std::unique_ptr<hal::CanBus> bus_;
    std::vector<std::unique_ptr<driver::MotorDriver>> drivers_;

    /// 安全检查器（init 时创建）
    std::unique_ptr<safety::SafetyChecker> safety_checker_;

    std::atomic<bool> initialized_ {false};

    /// 当前所有关节的命令位置（用于跟踪误差检查）
    std::vector<double> last_cmd_positions_;
};

} // namespace limb
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONTROLLER_HPP
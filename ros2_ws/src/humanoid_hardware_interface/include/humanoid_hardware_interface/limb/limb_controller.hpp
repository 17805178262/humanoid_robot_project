/**
 * @file    limb_controller.hpp
 * @brief   肢体级控制器（头文件）
 * @details 把一组电机（如右臂7个关节）封装成一个正式模块
 *
 * 设计目标：
 *   1. 把测试程序里的“流程代码”抽象成正式类
 *   2. 形成可复用接口，后续左臂/身体直接复用
 *   3. 上层不再关心每个电机的细节，只关心整条肢体
 *
 * 典型使用：
 *   LimbController right_arm(cfg);
 *   right_arm.init();
 *   right_arm.pingAll();
 *   right_arm.clearFaultAll();
 *   right_arm.configIpModeAll(5);
 *   right_arm.enableAll();
 *   right_arm.holdCurrentPositionAll(1000);
 *   right_arm.moveByOffsetAll(offsets, 2000);
 *   right_arm.disableAll();
 *   right_arm.shutdown();
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONTROLLER_HPP
#define HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONTROLLER_HPP

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"
#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/driver/motor_driver.hpp"

#include <string>
#include <vector>
#include <memory>
#include <atomic>

namespace humanoid_hardware_interface {
namespace limb {

/**
 * @brief 肢体控制器
 *
 * 一个实例对应一条肢体，例如：
 *   - 右臂
 *   - 左臂
 *   - 身体
 *
 * 这个类内部拥有：
 *   - 一路 CanBus
 *   - 多个 MotorDriver
 *   - 一份 Bringup 配置
 */
class LimbController
{
public:

    /**
     * @brief 肢体配置
     *
     * 这个配置描述“这一条肢体”的全部信息
     */
    struct Config
    {
        /// 肢体名称，例如 "right_arm"
        std::string limb_name;

        /// CAN bringup 配置
        bringup::CanInterfaceConfig can_config;

        /// CanBus 用的 device_index
        /// 例如 can3 对应 3
        int can_device_index {0};

        /// 电机驱动配置列表
        /// 一个配置对应一个 MotorDriver
        std::vector<driver::MotorDriver::Config> motors;

        /// 控制周期（毫秒）
        /// moveAll()/holdCurrentPositionAll() 的发送周期
        int control_period_ms {5};

        /// 总线打开后的稳定等待时间
        int bus_warmup_ms {800};
    };

    /**
     * @brief 构造函数
     * @param config 肢体配置
     *
     * 注意：构造函数不做真实硬件操作
     *       真正初始化在 init() 中完成
     */
    explicit LimbController(const Config& config);

    /**
     * @brief 析构函数
     *
     * 如果用户忘了手动 shutdown()，
     * 析构时会自动做安全关闭。
     */
    ~LimbController();

    LimbController(const LimbController&) = delete;
    LimbController& operator=(const LimbController&) = delete;

    // ------------------------------------------------------------------
    // 生命周期
    // ------------------------------------------------------------------

    /**
     * @brief 初始化整条肢体
     *
     * 内部做的事：
     *   1. Bringup CAN 接口
     *   2. 创建 CanBus
     *   3. 创建所有 MotorDriver
     *   4. 注册回调分发
     *   5. 打开总线
     *
     * @return true 成功 / false 失败
     */
    bool init();

    /**
     * @brief 安全关闭整条肢体
     *
     * 内部做的事：
     *   1. 失能所有电机
     *   2. 关闭总线
     *   3. 释放资源
     */
    void shutdown();

    /**
     * @brief 是否已经初始化成功
     */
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

    /**
     * @brief 读取所有电机当前位置
     * @param positions 输出：每个电机当前位置（弧度）
     * @return true 全部成功 / false 任一失败
     */
    bool readAllPositions(std::vector<double>& positions);

    /**
     * @brief 是否任一电机处于 FAULT
     */
    bool anyFault() const;

    /**
     * @brief 打印所有电机的详细诊断信息
     *
     * 每个电机打印：
     *   - status_word
     *   - error_code
     *   - operate_mode
     *   - position
     *   - torque
     *   - driver_status
     */
    void printDiagnostics();

    // ------------------------------------------------------------------
    // 组运动
    // ------------------------------------------------------------------

    /**
     * @brief 保持所有电机当前位置一段时间
     * @param hold_ms 持续时间（毫秒）
     * @return true 成功 / false 中途 fault 或发送失败
     *
     * 用途：
     *   1. enable 后立即喂当前位置，避免 IP 模式空等
     *   2. 运动前让所有电机进入稳定状态
     */
    bool holdCurrentPositionAll(int hold_ms);

    /**
     * @brief 所有电机从当前位姿插值运动到指定目标
     * @param target_positions 目标位置列表（弧度）
     * @param move_ms          插值总时长（毫秒）
     * @return true 成功 / false 中途故障
     *
     * 注意：
     *   - target_positions 长度必须和电机数一致
     *   - 使用线性插值，避免目标突变
     */
    bool moveAll(const std::vector<double>& target_positions,
                 int move_ms);

    /**
     * @brief 所有电机相对当前位置按偏移量运动
     * @param offsets 每个电机的偏移量（弧度）
     * @param move_ms 插值总时长（毫秒）
     * @return true 成功 / false 中途故障
     *
     * 内部会自动：
     *   1. 读取当前位置
     *   2. 计算目标位置 = 当前 + offset
     *   3. 自动夹紧到软限位范围
     *   4. 调用 moveAll()
     */
    bool moveByOffsetAll(const std::vector<double>& offsets,
                         int move_ms);

    // ------------------------------------------------------------------
    // 基本信息
    // ------------------------------------------------------------------

    const std::string& getName() const { return config_.limb_name; }

    std::size_t size() const { return drivers_.size(); }

    driver::MotorDriver* getMotor(std::size_t index);

    const Config& getConfig() const { return config_; }

private:

    /**
     * @brief 给所有电机发送一组位置命令
     * @param positions 每个电机的位置目标
     * @return true 全部发送成功 / false 任一发送失败
     */
    bool sendAllPositions(const std::vector<double>& positions);

    /**
     * @brief 检查目标数组长度是否正确
     */
    bool checkVectorSize(const std::vector<double>& vec,
                         const std::string& name) const;

    /**
     * @brief 把目标位置夹紧到每个电机自己的软限位内
     */
    std::vector<double> clampToLimits(
        const std::vector<double>& targets) const;

private:
    Config config_;

    bringup::CanBringup bringup_;

    std::unique_ptr<hal::CanBus> bus_;

    std::vector<std::unique_ptr<driver::MotorDriver>> drivers_;

    std::atomic<bool> initialized_ {false};
};

} // namespace limb
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_LIMB_LIMB_CONTROLLER_HPP
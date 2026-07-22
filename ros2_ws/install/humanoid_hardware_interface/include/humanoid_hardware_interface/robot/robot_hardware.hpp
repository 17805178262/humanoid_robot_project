/**
 * @file    robot_hardware.hpp
 * @brief   整机硬件管理类（头文件）
 * @details 把多个 LimbController 组织成一个整机入口
 *
 * 职责：
 *   1. 加载 robot.yaml，知道有几条 limb
 *   2. 为每条 enabled 的 limb 创建 LimbController
 *   3. 提供整机级的 init / shutdown / enable / disable
 *   4. 提供按 limb 名字访问的接口
 *   5. 提供整机诊断
 *
 * 使用示例：
 *   RobotHardware robot;
 *   robot.loadConfig("config/robot.yaml");
 *   robot.initAll();
 *   robot.pingAll();
 *   robot.clearFaultAll();
 *   robot.configIpModeAll();
 *   robot.enableAll();
 *   robot.holdAll(1000);
 *   robot.shutdownAll();
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_ROBOT_ROBOT_HARDWARE_HPP
#define HUMANOID_HARDWARE_INTERFACE_ROBOT_ROBOT_HARDWARE_HPP

#include "humanoid_hardware_interface/limb/limb_controller.hpp"

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <atomic>
#include <mutex>

namespace humanoid_hardware_interface {
namespace robot {

/**
 * @brief 整机硬件管理类
 *
 * 一个实例 = 一台完整的机器人硬件
 */
class RobotHardware
{
public:
    /**
     * @brief 单条肢体的入口信息
     *
     * 从 robot.yaml 加载出来的
     */
    struct LimbEntry
    {
        std::string name;            // 肢体名称，如 "right_arm"
        bool enabled {false};        // 是否启用
        std::string config_file;     // 配置文件路径（相对或绝对）

        // 运行时创建的 LimbController（enabled 时才有值）
        std::unique_ptr<limb::LimbController> controller;
    };

    RobotHardware();
    ~RobotHardware();

    RobotHardware(const RobotHardware&)            = delete;
    RobotHardware& operator=(const RobotHardware&) = delete;

    // ------------------------------------------------------------------
    // 配置加载
    // ------------------------------------------------------------------

    /**
     * @brief 从 robot.yaml 加载整机配置
     *
     * @param robot_yaml_path robot.yaml 的路径
     * @return true 成功 / false 失败
     *
     * 这一步只加载配置，不做硬件初始化
     */
    bool loadConfig(const std::string& robot_yaml_path);

    // ------------------------------------------------------------------
    // 整机生命周期
    // ------------------------------------------------------------------

    /**
     * @brief 初始化所有已启用的 limb
     *
     * 对每条 enabled 的 limb 调用：
     *   LimbController::init()
     *
     * @return true 全部成功 / false 任一失败
     */
    bool initAll();

    /**
     * @brief 安全关闭所有 limb
     *
     * 对每条已初始化的 limb 调用：
     *   LimbController::shutdown()
     */
    void shutdownAll();

    // ------------------------------------------------------------------
    // 整机组级操作
    // ------------------------------------------------------------------

    /**
     * @brief 对所有已启用的 limb 执行 pingAll()
     * @return true 全部成功
     */
    bool pingAll();

    /**
     * @brief 对所有已启用的 limb 执行 clearFaultAll()
     * @return true 全部成功
     */
    bool clearFaultAll();

    /**
     * @brief 对所有已启用的 limb 执行 configIpModeAll()
     * @param period_ms 控制周期
     * @return true 全部成功
     */
    bool configIpModeAll(int period_ms = 5);

    /**
     * @brief 对所有已启用的 limb 执行 enableAll()
     * @return true 全部成功
     */
    bool enableAll();

    /**
     * @brief 对所有已启用的 limb 执行 disableAll()
     * @return true 全部成功
     */
    bool disableAll();

    /**
     * @brief 对所有已启用的 limb 执行 holdCurrentPositionAll()
     * @param hold_ms 持续时间
     * @return true 全部成功
     */
    bool holdAll(int hold_ms);

    /**
     * @brief 打印所有 limb 的诊断信息
     */
    void printDiagnosticsAll();

    /**
     * @brief 检查是否有任何 limb 中的任何电机处于 FAULT
     */
    bool anyFault() const;

    // ------------------------------------------------------------------
    // 按名字访问某条 limb
    // ------------------------------------------------------------------

    /**
     * @brief 获取某条 limb 的控制器指针
     *
     * @param limb_name 肢体名称，如 "right_arm"
     * @return 指针，如果不存在或未启用返回 nullptr
     *
     * 使用示例：
     *   auto* arm = robot.getLimb("right_arm");
     *   if (arm) {
     *       arm->moveByOffsetAll(offsets, 2000);
     *   }
     */
    limb::LimbController* getLimb(const std::string& limb_name);

    /**
     * @brief 获取所有已启用的 limb 名字列表
     */
    std::vector<std::string> getEnabledLimbNames() const;

    /**
     * @brief 获取机器人名称
     */
    const std::string& getRobotName() const { return robot_name_; }

    /**
     * @brief 获取已启用的 limb 数量
     */
    std::size_t getEnabledLimbCount() const;


    /**
     * @brief 每个控制周期检查整机健康状态
     *
     * 内部检查顺序：
     *   1. 通信超时
     *   2. 反馈安全（速度/力矩/误差/error_code）
     *   3. 驱动故障 / 局部急停
     *
     * 如果发现问题，自动触发 emergencyStopAll()
     *
     * @return true 健康
     * @return false 不健康（已触发急停）
     */
    bool checkHealthAndTriggerIfFault();


    /**
     * @brief 触发全局急停
     *
     * 级联调用所有 limb 的 emergencyStop()
     * 所有电机立即失能
     *
     * @param reason 急停原因
     */
    void emergencyStopAll(const std::string& reason);


    /**
     * @brief 是否处于全局急停状态
     */
    bool isEmergencyStopped() const;


    /**
     * @brief 复位全局急停
     *
     * 需要人工确认后调用
     * 复位后仍需重新 enableAll() 才能恢复运动
     */
    bool resetEmergencyStop();


    /**
     * @brief 获取最近一次全局急停原因
     */
    std::string getLastEmergencyReason() const;

    /**
     * @brief 获取全局急停累计次数
     */
    uint64_t getEmergencyStopCount() const;


        /**
     * @brief 获取最近一次故障所在的 limb 名
     */
    std::string getLastFaultLimb() const;

    /**
     * @brief 获取最近一次故障所在的关节名
     */
    std::string getLastFaultJoint() const;

    /**
     * @brief 获取最近一次故障原因
     */
    std::string getLastFaultReason() const;

private:
    std::string robot_name_;

    // 按加载顺序保存所有 limb 条目
    std::vector<LimbEntry> limb_entries_;

    // 按名字索引（指向 limb_entries_ 里的元素）
    std::unordered_map<std::string, std::size_t> name_to_index_;

    bool config_loaded_ {false};


    // 全局急停状态
    std::atomic<bool> global_e_stop_ {false};

    /// 最近一次全局急停原因
    mutable std::mutex emergency_info_mtx_;
    std::string last_emergency_reason_;

    /// 全局急停累计次数
    std::atomic<uint64_t> emergency_stop_count_ {0};

    /// 最近一次故障来源信息（整机级）
    /// 和 emergency_info_mtx_ 共用同一把锁
    std::string last_fault_limb_;
    std::string last_fault_joint_;
    std::string last_fault_reason_;
};

} // namespace robot
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_ROBOT_ROBOT_HARDWARE_HPP
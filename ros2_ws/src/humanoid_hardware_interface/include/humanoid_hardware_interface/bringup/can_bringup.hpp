/**
 * @file    can_bringup.hpp
 * @brief   CAN接口系统级准备模块（头文件）
 * @details 负责在程序启动阶段把 CAN 硬件环境准备好
 *          包括：
 *            1. 检查 /dev/canX 设备别名是否存在
 *            2. 清理残留的 slcand 进程
 *            3. 启动 slcand 把 tty 设备转为 socketCAN 接口
 *            4. 执行 ip link set canX up
 *            5. 验证接口状态
 *
 * 设计原则：
 *   - 这个模块只在系统初始化阶段调用一次
 *   - 它不参与实时通信
 *   - 它和 CanBus 是平级关系，不是上下级
 *   - CanBus 假设接口已经 ready
 *   - CanBringup 负责让接口变成 ready
 *
 * 调用关系：
 *   RobotHardware::init()
 *       ├── CanBringup::prepare("can3")   ← 先准备环境
 *       └── CanBus::open()                ← 再打开通信
 *
 * 权限说明：
 *   slcand 和 ip link set 需要 root 权限
 *   所以运行这个模块的程序需要 sudo
 *   或者给对应命令配置 sudoers 免密
 */

#ifndef HUMANOID_HARDWARE_INTERFACE_BRINGUP_CAN_BRINGUP_HPP
#define HUMANOID_HARDWARE_INTERFACE_BRINGUP_CAN_BRINGUP_HPP

#include <string>
#include <vector>

namespace humanoid_hardware_interface {
namespace bringup {

/**
 * @brief 单路 CAN 接口的配置
 *
 * 描述一路 CAN 从 tty 设备到 socketCAN 接口的完整信息
 */
struct CanInterfaceConfig
{
    /// tty 设备路径（udev 绑定的别名）
    /// 例如 "/dev/can3"
    std::string tty_device;

    /// socketCAN 接口名
    /// 例如 "can3"
    std::string interface_name;

    /// CAN 波特率（slcand 参数）
    /// 1000000 = 1Mbps
    int bitrate {1000000};

    /// 调试用名称
    /// 例如 "right_arm"
    std::string description;
};

/**
 * @brief CAN 接口系统级准备结果
 */
struct BringupResult
{
    bool success {false};          // 是否成功
    std::string message;          // 描述信息（成功或失败原因）
};

/**
 * @brief CAN 接口系统级准备类
 *
 * 用 class 是因为它有行为（prepare/cleanup）
 * 并且需要管理内部状态（哪些接口已准备好）
 *
 * 使用示例（单路）：
 *   CanBringup bringup;
 *   CanInterfaceConfig cfg;
 *   cfg.tty_device = "/dev/can3";
 *   cfg.interface_name = "can3";
 *   cfg.description = "right_arm";
 *   auto result = bringup.prepare(cfg);
 *
 * 使用示例（多路）：
 *   CanBringup bringup;
 *   bringup.prepareAll({body_cfg, right_arm_cfg, left_arm_cfg});
 */
class CanBringup
{
public:
    CanBringup()  = default;
    ~CanBringup() = default;

    // 禁止拷贝
    CanBringup(const CanBringup&)            = delete;
    CanBringup& operator=(const CanBringup&) = delete;

    /**
     * @brief 准备单路 CAN 接口
     *
     * @param config 接口配置
     * @return 准备结果
     *
     * 内部流程：
     *   1. 检查 tty_device 是否存在
     *   2. 清理可能残留的 slcand 进程
     *   3. 启动 slcand
     *   4. 等待接口出现
     *   5. ip link set up
     *   6. 验证接口状态
     */
    BringupResult prepare(const CanInterfaceConfig& config);

    /**
     * @brief 准备多路 CAN 接口
     *
     * @param configs 所有接口的配置列表
     * @return 每路的准备结果
     *
     * 如果某一路失败，后续的仍然会尝试（不会中断）
     * 调用者可以检查每个结果来判断哪路成功、哪路失败
     */
    std::vector<BringupResult> prepareAll(
        const std::vector<CanInterfaceConfig>& configs);

    /**
     * @brief 关闭单路 CAN 接口
     *
     * @param config 接口配置
     * @return 关闭结果
     *
     * 内部流程：
     *   1. ip link set canX down
     *   2. 杀掉对应的 slcand 进程
     */
    BringupResult shutdown(const CanInterfaceConfig& config);

    /**
     * @brief 关闭所有 CAN 接口
     *
     * @param configs 所有接口的配置列表
     * @return 每路的关闭结果
     */
    std::vector<BringupResult> shutdownAll(
        const std::vector<CanInterfaceConfig>& configs);

    /**
     * @brief 检查某路 CAN 接口是否已经 UP
     *
     * @param interface_name socketCAN 接口名（如 "can3"）
     * @return true 接口存在且 UP / false 不存在或 DOWN
     */
    static bool isInterfaceUp(const std::string& interface_name);

private:

    /**
     * @brief 执行系统命令
     *
     * @param cmd 要执行的命令字符串
     * @return 命令的退出码（0=成功）
     */
    static int execCommand(const std::string& cmd);

    /**
     * @brief 检查文件/设备是否存在
     *
     * @param path 文件路径
     * @return true 存在 / false 不存在
     */
    static bool fileExists(const std::string& path);

    /**
     * @brief 检查 socketCAN 接口是否存在（不管 UP/DOWN）
     *
     * @param interface_name 接口名
     * @return true 存在 / false 不存在
     */
    static bool interfaceExists(const std::string& interface_name);

    /**
     * @brief 将波特率转为 slcand 的 -s 参数
     *
     * slcand 用数字代号表示波特率：
     *   s0 = 10k,   s1 = 20k,   s2 = 50k
     *   s3 = 100k,  s4 = 125k,  s5 = 250k
     *   s6 = 500k,  s7 = 800k,  s8 = 1M
     *
     * @param bitrate 波特率（如 1000000）
     * @return slcand 的 -s 参数值（如 "8"）
     */
    static std::string bitrateToSlcandParam(int bitrate);
};

} // namespace bringup
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_BRINGUP_CAN_BRINGUP_HPP
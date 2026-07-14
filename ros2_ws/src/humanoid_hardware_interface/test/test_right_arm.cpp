/**
 * @file    test_right_arm.cpp
 * @brief   右臂 7 电机组控制测试（第二版：时序优化 + 故障诊断）
 * @details 改进点：
 *            1. 所有电机 enable 后立即进入 hold current position
 *            2. 运动采用线性插值，不再做目标阶跃
 *            3. 位移从 0.03 rad 降到 0.01 rad
 *            4. 每隔 100ms 主动读取状态/错误/位置/力矩
 *            5. 一旦任一电机 fault，立即停止并打印诊断信息
 *
 * ⚠️ 注意：
 *   这个测试会让 7 个电机真实运动！
 *   但动作非常小、非常慢，适合第二阶段组控验证
 *
 * 用法：
 *   sudo ./test_right_arm
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <csignal>
#include <memory>

#include "humanoid_hardware_interface/bringup/can_bringup.hpp"
#include "humanoid_hardware_interface/hal/can_bus.hpp"
#include "humanoid_hardware_interface/driver/motor_driver.hpp"

// --------------------------------------------------------------------------
// Ctrl+C 安全退出
// --------------------------------------------------------------------------
static volatile std::sig_atomic_t g_running = 1;

void signalHandler(int signum)
{
    (void)signum;
    g_running = 0;
    std::cout << "\n收到退出信号，准备安全失能并退出..." << std::endl;
}

void printLine(const std::string& title)
{
    std::cout << "\n======== " << title << " ========" << std::endl;
}

// --------------------------------------------------------------------------
// 右臂 7 个电机配置
// 你已确认减速比全部是 101
// --------------------------------------------------------------------------
struct JointDef
{
    int         node_id;
    int         reduction_ratio;
    double      direction;
    std::string name;
    double      pos_limit_min;
    double      pos_limit_max;
};

static const std::vector<JointDef> RIGHT_ARM_JOINTS = {
    {1, 101, 1.0, "right_shoulder_pitch", -0.3, 0.3},
    {2, 101, 1.0, "right_shoulder_roll",  -0.3, 0.3},
    {3, 101, 1.0, "right_shoulder_yaw",   -0.3, 0.3},
    {4, 101, 1.0, "right_elbow",          -0.3, 0.3},
    {5, 101, 1.0, "right_wrist_yaw",      -0.3, 0.3},
    {6, 101, 1.0, "right_wrist_pitch",    -0.3, 0.3},
    {7, 101, 1.0, "right_wrist_roll",     -0.3, 0.3},
};

// 第二版进一步减小测试位移：0.01 rad ≈ 0.57°
static const double MOTION_OFFSET = 0.01;

// 保持时间 / 插值时间
static const int HOLD_MS   = 1000;
static const int MOVE_MS   = 2000;
static const int CTRL_DT_MS = 5;

// --------------------------------------------------------------------------
// 辅助函数：安全失能所有电机
// --------------------------------------------------------------------------
void safeDisableAll(
    std::vector<std::unique_ptr<humanoid_hardware_interface::driver::MotorDriver>>& drivers)
{
    std::cout << "\n[安全失能] 正在失能所有电机..." << std::endl;
    for (auto& d : drivers) {
        if (d->isEnabled()) {
            d->disable();
        }
    }
    std::cout << "[安全失能] 完成" << std::endl;
}

// --------------------------------------------------------------------------
// 辅助函数：打印单个电机的详细诊断信息
// --------------------------------------------------------------------------
void printMotorDiag(humanoid_hardware_interface::driver::MotorDriver& driver)
{
    using namespace humanoid_hardware_interface;

    uint16_t sw = 0;
    uint16_t err = 0;
    int8_t mode = 0;
    double pos = 0.0;
    int16_t tau = 0;

    bool ok_sw   = driver.readStatusWord(sw);
    bool ok_err  = driver.readErrorCode(err);
    bool ok_mode = driver.readOperateMode(mode);
    bool ok_pos  = driver.readActualPosition(pos);
    bool ok_tau  = driver.readActualTorque(tau);

    std::cout << "    [" << driver.getName() << "] "
              << "status=";
    if (ok_sw) {
        std::cout << "0x" << std::hex << sw << std::dec;
    } else {
        std::cout << "READ_FAIL";
    }

    std::cout << " err=";
    if (ok_err) {
        std::cout << "0x" << std::hex << err << std::dec;
    } else {
        std::cout << "READ_FAIL";
    }

    std::cout << " mode=";
    if (ok_mode) {
        std::cout << static_cast<int>(mode);
    } else {
        std::cout << "READ_FAIL";
    }

    std::cout << " pos=";
    if (ok_pos) {
        std::cout << std::fixed << std::setprecision(6)
                  << pos << "rad";
    } else {
        std::cout << "READ_FAIL";
    }

    std::cout << " tau=";
    if (ok_tau) {
        std::cout << tau;
    } else {
        std::cout << "READ_FAIL";
    }

    std::cout << " driver_status="
              << humanoid_hardware_interface::driver::motorStatusToString(
                     driver.getStatus())
              << std::endl;
}

// --------------------------------------------------------------------------
// 辅助函数：检查是否有电机 fault
// 如果有，打印诊断并返回 true
// --------------------------------------------------------------------------
bool checkAnyFault(
    std::vector<std::unique_ptr<humanoid_hardware_interface::driver::MotorDriver>>& drivers)
{
    bool any_fault = false;

    for (auto& d : drivers) {
        if (d->getStatus() == humanoid_hardware_interface::driver::MotorStatus::FAULT) {
            any_fault = true;
        }
    }

    if (any_fault) {
        std::cout << "\n[故障诊断] 检测到至少一个电机进入 FAULT：" << std::endl;
        for (auto& d : drivers) {
            printMotorDiag(*d);
        }
    }

    return any_fault;
}

// --------------------------------------------------------------------------
// main
// --------------------------------------------------------------------------
int main()
{
    std::signal(SIGINT, signalHandler);

    printLine("右臂 7 电机组控制测试（第二版）");
    std::cout << "  总线: can3" << std::endl;
    std::cout << "  电机: node 1~7" << std::endl;
    std::cout << "  运动幅度: " << MOTION_OFFSET << " rad ≈ "
              << std::fixed << std::setprecision(2)
              << (MOTION_OFFSET * 57.2958) << "°" << std::endl;
    std::cout << "  插值时间: " << MOVE_MS << " ms" << std::endl;
    std::cout << "  控制周期: " << CTRL_DT_MS << " ms" << std::endl;
    std::cout << "  ⚠️ 本测试会让 7 个电机真实运动" << std::endl;

    std::cout << "\n确认继续？输入 y 继续，其它键退出: ";
    std::string input;
    std::cin >> input;
    if (!(input == "y" || input == "Y")) {
        std::cout << "已取消。" << std::endl;
        return 0;
    }

    namespace bu = humanoid_hardware_interface::bringup;
    namespace dr = humanoid_hardware_interface::driver;

    const int MOTOR_COUNT = static_cast<int>(RIGHT_ARM_JOINTS.size());

    // ======================================================================
    // 步骤1：Bringup
    // ======================================================================
    printLine("步骤1: Bringup can3");

    bu::CanInterfaceConfig can_cfg;
    can_cfg.tty_device     = "/dev/can3";
    can_cfg.interface_name = "can3";
    can_cfg.bitrate        = 1000000;
    can_cfg.description    = "right_arm";

    bu::CanBringup bringup;
    auto br = bringup.prepare(can_cfg);
    if (!br.success) {
        std::cerr << "Bringup 失败: " << br.message << std::endl;
        return -1;
    }

    // ======================================================================
    // 步骤2：打开总线
    // ======================================================================
    printLine("步骤2: 打开 CanBus");

    humanoid_hardware_interface::hal::CanBus::Config bus_cfg;
    bus_cfg.device_index = 3;
    bus_cfg.baudrate     = 1000;
    bus_cfg.name         = "right_arm";

    humanoid_hardware_interface::hal::CanBus bus(bus_cfg);

    // ======================================================================
    // 步骤3：创建 7 个 MotorDriver
    // ======================================================================
    printLine("步骤3: 创建 7 个 MotorDriver");

    std::vector<std::unique_ptr<dr::MotorDriver>> drivers;
    drivers.reserve(MOTOR_COUNT);

    for (const auto& jd : RIGHT_ARM_JOINTS) {
        dr::MotorDriver::Config mcfg;
        mcfg.node_id         = static_cast<uint8_t>(jd.node_id);
        mcfg.reduction_ratio = jd.reduction_ratio;
        mcfg.direction       = jd.direction;
        mcfg.name            = jd.name;
        mcfg.pos_limit_min   = jd.pos_limit_min;
        mcfg.pos_limit_max   = jd.pos_limit_max;
        mcfg.sdo_timeout_ms  = 1000;
        mcfg.sdo_interval_ms = 30;

        drivers.push_back(std::make_unique<dr::MotorDriver>(mcfg, bus));
    }

    // 回调分发
    bus.setRecvCb([&drivers](
        const humanoid_hardware_interface::hal::CanFrame& frame)
    {
        for (auto& d : drivers) {
            d->onFrame(frame);
        }
    });

    if (!bus.open()) {
        std::cerr << "CanBus 打开失败" << std::endl;
        return -1;
    }

    std::cout << "CanBus 打开成功，等待总线稳定..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(800));

    // ======================================================================
    // 步骤4：依次 Ping
    // ======================================================================
    printLine("步骤4: Ping 所有电机");

    for (auto& d : drivers) {
        if (!d->ping()) {
            std::cerr << "Ping 失败: " << d->getName() << std::endl;
            bus.close();
            return -1;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    std::cout << "所有电机在线 ✅" << std::endl;

    // ======================================================================
    // 步骤5：依次清错、配置 IP 模式
    // 注意：此阶段还不使能
    // ======================================================================
    printLine("步骤5: 清错 + 配置 IP 模式");

    for (auto& d : drivers) {
        std::cout << "\n  --- " << d->getName() << " ---" << std::endl;

        if (!d->clearFault()) {
            std::cerr << "clearFault 失败: " << d->getName() << std::endl;
            bus.close();
            return -1;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        if (!d->configIpMode(5)) {
            std::cerr << "configIpMode 失败: " << d->getName() << std::endl;
            bus.close();
            return -1;
        }
    }

    std::cout << "\n所有电机 IP 模式配置完成 ✅" << std::endl;

    // ======================================================================
    // 步骤6：读取起始位置
    // ======================================================================
    printLine("步骤6: 读取起始位置");

    std::vector<double> start_pos(MOTOR_COUNT, 0.0);

    for (int i = 0; i < MOTOR_COUNT; ++i) {
        if (!drivers[i]->readActualPosition(start_pos[i])) {
            std::cerr << "读取起始位置失败: "
                      << drivers[i]->getName() << std::endl;
            bus.close();
            return -1;
        }
    }

    for (int i = 0; i < MOTOR_COUNT; ++i) {
        std::cout << "  " << std::left << std::setw(24)
                  << drivers[i]->getName()
                  << "= " << std::fixed << std::setprecision(6)
                  << start_pos[i] << " rad" << std::endl;
    }

    // 计算目标位置
    std::vector<double> target_pos(MOTOR_COUNT, 0.0);
    for (int i = 0; i < MOTOR_COUNT; ++i) {
        target_pos[i] = std::clamp(
            start_pos[i] + MOTION_OFFSET,
            RIGHT_ARM_JOINTS[i].pos_limit_min,
            RIGHT_ARM_JOINTS[i].pos_limit_max);
    }

    // ======================================================================
    // 步骤7：依次使能所有电机
    // 注意：现在马上就会进入 hold current position，不再空等
    // ======================================================================
    printLine("步骤7: 使能所有电机");

    for (auto& d : drivers) {
        if (!d->enable()) {
            std::cerr << "enable 失败: " << d->getName() << std::endl;
            safeDisableAll(drivers);
            bus.close();
            return -1;
        }
        std::cout << "  " << d->getName() << " ENABLED" << std::endl;
    }

    // 使能完成后立刻检查状态
    std::cout << "\n  使能后状态检查：" << std::endl;
    for (auto& d : drivers) {
        printMotorDiag(*d);
    }

    // ======================================================================
    // 步骤8：立刻进入 hold current position（非常关键）
    // 避免 IP 模式使能后空等导致 fault
    // ======================================================================
    printLine("步骤8: Hold current position 1秒");

    for (int t = 0; t < HOLD_MS && g_running; t += CTRL_DT_MS) {
        for (int i = 0; i < MOTOR_COUNT; ++i) {
            drivers[i]->sendPosition(start_pos[i]);
        }

        if (t % 100 == 0) {
            if (checkAnyFault(drivers)) {
                safeDisableAll(drivers);
                bus.close();
                return -1;
            }
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(CTRL_DT_MS));
    }

    // 再确认一次
    std::cout << "\n确认开始 7 电机插值运动？输入 y 继续: ";
    std::cin >> input;
    if (!(input == "y" || input == "Y")) {
        std::cout << "已取消。" << std::endl;
        safeDisableAll(drivers);
        bus.close();
        return 0;
    }

    // ======================================================================
    // 步骤9：线性插值到目标位置（2秒）
    // ======================================================================
    printLine("步骤9: 插值到目标位置");

    for (int t = 0; t <= MOVE_MS && g_running; t += CTRL_DT_MS) {
        const double alpha = static_cast<double>(t) /
                             static_cast<double>(MOVE_MS);

        for (int i = 0; i < MOTOR_COUNT; ++i) {
            const double cmd =
                start_pos[i] + alpha * (target_pos[i] - start_pos[i]);
            drivers[i]->sendPosition(cmd);
        }

        if (t % 100 == 0) {
            if (checkAnyFault(drivers)) {
                safeDisableAll(drivers);
                bus.close();
                return -1;
            }
        }

        if (t % 500 == 0) {
            std::cout << "\n  t=" << t << " ms" << std::endl;
            for (int i = 0; i < MOTOR_COUNT; ++i) {
                double pos = 0.0;
                drivers[i]->readActualPosition(pos);
                std::cout << "    " << std::left << std::setw(24)
                          << drivers[i]->getName()
                          << "= " << pos << " rad" << std::endl;
            }
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(CTRL_DT_MS));
    }

    // ======================================================================
    // 步骤10：保持目标位置
    // ======================================================================
    printLine("步骤10: 保持目标位置 1秒");

    for (int t = 0; t < HOLD_MS && g_running; t += CTRL_DT_MS) {
        for (int i = 0; i < MOTOR_COUNT; ++i) {
            drivers[i]->sendPosition(target_pos[i]);
        }

        if (t % 100 == 0) {
            if (checkAnyFault(drivers)) {
                safeDisableAll(drivers);
                bus.close();
                return -1;
            }
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(CTRL_DT_MS));
    }

    // ======================================================================
    // 步骤11：线性插值回起始位置（2秒）
    // ======================================================================
    printLine("步骤11: 插值回起始位置");

    for (int t = 0; t <= MOVE_MS && g_running; t += CTRL_DT_MS) {
        const double alpha = static_cast<double>(t) /
                             static_cast<double>(MOVE_MS);

        for (int i = 0; i < MOTOR_COUNT; ++i) {
            const double cmd =
                target_pos[i] + alpha * (start_pos[i] - target_pos[i]);
            drivers[i]->sendPosition(cmd);
        }

        if (t % 100 == 0) {
            if (checkAnyFault(drivers)) {
                safeDisableAll(drivers);
                bus.close();
                return -1;
            }
        }

        if (t % 500 == 0) {
            std::cout << "\n  t=" << t << " ms" << std::endl;
            for (int i = 0; i < MOTOR_COUNT; ++i) {
                double pos = 0.0;
                drivers[i]->readActualPosition(pos);
                std::cout << "    " << std::left << std::setw(24)
                          << drivers[i]->getName()
                          << "= " << pos << " rad" << std::endl;
            }
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(CTRL_DT_MS));
    }

    // ======================================================================
    // 步骤12：最终位置检查
    // ======================================================================
    printLine("步骤12: 最终位置检查");

    for (auto& d : drivers) {
        printMotorDiag(*d);
    }

    // ======================================================================
    // 步骤13：失能并关闭
    // ======================================================================
    printLine("步骤13: 失能并关闭");

    safeDisableAll(drivers);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    bus.close();

    std::cout << "\n  右臂 7 电机组控第二版测试完成" << std::endl;
    return 0;
}
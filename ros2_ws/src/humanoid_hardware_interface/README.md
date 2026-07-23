# humanoid_hardware_interface 模块说明

### 现在这个模块能直接跑，但是需要把can在机器上配置好不然控制器启动不了。

### 1. 模块定位


    humanoid_hardware_interface 是人形机器人的硬件抽象层。

    它是 ros2_control 的硬件插件，负责：
    - 把物理电机接入 ros2_control 框架
    - 对上提供标准的 state/command interface
    - 对下通过 CAN 总线驱动 CANopen 电机

    它不负责：
    - 高层控制算法（WBC / 步态 / 阻抗控制）
    - TF 发布（由 humanoid_description 负责）
    - 运动规划（由 MoveIt / humanoid_navigation 负责）
    - 任务逻辑（由 humanoid_behavior 负责）

### 2. 模块架构


    ros2_control 框架
        ↓
    HumanoidSystem（ros2_control 硬件接口插件）
        ├── read()    → TPDO 缓存非阻塞读取（预缓存指针）
        ├── write()   → LimbController 安全路径写命令（预分配 buffer）
        ├── /hardware_status    → 整机状态诊断（10Hz）
        └── /reset_emergency_stop → 急停复位 service
            ↓
    RobotHardware（整机硬件管理）
        ├── loadConfig(robot.yaml)
        ├── initAll / pingAll / enableAll / ...
        ├── checkHealthAndTriggerIfFault()
        └── emergencyStopAll / resetEmergencyStop
            ↓
    LimbController × N（肢体级控制器）
        ├── CanBringup（slcand + ip link up）
        ├── CanBus（CAN 总线收发）
        ├── MotorDriver × M（单电机驱动）
        │     ├── CanopenProtocol（协议层）
        │     ├── sendPosition / sendTorque
        │     └── getFeedback（TPDO 缓存）
        └── SafetyChecker（安全检查）

### 3. 目录结构

    humanoid_hardware_interface/
    ├── include/humanoid_hardware_interface/
    │   ├── bringup/
    │   │   └── can_bringup.hpp          # CAN 接口系统级准备
    │   ├── hal/
    │   │   ├── can_bus.hpp              # CAN 总线管理（厂商库封装）
    │   │   ├── can_frame.hpp            # CAN 帧数据结构
    │   │   └── harmonic/
    │   │       └── eu_harmonic.h        # 厂商 C 库头文件
    │   ├── protocol/
    │   │   ├── canopen_protocol.hpp     # CANopen 协议解析/构造
    │   │   ├── canopen_types.hpp        # CANopen 常量定义
    │   │   └── motor_feedback.hpp       # 电机反馈数据结构
    │   ├── driver/
    │   │   └── motor_driver.hpp         # 单电机驱动
    │   ├── safety/
    │   │   ├── safety_checker.hpp       # 安全检查器
    │   │   ├── safety_config.hpp        # 安全参数配置
    │   │   └── safety_types.hpp         # 安全事件枚举/结果结构
    │   ├── limb/
    │   │   ├── limb_controller.hpp      # 肢体级控制器
    │   │   └── limb_config_loader.hpp   # YAML 配置加载器
    │   ├── robot/
    │   │   └── robot_hardware.hpp       # 整机硬件管理
    │   └── ros2_control/
    │       └── humanoid_system.hpp      # ros2_control 硬件接口插件
    │
    ├── src/
    │   ├── bringup/can_bringup.cpp
    │   ├── hal/can_bus.cpp
    │   ├── protocol/canopen_protocol.cpp
    │   ├── driver/motor_driver.cpp
    │   ├── safety/safety_checker.cpp
    │   ├── limb/
    │   │   ├── limb_controller.cpp
    │   │   └── limb_config_loader.cpp
    │   ├── robot/robot_hardware.cpp
    │   └── ros2_control/humanoid_system.cpp
    │
    ├── config/
    │   ├── robot.yaml                   # 整机配置（哪些 limb 启用）
    │   ├── limbs/
    │   │   └── right_arm.yaml           # 右臂配置（电机/CAN/限位）
    │   └── controller/
    │       ├── ros2_controllers.yaml    # controller_manager 配置
    │       └── right_arm_controller.yaml # 右臂控制器参数
    │
    ├── launch/
    │   └── hardware.launch.py           # 纯硬件启动（不含 TF）
    │
    ├── test/
    │   ├── test_can_bus.cpp
    │   ├── test_protocol.cpp
    │   ├── test_bringup.cpp
    │   ├── test_motor_driver.cpp
    │   ├── test_motor_driver_safe.cpp
    │   ├── test_motor_driver_read.cpp
    │   ├── test_motor_driver_motion.cpp
    │   ├── test_right_arm.cpp
    │   ├── test_limb_controller.cpp
    │   ├── test_robot_hardware.cpp
    │   └── test_torque_control.cpp
    │
    ├── lib/harmonic/                    # 厂商动态库
    ├── humanoid_hardware_interface_plugin.xml
    ├── CMakeLists.txt
    └── package.xml

### 4. 分层设计
| 层级 | 类 | 职责 |
|------|-----|------|
| 系统级 | `CanBringup` | `slcand` / `ip link up` |
| HAL 层 | `CanBus` / `CanFrame` | CAN 总线收发，厂商库隔离 |
| 协议层 | `CanopenProtocol` | SDO/PDO 帧构造/解析 |
| 驱动层 | `MotorDriver` | 单电机生命周期 + 位置/力矩命令 |
| 安全层 | `SafetyChecker` | 限位/速度/力矩/超时/急停检查 |
| 肢体层 | `LimbController` | 多电机管理 + 降级运行 |
| 整机层 | `RobotHardware` | 多 limb 管理 + 全局急停 |
| ros2_control | `HumanoidSystem` | `read()` / `write()` + 诊断 + service |

### 5. 对外提供的 ROS2 接口
## Topics

| Topic | 类型 | 频率 | 说明 |
|-------|------|------|------|
| `/joint_states` | `sensor_msgs/JointState` | 200Hz | 关节状态（由 `joint_state_broadcaster` 发布） |
| `/dynamic_joint_states` | `control_msgs/DynamicJointState` | 200Hz | 动态关节状态 |
| `/hardware_status` | `humanoid_msgs/HardwareStatus` | 10Hz | 整机硬件诊断 |

## Services

| Service | 类型 | 说明 |
|---------|------|------|
| `/reset_emergency_stop` | `std_srvs/Trigger` | 急停复位 |

## Actions（由控制器提供）

| Action | 类型 | 说明 |
|--------|------|------|
| `/controller_manager/follow_joint_trajectory` | `FollowJointTrajectory` | JTC 轨迹控制 |
### 6. 核心功能

#### 6.1 实时状态读取

    TPDO 异步缓存更新

    read() 周期内零阻塞、零查找

    预缓存 motor_ptr 直接解引用

#### 6.2 安全路径统一

    所有命令统一走 LimbController::sendJointGroupCommand()

    SafetyChecker 位置/速度/力矩/误差检查

    预分配 limb_cmd_buffers_ + buffer_index 直接索引

#### 6.3 降级运行

    单电机 FAULT/OFFLINE → 自动跳过

    其他电机继续工作

    全部电机失败 → 整条 limb 不可用

#### 6.4 全局急停

    任意检测到严重故障 → emergencyStopAll()

    所有电机立即失能

    write() 拦截所有命令

    命令缓冲区强制同步为当前位置（防止 JTC 误判）

#### 6.5 故障诊断

/hardware_status 包含：

    整机/limb/电机三级状态

    发送成功/失败计数

    最近一次故障来源（limb + joint + reason）

    急停次数和原因

#### 6.6 急停复位

/reset_emergency_stop service：

    内部执行：clearFault → enableAll → 同步命令缓冲区

    不需要重启 ros2_control_node

#### 6.7 力矩控制

    MotorDriver::switchToTorqueMode()

    MotorDriver::sendTorque()

    MotorDriver::switchToPositionMode()

    支持正/负力矩

### 7. 文件路径速查
| 用途 | 路径 |
|------|------|
| 整机配置 | `config/robot.yaml` |
| Limb 配置 | `config/limbs/*.yaml` |
| ros2_control 控制器配置 | `config/controller/ros2_controllers.yaml` |
| 右臂控制器参数 | `config/controller/right_arm_controller.yaml` |
| Launch 入口 | `launch/hardware.launch.py` |
| 插件描述 | `humanoid_hardware_interface_plugin.xml` |
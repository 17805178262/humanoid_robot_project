# humanoid_hardware_interface

## 人形机器人 ROS2 硬件驱动接口层


基于 **ROS2 + ros2_control + CAN Servo Motor** 构建的人形机器人硬件抽象驱动模块。


该软件包负责连接：


ROS2控制系统

    ↓

ros2_control

    ↓

humanoid_hardware_interface

    ↓

CAN伺服电机

    ↓

机器人本体



该模块是机器人软件系统中**硬件抽象层(Hardware Abstraction Layer)**。


主要负责：

- CAN总线通信
- 伺服电机驱动
- 机器人关节管理
- 硬件状态反馈
- 控制指令发送
- 安全保护


不负责：

- 运动规划
- 逆运动学
- 轨迹规划
- PID控制算法
- 全身控制(WBC)


上述功能由上层 `controller` 模块完成。



---

# 一、软件包定位


在整个人形机器人系统中的位置：


             Controller

                 ↓

          ROS2 Control

                 ↓

    humanoid_hardware_interface

                 ↓

          CAN Motor Driver

                 ↓

          Servo Motors


该模块实现：


软件控制命令

    ↓

硬件接口转换

    ↓

电机执行

    ↓

状态反馈

    ↓

软件系统



实现仿真和真机接口统一。


---

# 二、功能概述


## 主要功能


### 1. CAN通信管理

负责：

- CAN设备初始化
- CAN帧发送
- CAN帧接收
- CAN通信异常检测


支持：


CAN0

CAN1

多CAN通道扩展




---

### 2. 伺服电机驱动


负责单个伺服电机管理：

包括：

- 电机初始化
- 使能
- 关闭
- 状态读取
- 指令发送
- 故障解析


统一抽象：


Motor State

|

position

velocity

torque

temperature

error




---

### 3. 关节管理


机器人不是直接管理电机，而是：


Servo Motor

    ↓

Joint

    ↓

Joint Group

    ↓

Robot



支持：

- 左臂
- 右臂
- 身体
- 双腿


等多个机器人子系统。



---

### 4. ROS2接口


通过：


ros2_control


连接ROS2控制框架。


提供：

- Hardware Interface
- Joint State Interface
- Command Interface



---

# 三、软件目录结构



humanoid_hardware_interface

│
├── include/

│
├── src/

│
├── config/

│
├── launch/

│
├── test/

│
├── plugin.xml

│
├── CMakeLists.txt

└── package.xml




---

# 四、核心架构设计


整体模块：



humanoid_hardware_interface

│

├── hal

│ 硬件抽象层

├── protocol

│ 电机通信协议层

├── driver

│ 电机驱动层

├── joint

│ 关节管理层

├── safety

│ 安全管理层

├── hardware

│ 整机硬件入口

├── ros2_control

│ ROS2接口层

└── common

   公共工具



---

# 五、HAL硬件抽象层


目录：


hal/



作用：

负责底层CAN通信。


主要模块：



hal

├── can_bus

├── can_device

└── can_frame




职责：

- CAN设备打开
- CAN数据发送
- CAN数据接收
- CAN错误处理



数据流：


Servo Motor

  ↑

CAN Bus

  ↑

HAL




---

# 六、Protocol协议层


目录：


protocol/



作用：

隔离不同厂家伺服电机通信协议。


例如：

不同厂家：


Motor A

Motor B

Motor C



可能存在：

- CAN ID不同
- 数据格式不同
- 编码方式不同


通过协议层统一：


厂家协议

    ↓

Protocol

    ↓

统一Motor接口




结构：



protocol

├── protocol_base

├── canopen_protocol

└── protocol_factory




---

# 七、Motor Driver电机驱动层


目录：


driver/



作用：

管理单个伺服电机。


一个电机对应一个：


Motor Driver




负责：

- 电机初始化
- 电机使能
- 电机关闭
- 状态读取
- 命令发送
- 故障管理



电机抽象：



Servo Motor

position

velocity

torque

temperature

error

enable_state




---

# 八、Joint关节管理层


目录：


joint/



作用：

管理机器人关节和电机之间的关系。



结构：


joint

├── joint

├── joint_group

└── joint_manager




机器人组织方式：



JointManager

│

├── Left Arm

│

├── Right Arm

│

├── Body

│

└── Legs




注意：

左右臂不是两个独立驱动程序。


不会设计：


left_arm_driver.cpp

right_arm_driver.cpp



而采用：


Joint Group

    ↓

Multiple Motors




例如：



Left Arm

├── shoulder_pitch

├── shoulder_roll

├── elbow

└── wrist

Right Arm

├── shoulder_pitch

├── shoulder_roll

├── elbow

└── wrist




---

# 九、Robot Hardware硬件入口层


目录：


hardware/




作用：

管理整个机器人硬件。


负责：

- 初始化所有电机
- 加载配置
- 管理Joint
- 周期读取状态
- 周期发送命令



结构：



RobotHardware

    |

    |

JointManager

    |

    |

Motor Driver

    |

    |

CAN Bus




---

# 十、安全管理层


目录：


safety/



作用：

保证机器人硬件安全运行。


结构：


safety

├── limit_checker

├── fault_manager

└── emergency_stop




负责：


## 电机安全

- 过流检测
- 过温检测
- 通信异常


## 关节安全

- 最大位置限制
- 最大速度限制
- 工作空间限制


## 系统安全

- CAN断开
- 电机掉线
- 急停



---

# 十一、ROS2 Control接口层


目录：


ros2_control/




作用：

连接ROS2控制框架。


数据流：



controller_manager

    ↓

ros2_control

    ↓

Hardware Interface

    ↓

Motor Driver

    ↓

CAN Servo Motor




负责：

- 注册机器人硬件资源
- 提供Joint接口
- 接收控制命令
- 发布状态反馈



---

# 十二、配置文件设计


目录：


config/



结构：



config

├── can.yaml

├── motors.yaml

├── joints.yaml

└── safety.yaml




---

## can.yaml


保存CAN参数：

例如：

- CAN设备名称
- 波特率
- 通信周期



---

## motors.yaml


保存电机信息：


包括：

- Motor ID
- 电机型号
- 协议类型
- 参数配置



---

## joints.yaml


保存机器人关节映射。


例如：



left_shoulder_pitch

    ↓

motor_id=1




定义：

- 关节名称
- 对应电机
- 所属分组



---

## safety.yaml


保存安全限制：

包括：

- 最大速度
- 最大位置
- 最大电流



---

# 十三、线程模型设计


硬件驱动采用多线程结构。




+------------------------------------------------+

             Hardware System

+------------------------------------------------+

CAN Receive Thread

    |

    ↓

Shared Hardware State

    ↑

Control Cycle Thread

    ↑

ROS2 Control Thread

Safety Monitor Thread

+------------------------------------------------+




---

## 线程职责


|线程|周期|功能|
|-|-|-|
|CAN接收线程|实时|接收电机反馈|
|控制周期线程|5~10ms|发送控制命令|
|安全监控线程|1ms|检测异常|
|ROS2线程|事件驱动|处理控制请求|



---

共享数据：



position

velocity

torque

temperature

error

command




通过线程同步机制保证数据一致性。



---

# 十四、测试方案


目录：


test/




## CAN测试


验证：

- CAN通信正常
- 数据收发正常



---

## Motor测试


验证：

- 电机使能
- 状态读取
- 指令发送



---

## Joint测试


验证：

- 多电机管理
- 左右臂映射
- 身体关节管理



---

# 十五、开发路线


## Phase 1：单电机驱动


完成：

- CAN通信
- 协议解析
- 电机控制



---

## Phase 2：多电机管理


完成：

- 多Motor管理
- Joint映射
- 参数加载



---

## Phase 3：ROS2集成


完成：

- ros2_control接入
- controller_manager连接



---

## Phase 4：机器人真机运行


完成：

- 全身电机控制
- 安全保护
- 长时间运行测试



---

# 十六、设计原则


- 硬件与控制算法解耦
- ROS2与CAN通信解耦
- 支持不同厂家伺服电机
- 左右臂采用统一管理方式
- 支持仿真与真机接口一致
- 支持后续扩展全身控制


最终目标：



Isaac Sim

↓

ROS2

↓

Controller

↓

humanoid_hardware_interface

↓

CAN Servo Robot



# CanBus的调用流程链

    厂商库底层（libeu_harmonic.so）
        │
        │  收到CAN数据
        ▼
    harmonicGlobalRecvCb(devIndex, msg)   ← 全局C函数，注册给厂商库
            │
            │  通过 g_bus_registry[devIndex] 找到对应CanBus
            ▼
    CanBus::onHarmonicRecv(devIndex, msg)  ← 静态成员函数
            │
            │  把 harmonic_CanMsg 转成 CanFrame
            ▼
    bus->recv_cb_(frame) ← 用户注册的 lambda
            │
            ▼
    上层业务代码处理数据
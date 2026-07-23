# 人形机器人软件系统框架

基于 **ROS2 + Isaac Sim 5.1** 构建的人形机器人软件开发框架。

该项目采用模块化、分层设计思想，实现：

- 仿真环境与真实机器人解耦
- ROS2通信层与核心控制算法解耦
- 控制算法可独立运行于仿真与真机
- 支持后续扩展感知、导航、强化学习和全身控制
- 目前完成Isaac Sim 仿真 电机驱动层


干中学，希望看到的大佬们给点意见或者一起协作


---

# 一、系统总体架构


```
humanoid_robot_project

│
├── ros2_ws/                 ROS2系统集成层
│
├── controller/              核心控制算法层
│
├── hardware/                真实机器人硬件层
│
├── simulation/              仿真环境层
│
├── learning/                AI学习训练层
│
├── config/                  参数配置层
│
├── tools/                   开发工具层
│
├── deployment/              部署运维层
│
└── docs/                    项目文档
```

---

# 二、ROS2工作空间

路径：

```
ros2_ws/src/
```

类型：

```
ROS2 Package集合
```

负责：

- 节点通信
- 数据传输
- 系统启动
- 模块管理


结构：

```
ros2_ws/src

├── humanoid_description
├── humanoid_msgs
├── humanoid_bringup
├── humanoid_state_estimation
├── humanoid_perception
├── humanoid_navigation
├── humanoid_behavior
├── humanoid_control_interface
└── humanoid_hardware_interface
```


|模块|类型|功能|
|-|-|-|
|humanoid_description|ROS2包|机器人URDF/Xacro模型、TF树、RViz显示|
|humanoid_msgs|ROS2包|自定义消息、服务、Action接口|
|humanoid_bringup|ROS2包|系统启动文件、参数加载、一键启动|
|humanoid_state_estimation|ROS2包|IMU、视觉、关节状态融合|
|humanoid_perception|ROS2包|目标检测、视觉感知、点云处理|
|humanoid_navigation|ROS2包|路径规划、定位、避障|
|humanoid_behavior|ROS2包|行为树、任务管理|
|humanoid_control_interface|ROS2包|ROS2与控制算法接口|
|humanoid_hardware_interface|ROS2包|ros2_control硬件抽象接口|


---

# 三、核心控制算法

路径：

```
controller/
```


类型：

```
非ROS模块（C++控制算法库）
```


说明：

该部分是机器人运动控制核心。

负责：

- 动力学计算
- 平衡控制
- 行走控制
- 全身控制
- 轨迹生成


结构：

```
controller

├── dynamics
├── state
├── low_level
├── balance
├── locomotion
├── manipulation
├── whole_body
├── trajectory
├── optimization
└── solver
```


## 1. dynamics（机器人动力学）

功能：

建立机器人数学模型。


包含：

- 质量矩阵计算
- 重力项计算
- 科氏力计算
- 雅可比计算
- 正运动学
- 逆运动学


---

## 2. state（机器人状态）

功能：

统一机器人状态表达。


包含：

- 关节位置
- 关节速度
- IMU状态
- 基座姿态
- 足底接触状态
- 质心状态


---

## 3. low_level（底层控制）

功能：

关节级控制。


包含：

- PID控制
- PD控制
- 阻抗控制
- 力矩控制
- 前馈补偿


输出：

```
joint torque
joint position
joint velocity
```


---

## 4. balance（平衡控制）

功能：

保证机器人稳定。


算法：

- ZMP控制
- 捕获点控制
- 动量控制
- 抗扰恢复


应用：

- 站立
- 外力扰动恢复


---

## 5. locomotion（行走控制）

功能：

机器人双足运动。


包含：

- 步态生成
- 支撑/摆动相切换
- 足端轨迹规划
- 落脚点规划
- 速度控制


---

## 6. manipulation（操作控制）

功能：

机械臂控制。


包含：

- 手臂逆运动学
- 末端控制
- 抓取控制
- 人机交互


---

## 7. whole_body（全身控制）

功能：

人形机器人核心控制算法。


解决：

同时满足：

- 身体平衡
- 手臂运动
- 双足接触
- 关节约束


包含：

- 多任务优化
- 零空间控制
- 接触力分配
- QP优化控制


---

## 8. trajectory（轨迹规划）

功能：

生成平滑运动轨迹。


包含：

- 五次多项式
- B样条
- 贝塞尔曲线
- 最小加加速度轨迹


---

## 9. optimization / solver

功能：

优化计算。


包含：

- QP
- NLP
- OSQP
- IPOPT
- Eigen


---

# 四、硬件层

路径：

```
hardware/
```


类型：

```
非ROS模块
```


作用：

负责真实机器人底层通信。


结构：

```
hardware

├── motor
├── communication
├── sensor
└── calibration
```


|模块|功能|
|-|-|
|motor|电机驱动、CAN/EtherCAT通信|
|communication|底层通信协议管理|
|sensor|IMU、编码器、力传感器|
|calibration|零点、传感器标定|


---

# 五、仿真环境

路径：

```
simulation/
```


类型：

```
非ROS模块
```


当前平台：

```
Isaac Sim 5.1
```


结构：

```
simulation

└── isaacsim5.1

    ├── robot
    ├── world
    ├── sensor
    ├── controller_test
    └── scripts
```


|目录|功能|
|-|-|
|robot|USD机器人模型、关节物理属性|
|world|环境、障碍物、地形|
|sensor|相机、IMU、激光雷达|
|controller_test|控制算法仿真测试|
|scripts|自动化仿真脚本|


---

# 六、AI学习模块

路径：

```
learning/
```


类型：

```
非ROS模块
```


结构：

```
learning

├── reinforcement_learning
├── imitation_learning
├── perception_ai
├── policy
└── dataset
```


|模块|功能|
|-|-|
|reinforcement_learning|强化学习训练(PPO等)|
|imitation_learning|模仿学习、动作学习|
|perception_ai|深度视觉模型|
|policy|部署模型|
|dataset|训练数据管理|


---

# 七、配置文件


路径：

```
config/
```


类型：

```
非ROS模块
```


负责统一管理机器人参数。


```
config

├── robot.yaml
├── controller.yaml
├── wbc.yaml
├── gait.yaml
├── simulation.yaml
└── sensors.yaml
```


---

# 八、开发工具


路径：

```
tools/
```


类型：

```
非ROS模块
```


结构：

```
tools

├── visualization
├── data_logger
├── calibration
├── ros_tools
└── analysis
```


功能：

- RViz可视化
- 数据记录
- 参数调试
- 实验分析


---

# 九、部署系统


路径：

```
deployment/
```


类型：

```
非ROS模块
```


结构：

```
deployment

├── docker
├── startup
├── monitor
└── update
```


功能：

- Docker环境管理
- 自动启动
- 系统监控
- 软件升级


---

# 十、系统运行流程


## 仿真模式


```
Isaac Sim 5.1

        ↓

ROS2 Bridge

        ↓

ROS2系统节点

        ↓

状态估计

        ↓

控制接口

        ↓

controller控制算法

        ↓

关节控制命令

        ↓

Isaac机器人
```


---

## 真机模式


```
真实机器人

        ↓

hardware_interface

        ↓

ROS2系统

        ↓

状态估计

        ↓

controller

        ↓

电机驱动

        ↓

机器人运动
```


---

# 十一、设计原则


- ROS2负责通信和系统集成
- Controller保持独立，不依赖ROS
- 仿真和真机保持接口一致
- Hardware层可替换
- 支持从仿真到真实机器人的迁移


```
仿真:

Isaac Sim
    |
ROS2
    |
Controller


真机:

Robot Hardware
    |
ROS2
    |
Controller

```

---

# 项目目标

构建一个可扩展的人形机器人软件框架，支持：

- Isaac Sim仿真验证
- 双足运动控制
- 全身控制(WBC)
- 视觉感知
- 行为决策
- 强化学习策略部署
- 真实机器人迁移

```
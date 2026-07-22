# 电机驱动状态枚举
uint8 DRIVER_UNINITIALIZED = 0
uint8 DRIVER_OFFLINE       = 1
uint8 DRIVER_ONLINE        = 2
uint8 DRIVER_FAULT         = 3
uint8 DRIVER_ENABLED       = 4
uint8 DRIVER_RUNNING       = 5

# 基本信息
string joint_name       # 关节名称，如 "right_shoulder_pitch"
uint8  node_id          # CANopen 节点ID
uint8  driver_status    # 驱动状态（见上面枚举）

# 实时反馈
float64 position        # 当前位置（弧度）
float64 velocity        # 当前速度（弧度/秒）
float64 effort          # 当前力矩（额定千分之一）

# 故障信息
uint16 error_code       # 错误码（0=无错误）
string error_message    # 错误码的可读描述

# 通信状态
bool   tpdo_received    # 是否收到过 TPDO 数据

# 位置命令发送成功次数
uint64 send_success_count

# 位置命令发送失败次数
uint64 send_fail_count

# 最近一次位置命令发送是否成功
bool last_send_ok

# 最近一次发送失败原因
string last_send_error_message
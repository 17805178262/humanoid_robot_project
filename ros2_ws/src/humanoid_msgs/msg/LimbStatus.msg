# 肢体状态枚举
uint8 LIMB_UNINITIALIZED  = 0
uint8 LIMB_OK             = 1
uint8 LIMB_FAULT          = 2
uint8 LIMB_EMERGENCY_STOP = 3

# 基本信息
string limb_name       # 肢体名称，如 "right_arm"
uint8  limb_status     # 肢体状态（见上面枚举）
bool   is_enabled      # 是否已使能

# 故障信息
bool   has_fault               # 是否有电机故障
bool   has_communication_timeout  # 是否通信超时
bool   is_emergency_stopped    # 是否处于急停

# 全局急停累计次数
uint64 emergency_stop_count

# 每个电机的状态
humanoid_msgs/MotorStatus[] motors

# 最近一次命令失败的关节名
string last_failed_joint

# 最近一次命令失败原因
string last_failure_reason
# 整机系统状态枚举
uint8 SYSTEM_UNINITIALIZED  = 0
uint8 SYSTEM_OK             = 1
uint8 SYSTEM_DEGRADED       = 2
uint8 SYSTEM_EMERGENCY_STOP = 3
uint8 SYSTEM_FAULT          = 4

# 消息头
std_msgs/Header header

# 整机状态
string robot_name
uint8  system_status
bool   is_emergency_stopped
string emergency_reason

# 全局急停累计次数
uint64 emergency_stop_count

# ----------------------------------------------------------
# 最近一次故障来源（整机级汇总）
# ----------------------------------------------------------

# 最近一次故障所在的 limb 名
string last_fault_limb

# 最近一次故障所在的关节名
string last_fault_joint

# 最近一次故障原因
string last_fault_reason

# 每条肢体的状态
humanoid_msgs/LimbStatus[] limbs

# 统计信息
uint32 total_joints
uint32 enabled_joints
uint32 fault_joints
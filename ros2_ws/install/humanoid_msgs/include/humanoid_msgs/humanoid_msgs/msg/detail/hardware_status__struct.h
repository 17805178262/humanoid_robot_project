// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from humanoid_msgs:msg/HardwareStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__STRUCT_H_
#define HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'SYSTEM_UNINITIALIZED'.
enum
{
  humanoid_msgs__msg__HardwareStatus__SYSTEM_UNINITIALIZED = 0
};

/// Constant 'SYSTEM_OK'.
enum
{
  humanoid_msgs__msg__HardwareStatus__SYSTEM_OK = 1
};

/// Constant 'SYSTEM_DEGRADED'.
enum
{
  humanoid_msgs__msg__HardwareStatus__SYSTEM_DEGRADED = 2
};

/// Constant 'SYSTEM_EMERGENCY_STOP'.
enum
{
  humanoid_msgs__msg__HardwareStatus__SYSTEM_EMERGENCY_STOP = 3
};

/// Constant 'SYSTEM_FAULT'.
enum
{
  humanoid_msgs__msg__HardwareStatus__SYSTEM_FAULT = 4
};

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'robot_name'
// Member 'emergency_reason'
// Member 'last_fault_limb'
// Member 'last_fault_joint'
// Member 'last_fault_reason'
#include "rosidl_runtime_c/string.h"
// Member 'limbs'
#include "humanoid_msgs/msg/detail/limb_status__struct.h"

/// Struct defined in msg/HardwareStatus in the package humanoid_msgs.
/**
  * 整机系统状态枚举
 */
typedef struct humanoid_msgs__msg__HardwareStatus
{
  /// 消息头
  std_msgs__msg__Header header;
  /// 整机状态
  rosidl_runtime_c__String robot_name;
  uint8_t system_status;
  bool is_emergency_stopped;
  rosidl_runtime_c__String emergency_reason;
  /// 全局急停累计次数
  uint64_t emergency_stop_count;
  /// ----------------------------------------------------------
  /// 最近一次故障来源（整机级汇总）
  /// ----------------------------------------------------------
  /// 最近一次故障所在的 limb 名
  rosidl_runtime_c__String last_fault_limb;
  /// 最近一次故障所在的关节名
  rosidl_runtime_c__String last_fault_joint;
  /// 最近一次故障原因
  rosidl_runtime_c__String last_fault_reason;
  /// 每条肢体的状态
  humanoid_msgs__msg__LimbStatus__Sequence limbs;
  /// 统计信息
  uint32_t total_joints;
  uint32_t enabled_joints;
  uint32_t fault_joints;
} humanoid_msgs__msg__HardwareStatus;

// Struct for a sequence of humanoid_msgs__msg__HardwareStatus.
typedef struct humanoid_msgs__msg__HardwareStatus__Sequence
{
  humanoid_msgs__msg__HardwareStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} humanoid_msgs__msg__HardwareStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__STRUCT_H_

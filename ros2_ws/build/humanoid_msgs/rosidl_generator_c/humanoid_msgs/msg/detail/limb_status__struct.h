// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from humanoid_msgs:msg/LimbStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__STRUCT_H_
#define HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'LIMB_UNINITIALIZED'.
enum
{
  humanoid_msgs__msg__LimbStatus__LIMB_UNINITIALIZED = 0
};

/// Constant 'LIMB_OK'.
enum
{
  humanoid_msgs__msg__LimbStatus__LIMB_OK = 1
};

/// Constant 'LIMB_FAULT'.
enum
{
  humanoid_msgs__msg__LimbStatus__LIMB_FAULT = 2
};

/// Constant 'LIMB_EMERGENCY_STOP'.
enum
{
  humanoid_msgs__msg__LimbStatus__LIMB_EMERGENCY_STOP = 3
};

// Include directives for member types
// Member 'limb_name'
// Member 'last_failed_joint'
// Member 'last_failure_reason'
#include "rosidl_runtime_c/string.h"
// Member 'motors'
#include "humanoid_msgs/msg/detail/motor_status__struct.h"

/// Struct defined in msg/LimbStatus in the package humanoid_msgs.
/**
  * 肢体状态枚举
 */
typedef struct humanoid_msgs__msg__LimbStatus
{
  /// 基本信息
  /// 肢体名称，如 "right_arm"
  rosidl_runtime_c__String limb_name;
  /// 肢体状态（见上面枚举）
  uint8_t limb_status;
  /// 是否已使能
  bool is_enabled;
  /// 故障信息
  /// 是否有电机故障
  bool has_fault;
  /// 是否通信超时
  bool has_communication_timeout;
  /// 是否处于急停
  bool is_emergency_stopped;
  /// 全局急停累计次数
  uint64_t emergency_stop_count;
  /// 每个电机的状态
  humanoid_msgs__msg__MotorStatus__Sequence motors;
  /// 最近一次命令失败的关节名
  rosidl_runtime_c__String last_failed_joint;
  /// 最近一次命令失败原因
  rosidl_runtime_c__String last_failure_reason;
} humanoid_msgs__msg__LimbStatus;

// Struct for a sequence of humanoid_msgs__msg__LimbStatus.
typedef struct humanoid_msgs__msg__LimbStatus__Sequence
{
  humanoid_msgs__msg__LimbStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} humanoid_msgs__msg__LimbStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__STRUCT_H_

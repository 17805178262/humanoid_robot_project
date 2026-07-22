// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from humanoid_msgs:msg/MotorStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__STRUCT_H_
#define HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'DRIVER_UNINITIALIZED'.
enum
{
  humanoid_msgs__msg__MotorStatus__DRIVER_UNINITIALIZED = 0
};

/// Constant 'DRIVER_OFFLINE'.
enum
{
  humanoid_msgs__msg__MotorStatus__DRIVER_OFFLINE = 1
};

/// Constant 'DRIVER_ONLINE'.
enum
{
  humanoid_msgs__msg__MotorStatus__DRIVER_ONLINE = 2
};

/// Constant 'DRIVER_FAULT'.
enum
{
  humanoid_msgs__msg__MotorStatus__DRIVER_FAULT = 3
};

/// Constant 'DRIVER_ENABLED'.
enum
{
  humanoid_msgs__msg__MotorStatus__DRIVER_ENABLED = 4
};

/// Constant 'DRIVER_RUNNING'.
enum
{
  humanoid_msgs__msg__MotorStatus__DRIVER_RUNNING = 5
};

// Include directives for member types
// Member 'joint_name'
// Member 'error_message'
// Member 'last_send_error_message'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/MotorStatus in the package humanoid_msgs.
/**
  * 电机驱动状态枚举
 */
typedef struct humanoid_msgs__msg__MotorStatus
{
  /// 基本信息
  /// 关节名称，如 "right_shoulder_pitch"
  rosidl_runtime_c__String joint_name;
  /// CANopen 节点ID
  uint8_t node_id;
  /// 驱动状态（见上面枚举）
  uint8_t driver_status;
  /// 实时反馈
  /// 当前位置（弧度）
  double position;
  /// 当前速度（弧度/秒）
  double velocity;
  /// 当前力矩（额定千分之一）
  double effort;
  /// 故障信息
  /// 错误码（0=无错误）
  uint16_t error_code;
  /// 错误码的可读描述
  rosidl_runtime_c__String error_message;
  /// 通信状态
  /// 是否收到过 TPDO 数据
  bool tpdo_received;
  /// 位置命令发送成功次数
  uint64_t send_success_count;
  /// 位置命令发送失败次数
  uint64_t send_fail_count;
  /// 最近一次位置命令发送是否成功
  bool last_send_ok;
  /// 最近一次发送失败原因
  rosidl_runtime_c__String last_send_error_message;
} humanoid_msgs__msg__MotorStatus;

// Struct for a sequence of humanoid_msgs__msg__MotorStatus.
typedef struct humanoid_msgs__msg__MotorStatus__Sequence
{
  humanoid_msgs__msg__MotorStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} humanoid_msgs__msg__MotorStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__STRUCT_H_

// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from humanoid_msgs:msg/LimbStatus.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "humanoid_msgs/msg/detail/limb_status__rosidl_typesupport_introspection_c.h"
#include "humanoid_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "humanoid_msgs/msg/detail/limb_status__functions.h"
#include "humanoid_msgs/msg/detail/limb_status__struct.h"


// Include directives for member types
// Member `limb_name`
// Member `last_failed_joint`
// Member `last_failure_reason`
#include "rosidl_runtime_c/string_functions.h"
// Member `motors`
#include "humanoid_msgs/msg/motor_status.h"
// Member `motors`
#include "humanoid_msgs/msg/detail/motor_status__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  humanoid_msgs__msg__LimbStatus__init(message_memory);
}

void humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_fini_function(void * message_memory)
{
  humanoid_msgs__msg__LimbStatus__fini(message_memory);
}

size_t humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__size_function__LimbStatus__motors(
  const void * untyped_member)
{
  const humanoid_msgs__msg__MotorStatus__Sequence * member =
    (const humanoid_msgs__msg__MotorStatus__Sequence *)(untyped_member);
  return member->size;
}

const void * humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__get_const_function__LimbStatus__motors(
  const void * untyped_member, size_t index)
{
  const humanoid_msgs__msg__MotorStatus__Sequence * member =
    (const humanoid_msgs__msg__MotorStatus__Sequence *)(untyped_member);
  return &member->data[index];
}

void * humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__get_function__LimbStatus__motors(
  void * untyped_member, size_t index)
{
  humanoid_msgs__msg__MotorStatus__Sequence * member =
    (humanoid_msgs__msg__MotorStatus__Sequence *)(untyped_member);
  return &member->data[index];
}

void humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__fetch_function__LimbStatus__motors(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const humanoid_msgs__msg__MotorStatus * item =
    ((const humanoid_msgs__msg__MotorStatus *)
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__get_const_function__LimbStatus__motors(untyped_member, index));
  humanoid_msgs__msg__MotorStatus * value =
    (humanoid_msgs__msg__MotorStatus *)(untyped_value);
  *value = *item;
}

void humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__assign_function__LimbStatus__motors(
  void * untyped_member, size_t index, const void * untyped_value)
{
  humanoid_msgs__msg__MotorStatus * item =
    ((humanoid_msgs__msg__MotorStatus *)
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__get_function__LimbStatus__motors(untyped_member, index));
  const humanoid_msgs__msg__MotorStatus * value =
    (const humanoid_msgs__msg__MotorStatus *)(untyped_value);
  *item = *value;
}

bool humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__resize_function__LimbStatus__motors(
  void * untyped_member, size_t size)
{
  humanoid_msgs__msg__MotorStatus__Sequence * member =
    (humanoid_msgs__msg__MotorStatus__Sequence *)(untyped_member);
  humanoid_msgs__msg__MotorStatus__Sequence__fini(member);
  return humanoid_msgs__msg__MotorStatus__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_member_array[10] = {
  {
    "limb_name",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, limb_name),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "limb_status",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, limb_status),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "is_enabled",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, is_enabled),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "has_fault",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, has_fault),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "has_communication_timeout",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, has_communication_timeout),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "is_emergency_stopped",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, is_emergency_stopped),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "emergency_stop_count",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, emergency_stop_count),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "motors",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, motors),  // bytes offset in struct
    NULL,  // default value
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__size_function__LimbStatus__motors,  // size() function pointer
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__get_const_function__LimbStatus__motors,  // get_const(index) function pointer
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__get_function__LimbStatus__motors,  // get(index) function pointer
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__fetch_function__LimbStatus__motors,  // fetch(index, &value) function pointer
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__assign_function__LimbStatus__motors,  // assign(index, value) function pointer
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__resize_function__LimbStatus__motors  // resize(index) function pointer
  },
  {
    "last_failed_joint",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, last_failed_joint),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "last_failure_reason",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(humanoid_msgs__msg__LimbStatus, last_failure_reason),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_members = {
  "humanoid_msgs__msg",  // message namespace
  "LimbStatus",  // message name
  10,  // number of fields
  sizeof(humanoid_msgs__msg__LimbStatus),
  humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_member_array,  // message members
  humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_init_function,  // function to initialize message memory (memory has to be allocated)
  humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_type_support_handle = {
  0,
  &humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_humanoid_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, humanoid_msgs, msg, LimbStatus)() {
  humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_member_array[7].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, humanoid_msgs, msg, MotorStatus)();
  if (!humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_type_support_handle.typesupport_identifier) {
    humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &humanoid_msgs__msg__LimbStatus__rosidl_typesupport_introspection_c__LimbStatus_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from humanoid_msgs:msg/LimbStatus.idl
// generated code does not contain a copyright notice
#include "humanoid_msgs/msg/detail/limb_status__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "humanoid_msgs/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "humanoid_msgs/msg/detail/limb_status__struct.h"
#include "humanoid_msgs/msg/detail/limb_status__functions.h"
#include "fastcdr/Cdr.h"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif

#include "humanoid_msgs/msg/detail/motor_status__functions.h"  // motors
#include "rosidl_runtime_c/string.h"  // last_failed_joint, last_failure_reason, limb_name
#include "rosidl_runtime_c/string_functions.h"  // last_failed_joint, last_failure_reason, limb_name

// forward declare type support functions
size_t get_serialized_size_humanoid_msgs__msg__MotorStatus(
  const void * untyped_ros_message,
  size_t current_alignment);

size_t max_serialized_size_humanoid_msgs__msg__MotorStatus(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, humanoid_msgs, msg, MotorStatus)();


using _LimbStatus__ros_msg_type = humanoid_msgs__msg__LimbStatus;

static bool _LimbStatus__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _LimbStatus__ros_msg_type * ros_message = static_cast<const _LimbStatus__ros_msg_type *>(untyped_ros_message);
  // Field name: limb_name
  {
    const rosidl_runtime_c__String * str = &ros_message->limb_name;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  // Field name: limb_status
  {
    cdr << ros_message->limb_status;
  }

  // Field name: is_enabled
  {
    cdr << (ros_message->is_enabled ? true : false);
  }

  // Field name: has_fault
  {
    cdr << (ros_message->has_fault ? true : false);
  }

  // Field name: has_communication_timeout
  {
    cdr << (ros_message->has_communication_timeout ? true : false);
  }

  // Field name: is_emergency_stopped
  {
    cdr << (ros_message->is_emergency_stopped ? true : false);
  }

  // Field name: emergency_stop_count
  {
    cdr << ros_message->emergency_stop_count;
  }

  // Field name: motors
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, humanoid_msgs, msg, MotorStatus
      )()->data);
    size_t size = ros_message->motors.size;
    auto array_ptr = ros_message->motors.data;
    cdr << static_cast<uint32_t>(size);
    for (size_t i = 0; i < size; ++i) {
      if (!callbacks->cdr_serialize(
          &array_ptr[i], cdr))
      {
        return false;
      }
    }
  }

  // Field name: last_failed_joint
  {
    const rosidl_runtime_c__String * str = &ros_message->last_failed_joint;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  // Field name: last_failure_reason
  {
    const rosidl_runtime_c__String * str = &ros_message->last_failure_reason;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  return true;
}

static bool _LimbStatus__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _LimbStatus__ros_msg_type * ros_message = static_cast<_LimbStatus__ros_msg_type *>(untyped_ros_message);
  // Field name: limb_name
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->limb_name.data) {
      rosidl_runtime_c__String__init(&ros_message->limb_name);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->limb_name,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'limb_name'\n");
      return false;
    }
  }

  // Field name: limb_status
  {
    cdr >> ros_message->limb_status;
  }

  // Field name: is_enabled
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->is_enabled = tmp ? true : false;
  }

  // Field name: has_fault
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->has_fault = tmp ? true : false;
  }

  // Field name: has_communication_timeout
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->has_communication_timeout = tmp ? true : false;
  }

  // Field name: is_emergency_stopped
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->is_emergency_stopped = tmp ? true : false;
  }

  // Field name: emergency_stop_count
  {
    cdr >> ros_message->emergency_stop_count;
  }

  // Field name: motors
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, humanoid_msgs, msg, MotorStatus
      )()->data);
    uint32_t cdrSize;
    cdr >> cdrSize;
    size_t size = static_cast<size_t>(cdrSize);

    // Check there are at least 'size' remaining bytes in the CDR stream before resizing
    auto old_state = cdr.getState();
    bool correct_size = cdr.jump(size);
    cdr.setState(old_state);
    if (!correct_size) {
      fprintf(stderr, "sequence size exceeds remaining buffer\n");
      return false;
    }

    if (ros_message->motors.data) {
      humanoid_msgs__msg__MotorStatus__Sequence__fini(&ros_message->motors);
    }
    if (!humanoid_msgs__msg__MotorStatus__Sequence__init(&ros_message->motors, size)) {
      fprintf(stderr, "failed to create array for field 'motors'");
      return false;
    }
    auto array_ptr = ros_message->motors.data;
    for (size_t i = 0; i < size; ++i) {
      if (!callbacks->cdr_deserialize(
          cdr, &array_ptr[i]))
      {
        return false;
      }
    }
  }

  // Field name: last_failed_joint
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->last_failed_joint.data) {
      rosidl_runtime_c__String__init(&ros_message->last_failed_joint);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->last_failed_joint,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'last_failed_joint'\n");
      return false;
    }
  }

  // Field name: last_failure_reason
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->last_failure_reason.data) {
      rosidl_runtime_c__String__init(&ros_message->last_failure_reason);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->last_failure_reason,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'last_failure_reason'\n");
      return false;
    }
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_humanoid_msgs
size_t get_serialized_size_humanoid_msgs__msg__LimbStatus(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _LimbStatus__ros_msg_type * ros_message = static_cast<const _LimbStatus__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name limb_name
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->limb_name.size + 1);
  // field.name limb_status
  {
    size_t item_size = sizeof(ros_message->limb_status);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name is_enabled
  {
    size_t item_size = sizeof(ros_message->is_enabled);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name has_fault
  {
    size_t item_size = sizeof(ros_message->has_fault);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name has_communication_timeout
  {
    size_t item_size = sizeof(ros_message->has_communication_timeout);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name is_emergency_stopped
  {
    size_t item_size = sizeof(ros_message->is_emergency_stopped);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name emergency_stop_count
  {
    size_t item_size = sizeof(ros_message->emergency_stop_count);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name motors
  {
    size_t array_size = ros_message->motors.size;
    auto array_ptr = ros_message->motors.data;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);

    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += get_serialized_size_humanoid_msgs__msg__MotorStatus(
        &array_ptr[index], current_alignment);
    }
  }
  // field.name last_failed_joint
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->last_failed_joint.size + 1);
  // field.name last_failure_reason
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->last_failure_reason.size + 1);

  return current_alignment - initial_alignment;
}

static uint32_t _LimbStatus__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_humanoid_msgs__msg__LimbStatus(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_humanoid_msgs
size_t max_serialized_size_humanoid_msgs__msg__LimbStatus(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // member: limb_name
  {
    size_t array_size = 1;

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }
  // member: limb_status
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: is_enabled
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: has_fault
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: has_communication_timeout
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: is_emergency_stopped
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: emergency_stop_count
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: motors
  {
    size_t array_size = 0;
    full_bounded = false;
    is_plain = false;
    current_alignment += padding +
      eprosima::fastcdr::Cdr::alignment(current_alignment, padding);


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_humanoid_msgs__msg__MotorStatus(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: last_failed_joint
  {
    size_t array_size = 1;

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }
  // member: last_failure_reason
  {
    size_t array_size = 1;

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = humanoid_msgs__msg__LimbStatus;
    is_plain =
      (
      offsetof(DataType, last_failure_reason) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _LimbStatus__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_humanoid_msgs__msg__LimbStatus(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_LimbStatus = {
  "humanoid_msgs::msg",
  "LimbStatus",
  _LimbStatus__cdr_serialize,
  _LimbStatus__cdr_deserialize,
  _LimbStatus__get_serialized_size,
  _LimbStatus__max_serialized_size
};

static rosidl_message_type_support_t _LimbStatus__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_LimbStatus,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, humanoid_msgs, msg, LimbStatus)() {
  return &_LimbStatus__type_support;
}

#if defined(__cplusplus)
}
#endif

// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from humanoid_msgs:msg/LimbStatus.idl
// generated code does not contain a copyright notice
#include "humanoid_msgs/msg/detail/limb_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `limb_name`
// Member `last_failed_joint`
// Member `last_failure_reason`
#include "rosidl_runtime_c/string_functions.h"
// Member `motors`
#include "humanoid_msgs/msg/detail/motor_status__functions.h"

bool
humanoid_msgs__msg__LimbStatus__init(humanoid_msgs__msg__LimbStatus * msg)
{
  if (!msg) {
    return false;
  }
  // limb_name
  if (!rosidl_runtime_c__String__init(&msg->limb_name)) {
    humanoid_msgs__msg__LimbStatus__fini(msg);
    return false;
  }
  // limb_status
  // is_enabled
  // has_fault
  // has_communication_timeout
  // is_emergency_stopped
  // emergency_stop_count
  // motors
  if (!humanoid_msgs__msg__MotorStatus__Sequence__init(&msg->motors, 0)) {
    humanoid_msgs__msg__LimbStatus__fini(msg);
    return false;
  }
  // last_failed_joint
  if (!rosidl_runtime_c__String__init(&msg->last_failed_joint)) {
    humanoid_msgs__msg__LimbStatus__fini(msg);
    return false;
  }
  // last_failure_reason
  if (!rosidl_runtime_c__String__init(&msg->last_failure_reason)) {
    humanoid_msgs__msg__LimbStatus__fini(msg);
    return false;
  }
  return true;
}

void
humanoid_msgs__msg__LimbStatus__fini(humanoid_msgs__msg__LimbStatus * msg)
{
  if (!msg) {
    return;
  }
  // limb_name
  rosidl_runtime_c__String__fini(&msg->limb_name);
  // limb_status
  // is_enabled
  // has_fault
  // has_communication_timeout
  // is_emergency_stopped
  // emergency_stop_count
  // motors
  humanoid_msgs__msg__MotorStatus__Sequence__fini(&msg->motors);
  // last_failed_joint
  rosidl_runtime_c__String__fini(&msg->last_failed_joint);
  // last_failure_reason
  rosidl_runtime_c__String__fini(&msg->last_failure_reason);
}

bool
humanoid_msgs__msg__LimbStatus__are_equal(const humanoid_msgs__msg__LimbStatus * lhs, const humanoid_msgs__msg__LimbStatus * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // limb_name
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->limb_name), &(rhs->limb_name)))
  {
    return false;
  }
  // limb_status
  if (lhs->limb_status != rhs->limb_status) {
    return false;
  }
  // is_enabled
  if (lhs->is_enabled != rhs->is_enabled) {
    return false;
  }
  // has_fault
  if (lhs->has_fault != rhs->has_fault) {
    return false;
  }
  // has_communication_timeout
  if (lhs->has_communication_timeout != rhs->has_communication_timeout) {
    return false;
  }
  // is_emergency_stopped
  if (lhs->is_emergency_stopped != rhs->is_emergency_stopped) {
    return false;
  }
  // emergency_stop_count
  if (lhs->emergency_stop_count != rhs->emergency_stop_count) {
    return false;
  }
  // motors
  if (!humanoid_msgs__msg__MotorStatus__Sequence__are_equal(
      &(lhs->motors), &(rhs->motors)))
  {
    return false;
  }
  // last_failed_joint
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->last_failed_joint), &(rhs->last_failed_joint)))
  {
    return false;
  }
  // last_failure_reason
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->last_failure_reason), &(rhs->last_failure_reason)))
  {
    return false;
  }
  return true;
}

bool
humanoid_msgs__msg__LimbStatus__copy(
  const humanoid_msgs__msg__LimbStatus * input,
  humanoid_msgs__msg__LimbStatus * output)
{
  if (!input || !output) {
    return false;
  }
  // limb_name
  if (!rosidl_runtime_c__String__copy(
      &(input->limb_name), &(output->limb_name)))
  {
    return false;
  }
  // limb_status
  output->limb_status = input->limb_status;
  // is_enabled
  output->is_enabled = input->is_enabled;
  // has_fault
  output->has_fault = input->has_fault;
  // has_communication_timeout
  output->has_communication_timeout = input->has_communication_timeout;
  // is_emergency_stopped
  output->is_emergency_stopped = input->is_emergency_stopped;
  // emergency_stop_count
  output->emergency_stop_count = input->emergency_stop_count;
  // motors
  if (!humanoid_msgs__msg__MotorStatus__Sequence__copy(
      &(input->motors), &(output->motors)))
  {
    return false;
  }
  // last_failed_joint
  if (!rosidl_runtime_c__String__copy(
      &(input->last_failed_joint), &(output->last_failed_joint)))
  {
    return false;
  }
  // last_failure_reason
  if (!rosidl_runtime_c__String__copy(
      &(input->last_failure_reason), &(output->last_failure_reason)))
  {
    return false;
  }
  return true;
}

humanoid_msgs__msg__LimbStatus *
humanoid_msgs__msg__LimbStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__LimbStatus * msg = (humanoid_msgs__msg__LimbStatus *)allocator.allocate(sizeof(humanoid_msgs__msg__LimbStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(humanoid_msgs__msg__LimbStatus));
  bool success = humanoid_msgs__msg__LimbStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
humanoid_msgs__msg__LimbStatus__destroy(humanoid_msgs__msg__LimbStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    humanoid_msgs__msg__LimbStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
humanoid_msgs__msg__LimbStatus__Sequence__init(humanoid_msgs__msg__LimbStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__LimbStatus * data = NULL;

  if (size) {
    data = (humanoid_msgs__msg__LimbStatus *)allocator.zero_allocate(size, sizeof(humanoid_msgs__msg__LimbStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = humanoid_msgs__msg__LimbStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        humanoid_msgs__msg__LimbStatus__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
humanoid_msgs__msg__LimbStatus__Sequence__fini(humanoid_msgs__msg__LimbStatus__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      humanoid_msgs__msg__LimbStatus__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

humanoid_msgs__msg__LimbStatus__Sequence *
humanoid_msgs__msg__LimbStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__LimbStatus__Sequence * array = (humanoid_msgs__msg__LimbStatus__Sequence *)allocator.allocate(sizeof(humanoid_msgs__msg__LimbStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = humanoid_msgs__msg__LimbStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
humanoid_msgs__msg__LimbStatus__Sequence__destroy(humanoid_msgs__msg__LimbStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    humanoid_msgs__msg__LimbStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
humanoid_msgs__msg__LimbStatus__Sequence__are_equal(const humanoid_msgs__msg__LimbStatus__Sequence * lhs, const humanoid_msgs__msg__LimbStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!humanoid_msgs__msg__LimbStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
humanoid_msgs__msg__LimbStatus__Sequence__copy(
  const humanoid_msgs__msg__LimbStatus__Sequence * input,
  humanoid_msgs__msg__LimbStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(humanoid_msgs__msg__LimbStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    humanoid_msgs__msg__LimbStatus * data =
      (humanoid_msgs__msg__LimbStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!humanoid_msgs__msg__LimbStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          humanoid_msgs__msg__LimbStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!humanoid_msgs__msg__LimbStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}

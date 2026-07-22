// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from humanoid_msgs:msg/HardwareStatus.idl
// generated code does not contain a copyright notice
#include "humanoid_msgs/msg/detail/hardware_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `robot_name`
// Member `emergency_reason`
// Member `last_fault_limb`
// Member `last_fault_joint`
// Member `last_fault_reason`
#include "rosidl_runtime_c/string_functions.h"
// Member `limbs`
#include "humanoid_msgs/msg/detail/limb_status__functions.h"

bool
humanoid_msgs__msg__HardwareStatus__init(humanoid_msgs__msg__HardwareStatus * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    humanoid_msgs__msg__HardwareStatus__fini(msg);
    return false;
  }
  // robot_name
  if (!rosidl_runtime_c__String__init(&msg->robot_name)) {
    humanoid_msgs__msg__HardwareStatus__fini(msg);
    return false;
  }
  // system_status
  // is_emergency_stopped
  // emergency_reason
  if (!rosidl_runtime_c__String__init(&msg->emergency_reason)) {
    humanoid_msgs__msg__HardwareStatus__fini(msg);
    return false;
  }
  // emergency_stop_count
  // last_fault_limb
  if (!rosidl_runtime_c__String__init(&msg->last_fault_limb)) {
    humanoid_msgs__msg__HardwareStatus__fini(msg);
    return false;
  }
  // last_fault_joint
  if (!rosidl_runtime_c__String__init(&msg->last_fault_joint)) {
    humanoid_msgs__msg__HardwareStatus__fini(msg);
    return false;
  }
  // last_fault_reason
  if (!rosidl_runtime_c__String__init(&msg->last_fault_reason)) {
    humanoid_msgs__msg__HardwareStatus__fini(msg);
    return false;
  }
  // limbs
  if (!humanoid_msgs__msg__LimbStatus__Sequence__init(&msg->limbs, 0)) {
    humanoid_msgs__msg__HardwareStatus__fini(msg);
    return false;
  }
  // total_joints
  // enabled_joints
  // fault_joints
  return true;
}

void
humanoid_msgs__msg__HardwareStatus__fini(humanoid_msgs__msg__HardwareStatus * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // robot_name
  rosidl_runtime_c__String__fini(&msg->robot_name);
  // system_status
  // is_emergency_stopped
  // emergency_reason
  rosidl_runtime_c__String__fini(&msg->emergency_reason);
  // emergency_stop_count
  // last_fault_limb
  rosidl_runtime_c__String__fini(&msg->last_fault_limb);
  // last_fault_joint
  rosidl_runtime_c__String__fini(&msg->last_fault_joint);
  // last_fault_reason
  rosidl_runtime_c__String__fini(&msg->last_fault_reason);
  // limbs
  humanoid_msgs__msg__LimbStatus__Sequence__fini(&msg->limbs);
  // total_joints
  // enabled_joints
  // fault_joints
}

bool
humanoid_msgs__msg__HardwareStatus__are_equal(const humanoid_msgs__msg__HardwareStatus * lhs, const humanoid_msgs__msg__HardwareStatus * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // robot_name
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->robot_name), &(rhs->robot_name)))
  {
    return false;
  }
  // system_status
  if (lhs->system_status != rhs->system_status) {
    return false;
  }
  // is_emergency_stopped
  if (lhs->is_emergency_stopped != rhs->is_emergency_stopped) {
    return false;
  }
  // emergency_reason
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->emergency_reason), &(rhs->emergency_reason)))
  {
    return false;
  }
  // emergency_stop_count
  if (lhs->emergency_stop_count != rhs->emergency_stop_count) {
    return false;
  }
  // last_fault_limb
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->last_fault_limb), &(rhs->last_fault_limb)))
  {
    return false;
  }
  // last_fault_joint
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->last_fault_joint), &(rhs->last_fault_joint)))
  {
    return false;
  }
  // last_fault_reason
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->last_fault_reason), &(rhs->last_fault_reason)))
  {
    return false;
  }
  // limbs
  if (!humanoid_msgs__msg__LimbStatus__Sequence__are_equal(
      &(lhs->limbs), &(rhs->limbs)))
  {
    return false;
  }
  // total_joints
  if (lhs->total_joints != rhs->total_joints) {
    return false;
  }
  // enabled_joints
  if (lhs->enabled_joints != rhs->enabled_joints) {
    return false;
  }
  // fault_joints
  if (lhs->fault_joints != rhs->fault_joints) {
    return false;
  }
  return true;
}

bool
humanoid_msgs__msg__HardwareStatus__copy(
  const humanoid_msgs__msg__HardwareStatus * input,
  humanoid_msgs__msg__HardwareStatus * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // robot_name
  if (!rosidl_runtime_c__String__copy(
      &(input->robot_name), &(output->robot_name)))
  {
    return false;
  }
  // system_status
  output->system_status = input->system_status;
  // is_emergency_stopped
  output->is_emergency_stopped = input->is_emergency_stopped;
  // emergency_reason
  if (!rosidl_runtime_c__String__copy(
      &(input->emergency_reason), &(output->emergency_reason)))
  {
    return false;
  }
  // emergency_stop_count
  output->emergency_stop_count = input->emergency_stop_count;
  // last_fault_limb
  if (!rosidl_runtime_c__String__copy(
      &(input->last_fault_limb), &(output->last_fault_limb)))
  {
    return false;
  }
  // last_fault_joint
  if (!rosidl_runtime_c__String__copy(
      &(input->last_fault_joint), &(output->last_fault_joint)))
  {
    return false;
  }
  // last_fault_reason
  if (!rosidl_runtime_c__String__copy(
      &(input->last_fault_reason), &(output->last_fault_reason)))
  {
    return false;
  }
  // limbs
  if (!humanoid_msgs__msg__LimbStatus__Sequence__copy(
      &(input->limbs), &(output->limbs)))
  {
    return false;
  }
  // total_joints
  output->total_joints = input->total_joints;
  // enabled_joints
  output->enabled_joints = input->enabled_joints;
  // fault_joints
  output->fault_joints = input->fault_joints;
  return true;
}

humanoid_msgs__msg__HardwareStatus *
humanoid_msgs__msg__HardwareStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__HardwareStatus * msg = (humanoid_msgs__msg__HardwareStatus *)allocator.allocate(sizeof(humanoid_msgs__msg__HardwareStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(humanoid_msgs__msg__HardwareStatus));
  bool success = humanoid_msgs__msg__HardwareStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
humanoid_msgs__msg__HardwareStatus__destroy(humanoid_msgs__msg__HardwareStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    humanoid_msgs__msg__HardwareStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
humanoid_msgs__msg__HardwareStatus__Sequence__init(humanoid_msgs__msg__HardwareStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__HardwareStatus * data = NULL;

  if (size) {
    data = (humanoid_msgs__msg__HardwareStatus *)allocator.zero_allocate(size, sizeof(humanoid_msgs__msg__HardwareStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = humanoid_msgs__msg__HardwareStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        humanoid_msgs__msg__HardwareStatus__fini(&data[i - 1]);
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
humanoid_msgs__msg__HardwareStatus__Sequence__fini(humanoid_msgs__msg__HardwareStatus__Sequence * array)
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
      humanoid_msgs__msg__HardwareStatus__fini(&array->data[i]);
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

humanoid_msgs__msg__HardwareStatus__Sequence *
humanoid_msgs__msg__HardwareStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__HardwareStatus__Sequence * array = (humanoid_msgs__msg__HardwareStatus__Sequence *)allocator.allocate(sizeof(humanoid_msgs__msg__HardwareStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = humanoid_msgs__msg__HardwareStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
humanoid_msgs__msg__HardwareStatus__Sequence__destroy(humanoid_msgs__msg__HardwareStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    humanoid_msgs__msg__HardwareStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
humanoid_msgs__msg__HardwareStatus__Sequence__are_equal(const humanoid_msgs__msg__HardwareStatus__Sequence * lhs, const humanoid_msgs__msg__HardwareStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!humanoid_msgs__msg__HardwareStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
humanoid_msgs__msg__HardwareStatus__Sequence__copy(
  const humanoid_msgs__msg__HardwareStatus__Sequence * input,
  humanoid_msgs__msg__HardwareStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(humanoid_msgs__msg__HardwareStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    humanoid_msgs__msg__HardwareStatus * data =
      (humanoid_msgs__msg__HardwareStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!humanoid_msgs__msg__HardwareStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          humanoid_msgs__msg__HardwareStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!humanoid_msgs__msg__HardwareStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}

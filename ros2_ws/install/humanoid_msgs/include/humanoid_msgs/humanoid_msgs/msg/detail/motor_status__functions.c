// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from humanoid_msgs:msg/MotorStatus.idl
// generated code does not contain a copyright notice
#include "humanoid_msgs/msg/detail/motor_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `joint_name`
// Member `error_message`
// Member `last_send_error_message`
#include "rosidl_runtime_c/string_functions.h"

bool
humanoid_msgs__msg__MotorStatus__init(humanoid_msgs__msg__MotorStatus * msg)
{
  if (!msg) {
    return false;
  }
  // joint_name
  if (!rosidl_runtime_c__String__init(&msg->joint_name)) {
    humanoid_msgs__msg__MotorStatus__fini(msg);
    return false;
  }
  // node_id
  // driver_status
  // position
  // velocity
  // effort
  // error_code
  // error_message
  if (!rosidl_runtime_c__String__init(&msg->error_message)) {
    humanoid_msgs__msg__MotorStatus__fini(msg);
    return false;
  }
  // tpdo_received
  // send_success_count
  // send_fail_count
  // last_send_ok
  // last_send_error_message
  if (!rosidl_runtime_c__String__init(&msg->last_send_error_message)) {
    humanoid_msgs__msg__MotorStatus__fini(msg);
    return false;
  }
  return true;
}

void
humanoid_msgs__msg__MotorStatus__fini(humanoid_msgs__msg__MotorStatus * msg)
{
  if (!msg) {
    return;
  }
  // joint_name
  rosidl_runtime_c__String__fini(&msg->joint_name);
  // node_id
  // driver_status
  // position
  // velocity
  // effort
  // error_code
  // error_message
  rosidl_runtime_c__String__fini(&msg->error_message);
  // tpdo_received
  // send_success_count
  // send_fail_count
  // last_send_ok
  // last_send_error_message
  rosidl_runtime_c__String__fini(&msg->last_send_error_message);
}

bool
humanoid_msgs__msg__MotorStatus__are_equal(const humanoid_msgs__msg__MotorStatus * lhs, const humanoid_msgs__msg__MotorStatus * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // joint_name
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->joint_name), &(rhs->joint_name)))
  {
    return false;
  }
  // node_id
  if (lhs->node_id != rhs->node_id) {
    return false;
  }
  // driver_status
  if (lhs->driver_status != rhs->driver_status) {
    return false;
  }
  // position
  if (lhs->position != rhs->position) {
    return false;
  }
  // velocity
  if (lhs->velocity != rhs->velocity) {
    return false;
  }
  // effort
  if (lhs->effort != rhs->effort) {
    return false;
  }
  // error_code
  if (lhs->error_code != rhs->error_code) {
    return false;
  }
  // error_message
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->error_message), &(rhs->error_message)))
  {
    return false;
  }
  // tpdo_received
  if (lhs->tpdo_received != rhs->tpdo_received) {
    return false;
  }
  // send_success_count
  if (lhs->send_success_count != rhs->send_success_count) {
    return false;
  }
  // send_fail_count
  if (lhs->send_fail_count != rhs->send_fail_count) {
    return false;
  }
  // last_send_ok
  if (lhs->last_send_ok != rhs->last_send_ok) {
    return false;
  }
  // last_send_error_message
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->last_send_error_message), &(rhs->last_send_error_message)))
  {
    return false;
  }
  return true;
}

bool
humanoid_msgs__msg__MotorStatus__copy(
  const humanoid_msgs__msg__MotorStatus * input,
  humanoid_msgs__msg__MotorStatus * output)
{
  if (!input || !output) {
    return false;
  }
  // joint_name
  if (!rosidl_runtime_c__String__copy(
      &(input->joint_name), &(output->joint_name)))
  {
    return false;
  }
  // node_id
  output->node_id = input->node_id;
  // driver_status
  output->driver_status = input->driver_status;
  // position
  output->position = input->position;
  // velocity
  output->velocity = input->velocity;
  // effort
  output->effort = input->effort;
  // error_code
  output->error_code = input->error_code;
  // error_message
  if (!rosidl_runtime_c__String__copy(
      &(input->error_message), &(output->error_message)))
  {
    return false;
  }
  // tpdo_received
  output->tpdo_received = input->tpdo_received;
  // send_success_count
  output->send_success_count = input->send_success_count;
  // send_fail_count
  output->send_fail_count = input->send_fail_count;
  // last_send_ok
  output->last_send_ok = input->last_send_ok;
  // last_send_error_message
  if (!rosidl_runtime_c__String__copy(
      &(input->last_send_error_message), &(output->last_send_error_message)))
  {
    return false;
  }
  return true;
}

humanoid_msgs__msg__MotorStatus *
humanoid_msgs__msg__MotorStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__MotorStatus * msg = (humanoid_msgs__msg__MotorStatus *)allocator.allocate(sizeof(humanoid_msgs__msg__MotorStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(humanoid_msgs__msg__MotorStatus));
  bool success = humanoid_msgs__msg__MotorStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
humanoid_msgs__msg__MotorStatus__destroy(humanoid_msgs__msg__MotorStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    humanoid_msgs__msg__MotorStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
humanoid_msgs__msg__MotorStatus__Sequence__init(humanoid_msgs__msg__MotorStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__MotorStatus * data = NULL;

  if (size) {
    data = (humanoid_msgs__msg__MotorStatus *)allocator.zero_allocate(size, sizeof(humanoid_msgs__msg__MotorStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = humanoid_msgs__msg__MotorStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        humanoid_msgs__msg__MotorStatus__fini(&data[i - 1]);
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
humanoid_msgs__msg__MotorStatus__Sequence__fini(humanoid_msgs__msg__MotorStatus__Sequence * array)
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
      humanoid_msgs__msg__MotorStatus__fini(&array->data[i]);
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

humanoid_msgs__msg__MotorStatus__Sequence *
humanoid_msgs__msg__MotorStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  humanoid_msgs__msg__MotorStatus__Sequence * array = (humanoid_msgs__msg__MotorStatus__Sequence *)allocator.allocate(sizeof(humanoid_msgs__msg__MotorStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = humanoid_msgs__msg__MotorStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
humanoid_msgs__msg__MotorStatus__Sequence__destroy(humanoid_msgs__msg__MotorStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    humanoid_msgs__msg__MotorStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
humanoid_msgs__msg__MotorStatus__Sequence__are_equal(const humanoid_msgs__msg__MotorStatus__Sequence * lhs, const humanoid_msgs__msg__MotorStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!humanoid_msgs__msg__MotorStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
humanoid_msgs__msg__MotorStatus__Sequence__copy(
  const humanoid_msgs__msg__MotorStatus__Sequence * input,
  humanoid_msgs__msg__MotorStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(humanoid_msgs__msg__MotorStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    humanoid_msgs__msg__MotorStatus * data =
      (humanoid_msgs__msg__MotorStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!humanoid_msgs__msg__MotorStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          humanoid_msgs__msg__MotorStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!humanoid_msgs__msg__MotorStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}

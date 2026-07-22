// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from humanoid_msgs:msg/LimbStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__FUNCTIONS_H_
#define HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "humanoid_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "humanoid_msgs/msg/detail/limb_status__struct.h"

/// Initialize msg/LimbStatus message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * humanoid_msgs__msg__LimbStatus
 * )) before or use
 * humanoid_msgs__msg__LimbStatus__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
bool
humanoid_msgs__msg__LimbStatus__init(humanoid_msgs__msg__LimbStatus * msg);

/// Finalize msg/LimbStatus message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
void
humanoid_msgs__msg__LimbStatus__fini(humanoid_msgs__msg__LimbStatus * msg);

/// Create msg/LimbStatus message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * humanoid_msgs__msg__LimbStatus__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
humanoid_msgs__msg__LimbStatus *
humanoid_msgs__msg__LimbStatus__create();

/// Destroy msg/LimbStatus message.
/**
 * It calls
 * humanoid_msgs__msg__LimbStatus__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
void
humanoid_msgs__msg__LimbStatus__destroy(humanoid_msgs__msg__LimbStatus * msg);

/// Check for msg/LimbStatus message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
bool
humanoid_msgs__msg__LimbStatus__are_equal(const humanoid_msgs__msg__LimbStatus * lhs, const humanoid_msgs__msg__LimbStatus * rhs);

/// Copy a msg/LimbStatus message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
bool
humanoid_msgs__msg__LimbStatus__copy(
  const humanoid_msgs__msg__LimbStatus * input,
  humanoid_msgs__msg__LimbStatus * output);

/// Initialize array of msg/LimbStatus messages.
/**
 * It allocates the memory for the number of elements and calls
 * humanoid_msgs__msg__LimbStatus__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
bool
humanoid_msgs__msg__LimbStatus__Sequence__init(humanoid_msgs__msg__LimbStatus__Sequence * array, size_t size);

/// Finalize array of msg/LimbStatus messages.
/**
 * It calls
 * humanoid_msgs__msg__LimbStatus__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
void
humanoid_msgs__msg__LimbStatus__Sequence__fini(humanoid_msgs__msg__LimbStatus__Sequence * array);

/// Create array of msg/LimbStatus messages.
/**
 * It allocates the memory for the array and calls
 * humanoid_msgs__msg__LimbStatus__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
humanoid_msgs__msg__LimbStatus__Sequence *
humanoid_msgs__msg__LimbStatus__Sequence__create(size_t size);

/// Destroy array of msg/LimbStatus messages.
/**
 * It calls
 * humanoid_msgs__msg__LimbStatus__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
void
humanoid_msgs__msg__LimbStatus__Sequence__destroy(humanoid_msgs__msg__LimbStatus__Sequence * array);

/// Check for msg/LimbStatus message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
bool
humanoid_msgs__msg__LimbStatus__Sequence__are_equal(const humanoid_msgs__msg__LimbStatus__Sequence * lhs, const humanoid_msgs__msg__LimbStatus__Sequence * rhs);

/// Copy an array of msg/LimbStatus messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_humanoid_msgs
bool
humanoid_msgs__msg__LimbStatus__Sequence__copy(
  const humanoid_msgs__msg__LimbStatus__Sequence * input,
  humanoid_msgs__msg__LimbStatus__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__FUNCTIONS_H_

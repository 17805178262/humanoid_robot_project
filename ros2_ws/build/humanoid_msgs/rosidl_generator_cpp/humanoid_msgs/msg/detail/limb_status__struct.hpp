// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from humanoid_msgs:msg/LimbStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__STRUCT_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'motors'
#include "humanoid_msgs/msg/detail/motor_status__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__humanoid_msgs__msg__LimbStatus __attribute__((deprecated))
#else
# define DEPRECATED__humanoid_msgs__msg__LimbStatus __declspec(deprecated)
#endif

namespace humanoid_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct LimbStatus_
{
  using Type = LimbStatus_<ContainerAllocator>;

  explicit LimbStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->limb_name = "";
      this->limb_status = 0;
      this->is_enabled = false;
      this->has_fault = false;
      this->has_communication_timeout = false;
      this->is_emergency_stopped = false;
      this->emergency_stop_count = 0ull;
      this->last_failed_joint = "";
      this->last_failure_reason = "";
    }
  }

  explicit LimbStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : limb_name(_alloc),
    last_failed_joint(_alloc),
    last_failure_reason(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->limb_name = "";
      this->limb_status = 0;
      this->is_enabled = false;
      this->has_fault = false;
      this->has_communication_timeout = false;
      this->is_emergency_stopped = false;
      this->emergency_stop_count = 0ull;
      this->last_failed_joint = "";
      this->last_failure_reason = "";
    }
  }

  // field types and members
  using _limb_name_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _limb_name_type limb_name;
  using _limb_status_type =
    uint8_t;
  _limb_status_type limb_status;
  using _is_enabled_type =
    bool;
  _is_enabled_type is_enabled;
  using _has_fault_type =
    bool;
  _has_fault_type has_fault;
  using _has_communication_timeout_type =
    bool;
  _has_communication_timeout_type has_communication_timeout;
  using _is_emergency_stopped_type =
    bool;
  _is_emergency_stopped_type is_emergency_stopped;
  using _emergency_stop_count_type =
    uint64_t;
  _emergency_stop_count_type emergency_stop_count;
  using _motors_type =
    std::vector<humanoid_msgs::msg::MotorStatus_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<humanoid_msgs::msg::MotorStatus_<ContainerAllocator>>>;
  _motors_type motors;
  using _last_failed_joint_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _last_failed_joint_type last_failed_joint;
  using _last_failure_reason_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _last_failure_reason_type last_failure_reason;

  // setters for named parameter idiom
  Type & set__limb_name(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->limb_name = _arg;
    return *this;
  }
  Type & set__limb_status(
    const uint8_t & _arg)
  {
    this->limb_status = _arg;
    return *this;
  }
  Type & set__is_enabled(
    const bool & _arg)
  {
    this->is_enabled = _arg;
    return *this;
  }
  Type & set__has_fault(
    const bool & _arg)
  {
    this->has_fault = _arg;
    return *this;
  }
  Type & set__has_communication_timeout(
    const bool & _arg)
  {
    this->has_communication_timeout = _arg;
    return *this;
  }
  Type & set__is_emergency_stopped(
    const bool & _arg)
  {
    this->is_emergency_stopped = _arg;
    return *this;
  }
  Type & set__emergency_stop_count(
    const uint64_t & _arg)
  {
    this->emergency_stop_count = _arg;
    return *this;
  }
  Type & set__motors(
    const std::vector<humanoid_msgs::msg::MotorStatus_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<humanoid_msgs::msg::MotorStatus_<ContainerAllocator>>> & _arg)
  {
    this->motors = _arg;
    return *this;
  }
  Type & set__last_failed_joint(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->last_failed_joint = _arg;
    return *this;
  }
  Type & set__last_failure_reason(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->last_failure_reason = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t LIMB_UNINITIALIZED =
    0u;
  static constexpr uint8_t LIMB_OK =
    1u;
  static constexpr uint8_t LIMB_FAULT =
    2u;
  static constexpr uint8_t LIMB_EMERGENCY_STOP =
    3u;

  // pointer types
  using RawPtr =
    humanoid_msgs::msg::LimbStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const humanoid_msgs::msg::LimbStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<humanoid_msgs::msg::LimbStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<humanoid_msgs::msg::LimbStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      humanoid_msgs::msg::LimbStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<humanoid_msgs::msg::LimbStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      humanoid_msgs::msg::LimbStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<humanoid_msgs::msg::LimbStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<humanoid_msgs::msg::LimbStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<humanoid_msgs::msg::LimbStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__humanoid_msgs__msg__LimbStatus
    std::shared_ptr<humanoid_msgs::msg::LimbStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__humanoid_msgs__msg__LimbStatus
    std::shared_ptr<humanoid_msgs::msg::LimbStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const LimbStatus_ & other) const
  {
    if (this->limb_name != other.limb_name) {
      return false;
    }
    if (this->limb_status != other.limb_status) {
      return false;
    }
    if (this->is_enabled != other.is_enabled) {
      return false;
    }
    if (this->has_fault != other.has_fault) {
      return false;
    }
    if (this->has_communication_timeout != other.has_communication_timeout) {
      return false;
    }
    if (this->is_emergency_stopped != other.is_emergency_stopped) {
      return false;
    }
    if (this->emergency_stop_count != other.emergency_stop_count) {
      return false;
    }
    if (this->motors != other.motors) {
      return false;
    }
    if (this->last_failed_joint != other.last_failed_joint) {
      return false;
    }
    if (this->last_failure_reason != other.last_failure_reason) {
      return false;
    }
    return true;
  }
  bool operator!=(const LimbStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct LimbStatus_

// alias to use template instance with default allocator
using LimbStatus =
  humanoid_msgs::msg::LimbStatus_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t LimbStatus_<ContainerAllocator>::LIMB_UNINITIALIZED;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t LimbStatus_<ContainerAllocator>::LIMB_OK;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t LimbStatus_<ContainerAllocator>::LIMB_FAULT;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t LimbStatus_<ContainerAllocator>::LIMB_EMERGENCY_STOP;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace humanoid_msgs

#endif  // HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__STRUCT_HPP_

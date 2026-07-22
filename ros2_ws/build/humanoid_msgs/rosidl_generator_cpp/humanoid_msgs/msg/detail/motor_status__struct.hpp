// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from humanoid_msgs:msg/MotorStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__STRUCT_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__humanoid_msgs__msg__MotorStatus __attribute__((deprecated))
#else
# define DEPRECATED__humanoid_msgs__msg__MotorStatus __declspec(deprecated)
#endif

namespace humanoid_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct MotorStatus_
{
  using Type = MotorStatus_<ContainerAllocator>;

  explicit MotorStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->joint_name = "";
      this->node_id = 0;
      this->driver_status = 0;
      this->position = 0.0;
      this->velocity = 0.0;
      this->effort = 0.0;
      this->error_code = 0;
      this->error_message = "";
      this->tpdo_received = false;
      this->send_success_count = 0ull;
      this->send_fail_count = 0ull;
      this->last_send_ok = false;
      this->last_send_error_message = "";
    }
  }

  explicit MotorStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : joint_name(_alloc),
    error_message(_alloc),
    last_send_error_message(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->joint_name = "";
      this->node_id = 0;
      this->driver_status = 0;
      this->position = 0.0;
      this->velocity = 0.0;
      this->effort = 0.0;
      this->error_code = 0;
      this->error_message = "";
      this->tpdo_received = false;
      this->send_success_count = 0ull;
      this->send_fail_count = 0ull;
      this->last_send_ok = false;
      this->last_send_error_message = "";
    }
  }

  // field types and members
  using _joint_name_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _joint_name_type joint_name;
  using _node_id_type =
    uint8_t;
  _node_id_type node_id;
  using _driver_status_type =
    uint8_t;
  _driver_status_type driver_status;
  using _position_type =
    double;
  _position_type position;
  using _velocity_type =
    double;
  _velocity_type velocity;
  using _effort_type =
    double;
  _effort_type effort;
  using _error_code_type =
    uint16_t;
  _error_code_type error_code;
  using _error_message_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _error_message_type error_message;
  using _tpdo_received_type =
    bool;
  _tpdo_received_type tpdo_received;
  using _send_success_count_type =
    uint64_t;
  _send_success_count_type send_success_count;
  using _send_fail_count_type =
    uint64_t;
  _send_fail_count_type send_fail_count;
  using _last_send_ok_type =
    bool;
  _last_send_ok_type last_send_ok;
  using _last_send_error_message_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _last_send_error_message_type last_send_error_message;

  // setters for named parameter idiom
  Type & set__joint_name(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->joint_name = _arg;
    return *this;
  }
  Type & set__node_id(
    const uint8_t & _arg)
  {
    this->node_id = _arg;
    return *this;
  }
  Type & set__driver_status(
    const uint8_t & _arg)
  {
    this->driver_status = _arg;
    return *this;
  }
  Type & set__position(
    const double & _arg)
  {
    this->position = _arg;
    return *this;
  }
  Type & set__velocity(
    const double & _arg)
  {
    this->velocity = _arg;
    return *this;
  }
  Type & set__effort(
    const double & _arg)
  {
    this->effort = _arg;
    return *this;
  }
  Type & set__error_code(
    const uint16_t & _arg)
  {
    this->error_code = _arg;
    return *this;
  }
  Type & set__error_message(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->error_message = _arg;
    return *this;
  }
  Type & set__tpdo_received(
    const bool & _arg)
  {
    this->tpdo_received = _arg;
    return *this;
  }
  Type & set__send_success_count(
    const uint64_t & _arg)
  {
    this->send_success_count = _arg;
    return *this;
  }
  Type & set__send_fail_count(
    const uint64_t & _arg)
  {
    this->send_fail_count = _arg;
    return *this;
  }
  Type & set__last_send_ok(
    const bool & _arg)
  {
    this->last_send_ok = _arg;
    return *this;
  }
  Type & set__last_send_error_message(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->last_send_error_message = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t DRIVER_UNINITIALIZED =
    0u;
  static constexpr uint8_t DRIVER_OFFLINE =
    1u;
  static constexpr uint8_t DRIVER_ONLINE =
    2u;
  static constexpr uint8_t DRIVER_FAULT =
    3u;
  static constexpr uint8_t DRIVER_ENABLED =
    4u;
  static constexpr uint8_t DRIVER_RUNNING =
    5u;

  // pointer types
  using RawPtr =
    humanoid_msgs::msg::MotorStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const humanoid_msgs::msg::MotorStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<humanoid_msgs::msg::MotorStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<humanoid_msgs::msg::MotorStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      humanoid_msgs::msg::MotorStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<humanoid_msgs::msg::MotorStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      humanoid_msgs::msg::MotorStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<humanoid_msgs::msg::MotorStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<humanoid_msgs::msg::MotorStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<humanoid_msgs::msg::MotorStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__humanoid_msgs__msg__MotorStatus
    std::shared_ptr<humanoid_msgs::msg::MotorStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__humanoid_msgs__msg__MotorStatus
    std::shared_ptr<humanoid_msgs::msg::MotorStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const MotorStatus_ & other) const
  {
    if (this->joint_name != other.joint_name) {
      return false;
    }
    if (this->node_id != other.node_id) {
      return false;
    }
    if (this->driver_status != other.driver_status) {
      return false;
    }
    if (this->position != other.position) {
      return false;
    }
    if (this->velocity != other.velocity) {
      return false;
    }
    if (this->effort != other.effort) {
      return false;
    }
    if (this->error_code != other.error_code) {
      return false;
    }
    if (this->error_message != other.error_message) {
      return false;
    }
    if (this->tpdo_received != other.tpdo_received) {
      return false;
    }
    if (this->send_success_count != other.send_success_count) {
      return false;
    }
    if (this->send_fail_count != other.send_fail_count) {
      return false;
    }
    if (this->last_send_ok != other.last_send_ok) {
      return false;
    }
    if (this->last_send_error_message != other.last_send_error_message) {
      return false;
    }
    return true;
  }
  bool operator!=(const MotorStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct MotorStatus_

// alias to use template instance with default allocator
using MotorStatus =
  humanoid_msgs::msg::MotorStatus_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MotorStatus_<ContainerAllocator>::DRIVER_UNINITIALIZED;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MotorStatus_<ContainerAllocator>::DRIVER_OFFLINE;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MotorStatus_<ContainerAllocator>::DRIVER_ONLINE;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MotorStatus_<ContainerAllocator>::DRIVER_FAULT;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MotorStatus_<ContainerAllocator>::DRIVER_ENABLED;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MotorStatus_<ContainerAllocator>::DRIVER_RUNNING;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace humanoid_msgs

#endif  // HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__STRUCT_HPP_

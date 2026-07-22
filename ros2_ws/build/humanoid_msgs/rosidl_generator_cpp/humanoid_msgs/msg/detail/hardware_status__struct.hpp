// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from humanoid_msgs:msg/HardwareStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__STRUCT_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'limbs'
#include "humanoid_msgs/msg/detail/limb_status__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__humanoid_msgs__msg__HardwareStatus __attribute__((deprecated))
#else
# define DEPRECATED__humanoid_msgs__msg__HardwareStatus __declspec(deprecated)
#endif

namespace humanoid_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct HardwareStatus_
{
  using Type = HardwareStatus_<ContainerAllocator>;

  explicit HardwareStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->robot_name = "";
      this->system_status = 0;
      this->is_emergency_stopped = false;
      this->emergency_reason = "";
      this->emergency_stop_count = 0ull;
      this->last_fault_limb = "";
      this->last_fault_joint = "";
      this->last_fault_reason = "";
      this->total_joints = 0ul;
      this->enabled_joints = 0ul;
      this->fault_joints = 0ul;
    }
  }

  explicit HardwareStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    robot_name(_alloc),
    emergency_reason(_alloc),
    last_fault_limb(_alloc),
    last_fault_joint(_alloc),
    last_fault_reason(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->robot_name = "";
      this->system_status = 0;
      this->is_emergency_stopped = false;
      this->emergency_reason = "";
      this->emergency_stop_count = 0ull;
      this->last_fault_limb = "";
      this->last_fault_joint = "";
      this->last_fault_reason = "";
      this->total_joints = 0ul;
      this->enabled_joints = 0ul;
      this->fault_joints = 0ul;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _robot_name_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _robot_name_type robot_name;
  using _system_status_type =
    uint8_t;
  _system_status_type system_status;
  using _is_emergency_stopped_type =
    bool;
  _is_emergency_stopped_type is_emergency_stopped;
  using _emergency_reason_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _emergency_reason_type emergency_reason;
  using _emergency_stop_count_type =
    uint64_t;
  _emergency_stop_count_type emergency_stop_count;
  using _last_fault_limb_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _last_fault_limb_type last_fault_limb;
  using _last_fault_joint_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _last_fault_joint_type last_fault_joint;
  using _last_fault_reason_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _last_fault_reason_type last_fault_reason;
  using _limbs_type =
    std::vector<humanoid_msgs::msg::LimbStatus_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<humanoid_msgs::msg::LimbStatus_<ContainerAllocator>>>;
  _limbs_type limbs;
  using _total_joints_type =
    uint32_t;
  _total_joints_type total_joints;
  using _enabled_joints_type =
    uint32_t;
  _enabled_joints_type enabled_joints;
  using _fault_joints_type =
    uint32_t;
  _fault_joints_type fault_joints;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__robot_name(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->robot_name = _arg;
    return *this;
  }
  Type & set__system_status(
    const uint8_t & _arg)
  {
    this->system_status = _arg;
    return *this;
  }
  Type & set__is_emergency_stopped(
    const bool & _arg)
  {
    this->is_emergency_stopped = _arg;
    return *this;
  }
  Type & set__emergency_reason(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->emergency_reason = _arg;
    return *this;
  }
  Type & set__emergency_stop_count(
    const uint64_t & _arg)
  {
    this->emergency_stop_count = _arg;
    return *this;
  }
  Type & set__last_fault_limb(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->last_fault_limb = _arg;
    return *this;
  }
  Type & set__last_fault_joint(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->last_fault_joint = _arg;
    return *this;
  }
  Type & set__last_fault_reason(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->last_fault_reason = _arg;
    return *this;
  }
  Type & set__limbs(
    const std::vector<humanoid_msgs::msg::LimbStatus_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<humanoid_msgs::msg::LimbStatus_<ContainerAllocator>>> & _arg)
  {
    this->limbs = _arg;
    return *this;
  }
  Type & set__total_joints(
    const uint32_t & _arg)
  {
    this->total_joints = _arg;
    return *this;
  }
  Type & set__enabled_joints(
    const uint32_t & _arg)
  {
    this->enabled_joints = _arg;
    return *this;
  }
  Type & set__fault_joints(
    const uint32_t & _arg)
  {
    this->fault_joints = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t SYSTEM_UNINITIALIZED =
    0u;
  static constexpr uint8_t SYSTEM_OK =
    1u;
  static constexpr uint8_t SYSTEM_DEGRADED =
    2u;
  static constexpr uint8_t SYSTEM_EMERGENCY_STOP =
    3u;
  static constexpr uint8_t SYSTEM_FAULT =
    4u;

  // pointer types
  using RawPtr =
    humanoid_msgs::msg::HardwareStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const humanoid_msgs::msg::HardwareStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<humanoid_msgs::msg::HardwareStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<humanoid_msgs::msg::HardwareStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      humanoid_msgs::msg::HardwareStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<humanoid_msgs::msg::HardwareStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      humanoid_msgs::msg::HardwareStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<humanoid_msgs::msg::HardwareStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<humanoid_msgs::msg::HardwareStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<humanoid_msgs::msg::HardwareStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__humanoid_msgs__msg__HardwareStatus
    std::shared_ptr<humanoid_msgs::msg::HardwareStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__humanoid_msgs__msg__HardwareStatus
    std::shared_ptr<humanoid_msgs::msg::HardwareStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const HardwareStatus_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->robot_name != other.robot_name) {
      return false;
    }
    if (this->system_status != other.system_status) {
      return false;
    }
    if (this->is_emergency_stopped != other.is_emergency_stopped) {
      return false;
    }
    if (this->emergency_reason != other.emergency_reason) {
      return false;
    }
    if (this->emergency_stop_count != other.emergency_stop_count) {
      return false;
    }
    if (this->last_fault_limb != other.last_fault_limb) {
      return false;
    }
    if (this->last_fault_joint != other.last_fault_joint) {
      return false;
    }
    if (this->last_fault_reason != other.last_fault_reason) {
      return false;
    }
    if (this->limbs != other.limbs) {
      return false;
    }
    if (this->total_joints != other.total_joints) {
      return false;
    }
    if (this->enabled_joints != other.enabled_joints) {
      return false;
    }
    if (this->fault_joints != other.fault_joints) {
      return false;
    }
    return true;
  }
  bool operator!=(const HardwareStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct HardwareStatus_

// alias to use template instance with default allocator
using HardwareStatus =
  humanoid_msgs::msg::HardwareStatus_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t HardwareStatus_<ContainerAllocator>::SYSTEM_UNINITIALIZED;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t HardwareStatus_<ContainerAllocator>::SYSTEM_OK;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t HardwareStatus_<ContainerAllocator>::SYSTEM_DEGRADED;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t HardwareStatus_<ContainerAllocator>::SYSTEM_EMERGENCY_STOP;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t HardwareStatus_<ContainerAllocator>::SYSTEM_FAULT;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace humanoid_msgs

#endif  // HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__STRUCT_HPP_

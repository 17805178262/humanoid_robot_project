// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from humanoid_msgs:msg/HardwareStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__BUILDER_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "humanoid_msgs/msg/detail/hardware_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace humanoid_msgs
{

namespace msg
{

namespace builder
{

class Init_HardwareStatus_fault_joints
{
public:
  explicit Init_HardwareStatus_fault_joints(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  ::humanoid_msgs::msg::HardwareStatus fault_joints(::humanoid_msgs::msg::HardwareStatus::_fault_joints_type arg)
  {
    msg_.fault_joints = std::move(arg);
    return std::move(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_enabled_joints
{
public:
  explicit Init_HardwareStatus_enabled_joints(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_fault_joints enabled_joints(::humanoid_msgs::msg::HardwareStatus::_enabled_joints_type arg)
  {
    msg_.enabled_joints = std::move(arg);
    return Init_HardwareStatus_fault_joints(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_total_joints
{
public:
  explicit Init_HardwareStatus_total_joints(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_enabled_joints total_joints(::humanoid_msgs::msg::HardwareStatus::_total_joints_type arg)
  {
    msg_.total_joints = std::move(arg);
    return Init_HardwareStatus_enabled_joints(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_limbs
{
public:
  explicit Init_HardwareStatus_limbs(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_total_joints limbs(::humanoid_msgs::msg::HardwareStatus::_limbs_type arg)
  {
    msg_.limbs = std::move(arg);
    return Init_HardwareStatus_total_joints(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_last_fault_reason
{
public:
  explicit Init_HardwareStatus_last_fault_reason(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_limbs last_fault_reason(::humanoid_msgs::msg::HardwareStatus::_last_fault_reason_type arg)
  {
    msg_.last_fault_reason = std::move(arg);
    return Init_HardwareStatus_limbs(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_last_fault_joint
{
public:
  explicit Init_HardwareStatus_last_fault_joint(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_last_fault_reason last_fault_joint(::humanoid_msgs::msg::HardwareStatus::_last_fault_joint_type arg)
  {
    msg_.last_fault_joint = std::move(arg);
    return Init_HardwareStatus_last_fault_reason(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_last_fault_limb
{
public:
  explicit Init_HardwareStatus_last_fault_limb(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_last_fault_joint last_fault_limb(::humanoid_msgs::msg::HardwareStatus::_last_fault_limb_type arg)
  {
    msg_.last_fault_limb = std::move(arg);
    return Init_HardwareStatus_last_fault_joint(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_emergency_stop_count
{
public:
  explicit Init_HardwareStatus_emergency_stop_count(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_last_fault_limb emergency_stop_count(::humanoid_msgs::msg::HardwareStatus::_emergency_stop_count_type arg)
  {
    msg_.emergency_stop_count = std::move(arg);
    return Init_HardwareStatus_last_fault_limb(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_emergency_reason
{
public:
  explicit Init_HardwareStatus_emergency_reason(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_emergency_stop_count emergency_reason(::humanoid_msgs::msg::HardwareStatus::_emergency_reason_type arg)
  {
    msg_.emergency_reason = std::move(arg);
    return Init_HardwareStatus_emergency_stop_count(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_is_emergency_stopped
{
public:
  explicit Init_HardwareStatus_is_emergency_stopped(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_emergency_reason is_emergency_stopped(::humanoid_msgs::msg::HardwareStatus::_is_emergency_stopped_type arg)
  {
    msg_.is_emergency_stopped = std::move(arg);
    return Init_HardwareStatus_emergency_reason(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_system_status
{
public:
  explicit Init_HardwareStatus_system_status(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_is_emergency_stopped system_status(::humanoid_msgs::msg::HardwareStatus::_system_status_type arg)
  {
    msg_.system_status = std::move(arg);
    return Init_HardwareStatus_is_emergency_stopped(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_robot_name
{
public:
  explicit Init_HardwareStatus_robot_name(::humanoid_msgs::msg::HardwareStatus & msg)
  : msg_(msg)
  {}
  Init_HardwareStatus_system_status robot_name(::humanoid_msgs::msg::HardwareStatus::_robot_name_type arg)
  {
    msg_.robot_name = std::move(arg);
    return Init_HardwareStatus_system_status(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

class Init_HardwareStatus_header
{
public:
  Init_HardwareStatus_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_HardwareStatus_robot_name header(::humanoid_msgs::msg::HardwareStatus::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_HardwareStatus_robot_name(msg_);
  }

private:
  ::humanoid_msgs::msg::HardwareStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::humanoid_msgs::msg::HardwareStatus>()
{
  return humanoid_msgs::msg::builder::Init_HardwareStatus_header();
}

}  // namespace humanoid_msgs

#endif  // HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__BUILDER_HPP_

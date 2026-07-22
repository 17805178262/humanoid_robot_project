// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from humanoid_msgs:msg/LimbStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__BUILDER_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "humanoid_msgs/msg/detail/limb_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace humanoid_msgs
{

namespace msg
{

namespace builder
{

class Init_LimbStatus_last_failure_reason
{
public:
  explicit Init_LimbStatus_last_failure_reason(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  ::humanoid_msgs::msg::LimbStatus last_failure_reason(::humanoid_msgs::msg::LimbStatus::_last_failure_reason_type arg)
  {
    msg_.last_failure_reason = std::move(arg);
    return std::move(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_last_failed_joint
{
public:
  explicit Init_LimbStatus_last_failed_joint(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  Init_LimbStatus_last_failure_reason last_failed_joint(::humanoid_msgs::msg::LimbStatus::_last_failed_joint_type arg)
  {
    msg_.last_failed_joint = std::move(arg);
    return Init_LimbStatus_last_failure_reason(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_motors
{
public:
  explicit Init_LimbStatus_motors(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  Init_LimbStatus_last_failed_joint motors(::humanoid_msgs::msg::LimbStatus::_motors_type arg)
  {
    msg_.motors = std::move(arg);
    return Init_LimbStatus_last_failed_joint(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_emergency_stop_count
{
public:
  explicit Init_LimbStatus_emergency_stop_count(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  Init_LimbStatus_motors emergency_stop_count(::humanoid_msgs::msg::LimbStatus::_emergency_stop_count_type arg)
  {
    msg_.emergency_stop_count = std::move(arg);
    return Init_LimbStatus_motors(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_is_emergency_stopped
{
public:
  explicit Init_LimbStatus_is_emergency_stopped(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  Init_LimbStatus_emergency_stop_count is_emergency_stopped(::humanoid_msgs::msg::LimbStatus::_is_emergency_stopped_type arg)
  {
    msg_.is_emergency_stopped = std::move(arg);
    return Init_LimbStatus_emergency_stop_count(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_has_communication_timeout
{
public:
  explicit Init_LimbStatus_has_communication_timeout(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  Init_LimbStatus_is_emergency_stopped has_communication_timeout(::humanoid_msgs::msg::LimbStatus::_has_communication_timeout_type arg)
  {
    msg_.has_communication_timeout = std::move(arg);
    return Init_LimbStatus_is_emergency_stopped(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_has_fault
{
public:
  explicit Init_LimbStatus_has_fault(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  Init_LimbStatus_has_communication_timeout has_fault(::humanoid_msgs::msg::LimbStatus::_has_fault_type arg)
  {
    msg_.has_fault = std::move(arg);
    return Init_LimbStatus_has_communication_timeout(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_is_enabled
{
public:
  explicit Init_LimbStatus_is_enabled(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  Init_LimbStatus_has_fault is_enabled(::humanoid_msgs::msg::LimbStatus::_is_enabled_type arg)
  {
    msg_.is_enabled = std::move(arg);
    return Init_LimbStatus_has_fault(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_limb_status
{
public:
  explicit Init_LimbStatus_limb_status(::humanoid_msgs::msg::LimbStatus & msg)
  : msg_(msg)
  {}
  Init_LimbStatus_is_enabled limb_status(::humanoid_msgs::msg::LimbStatus::_limb_status_type arg)
  {
    msg_.limb_status = std::move(arg);
    return Init_LimbStatus_is_enabled(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

class Init_LimbStatus_limb_name
{
public:
  Init_LimbStatus_limb_name()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_LimbStatus_limb_status limb_name(::humanoid_msgs::msg::LimbStatus::_limb_name_type arg)
  {
    msg_.limb_name = std::move(arg);
    return Init_LimbStatus_limb_status(msg_);
  }

private:
  ::humanoid_msgs::msg::LimbStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::humanoid_msgs::msg::LimbStatus>()
{
  return humanoid_msgs::msg::builder::Init_LimbStatus_limb_name();
}

}  // namespace humanoid_msgs

#endif  // HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__BUILDER_HPP_

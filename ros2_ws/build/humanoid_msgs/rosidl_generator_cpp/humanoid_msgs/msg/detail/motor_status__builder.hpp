// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from humanoid_msgs:msg/MotorStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__BUILDER_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "humanoid_msgs/msg/detail/motor_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace humanoid_msgs
{

namespace msg
{

namespace builder
{

class Init_MotorStatus_last_send_error_message
{
public:
  explicit Init_MotorStatus_last_send_error_message(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  ::humanoid_msgs::msg::MotorStatus last_send_error_message(::humanoid_msgs::msg::MotorStatus::_last_send_error_message_type arg)
  {
    msg_.last_send_error_message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_last_send_ok
{
public:
  explicit Init_MotorStatus_last_send_ok(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_last_send_error_message last_send_ok(::humanoid_msgs::msg::MotorStatus::_last_send_ok_type arg)
  {
    msg_.last_send_ok = std::move(arg);
    return Init_MotorStatus_last_send_error_message(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_send_fail_count
{
public:
  explicit Init_MotorStatus_send_fail_count(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_last_send_ok send_fail_count(::humanoid_msgs::msg::MotorStatus::_send_fail_count_type arg)
  {
    msg_.send_fail_count = std::move(arg);
    return Init_MotorStatus_last_send_ok(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_send_success_count
{
public:
  explicit Init_MotorStatus_send_success_count(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_send_fail_count send_success_count(::humanoid_msgs::msg::MotorStatus::_send_success_count_type arg)
  {
    msg_.send_success_count = std::move(arg);
    return Init_MotorStatus_send_fail_count(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_tpdo_received
{
public:
  explicit Init_MotorStatus_tpdo_received(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_send_success_count tpdo_received(::humanoid_msgs::msg::MotorStatus::_tpdo_received_type arg)
  {
    msg_.tpdo_received = std::move(arg);
    return Init_MotorStatus_send_success_count(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_error_message
{
public:
  explicit Init_MotorStatus_error_message(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_tpdo_received error_message(::humanoid_msgs::msg::MotorStatus::_error_message_type arg)
  {
    msg_.error_message = std::move(arg);
    return Init_MotorStatus_tpdo_received(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_error_code
{
public:
  explicit Init_MotorStatus_error_code(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_error_message error_code(::humanoid_msgs::msg::MotorStatus::_error_code_type arg)
  {
    msg_.error_code = std::move(arg);
    return Init_MotorStatus_error_message(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_effort
{
public:
  explicit Init_MotorStatus_effort(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_error_code effort(::humanoid_msgs::msg::MotorStatus::_effort_type arg)
  {
    msg_.effort = std::move(arg);
    return Init_MotorStatus_error_code(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_velocity
{
public:
  explicit Init_MotorStatus_velocity(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_effort velocity(::humanoid_msgs::msg::MotorStatus::_velocity_type arg)
  {
    msg_.velocity = std::move(arg);
    return Init_MotorStatus_effort(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_position
{
public:
  explicit Init_MotorStatus_position(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_velocity position(::humanoid_msgs::msg::MotorStatus::_position_type arg)
  {
    msg_.position = std::move(arg);
    return Init_MotorStatus_velocity(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_driver_status
{
public:
  explicit Init_MotorStatus_driver_status(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_position driver_status(::humanoid_msgs::msg::MotorStatus::_driver_status_type arg)
  {
    msg_.driver_status = std::move(arg);
    return Init_MotorStatus_position(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_node_id
{
public:
  explicit Init_MotorStatus_node_id(::humanoid_msgs::msg::MotorStatus & msg)
  : msg_(msg)
  {}
  Init_MotorStatus_driver_status node_id(::humanoid_msgs::msg::MotorStatus::_node_id_type arg)
  {
    msg_.node_id = std::move(arg);
    return Init_MotorStatus_driver_status(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

class Init_MotorStatus_joint_name
{
public:
  Init_MotorStatus_joint_name()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MotorStatus_node_id joint_name(::humanoid_msgs::msg::MotorStatus::_joint_name_type arg)
  {
    msg_.joint_name = std::move(arg);
    return Init_MotorStatus_node_id(msg_);
  }

private:
  ::humanoid_msgs::msg::MotorStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::humanoid_msgs::msg::MotorStatus>()
{
  return humanoid_msgs::msg::builder::Init_MotorStatus_joint_name();
}

}  // namespace humanoid_msgs

#endif  // HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__BUILDER_HPP_

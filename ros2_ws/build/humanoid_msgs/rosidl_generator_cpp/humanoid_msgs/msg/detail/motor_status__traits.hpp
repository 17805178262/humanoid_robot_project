// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from humanoid_msgs:msg/MotorStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__TRAITS_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "humanoid_msgs/msg/detail/motor_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace humanoid_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const MotorStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: joint_name
  {
    out << "joint_name: ";
    rosidl_generator_traits::value_to_yaml(msg.joint_name, out);
    out << ", ";
  }

  // member: node_id
  {
    out << "node_id: ";
    rosidl_generator_traits::value_to_yaml(msg.node_id, out);
    out << ", ";
  }

  // member: driver_status
  {
    out << "driver_status: ";
    rosidl_generator_traits::value_to_yaml(msg.driver_status, out);
    out << ", ";
  }

  // member: position
  {
    out << "position: ";
    rosidl_generator_traits::value_to_yaml(msg.position, out);
    out << ", ";
  }

  // member: velocity
  {
    out << "velocity: ";
    rosidl_generator_traits::value_to_yaml(msg.velocity, out);
    out << ", ";
  }

  // member: effort
  {
    out << "effort: ";
    rosidl_generator_traits::value_to_yaml(msg.effort, out);
    out << ", ";
  }

  // member: error_code
  {
    out << "error_code: ";
    rosidl_generator_traits::value_to_yaml(msg.error_code, out);
    out << ", ";
  }

  // member: error_message
  {
    out << "error_message: ";
    rosidl_generator_traits::value_to_yaml(msg.error_message, out);
    out << ", ";
  }

  // member: tpdo_received
  {
    out << "tpdo_received: ";
    rosidl_generator_traits::value_to_yaml(msg.tpdo_received, out);
    out << ", ";
  }

  // member: send_success_count
  {
    out << "send_success_count: ";
    rosidl_generator_traits::value_to_yaml(msg.send_success_count, out);
    out << ", ";
  }

  // member: send_fail_count
  {
    out << "send_fail_count: ";
    rosidl_generator_traits::value_to_yaml(msg.send_fail_count, out);
    out << ", ";
  }

  // member: last_send_ok
  {
    out << "last_send_ok: ";
    rosidl_generator_traits::value_to_yaml(msg.last_send_ok, out);
    out << ", ";
  }

  // member: last_send_error_message
  {
    out << "last_send_error_message: ";
    rosidl_generator_traits::value_to_yaml(msg.last_send_error_message, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const MotorStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: joint_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "joint_name: ";
    rosidl_generator_traits::value_to_yaml(msg.joint_name, out);
    out << "\n";
  }

  // member: node_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "node_id: ";
    rosidl_generator_traits::value_to_yaml(msg.node_id, out);
    out << "\n";
  }

  // member: driver_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "driver_status: ";
    rosidl_generator_traits::value_to_yaml(msg.driver_status, out);
    out << "\n";
  }

  // member: position
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "position: ";
    rosidl_generator_traits::value_to_yaml(msg.position, out);
    out << "\n";
  }

  // member: velocity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "velocity: ";
    rosidl_generator_traits::value_to_yaml(msg.velocity, out);
    out << "\n";
  }

  // member: effort
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "effort: ";
    rosidl_generator_traits::value_to_yaml(msg.effort, out);
    out << "\n";
  }

  // member: error_code
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "error_code: ";
    rosidl_generator_traits::value_to_yaml(msg.error_code, out);
    out << "\n";
  }

  // member: error_message
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "error_message: ";
    rosidl_generator_traits::value_to_yaml(msg.error_message, out);
    out << "\n";
  }

  // member: tpdo_received
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "tpdo_received: ";
    rosidl_generator_traits::value_to_yaml(msg.tpdo_received, out);
    out << "\n";
  }

  // member: send_success_count
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "send_success_count: ";
    rosidl_generator_traits::value_to_yaml(msg.send_success_count, out);
    out << "\n";
  }

  // member: send_fail_count
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "send_fail_count: ";
    rosidl_generator_traits::value_to_yaml(msg.send_fail_count, out);
    out << "\n";
  }

  // member: last_send_ok
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "last_send_ok: ";
    rosidl_generator_traits::value_to_yaml(msg.last_send_ok, out);
    out << "\n";
  }

  // member: last_send_error_message
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "last_send_error_message: ";
    rosidl_generator_traits::value_to_yaml(msg.last_send_error_message, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const MotorStatus & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace humanoid_msgs

namespace rosidl_generator_traits
{

[[deprecated("use humanoid_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const humanoid_msgs::msg::MotorStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  humanoid_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use humanoid_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const humanoid_msgs::msg::MotorStatus & msg)
{
  return humanoid_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<humanoid_msgs::msg::MotorStatus>()
{
  return "humanoid_msgs::msg::MotorStatus";
}

template<>
inline const char * name<humanoid_msgs::msg::MotorStatus>()
{
  return "humanoid_msgs/msg/MotorStatus";
}

template<>
struct has_fixed_size<humanoid_msgs::msg::MotorStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<humanoid_msgs::msg::MotorStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<humanoid_msgs::msg::MotorStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // HUMANOID_MSGS__MSG__DETAIL__MOTOR_STATUS__TRAITS_HPP_

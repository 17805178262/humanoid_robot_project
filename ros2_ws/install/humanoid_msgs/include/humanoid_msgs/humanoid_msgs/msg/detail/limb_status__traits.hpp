// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from humanoid_msgs:msg/LimbStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__TRAITS_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "humanoid_msgs/msg/detail/limb_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'motors'
#include "humanoid_msgs/msg/detail/motor_status__traits.hpp"

namespace humanoid_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const LimbStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: limb_name
  {
    out << "limb_name: ";
    rosidl_generator_traits::value_to_yaml(msg.limb_name, out);
    out << ", ";
  }

  // member: limb_status
  {
    out << "limb_status: ";
    rosidl_generator_traits::value_to_yaml(msg.limb_status, out);
    out << ", ";
  }

  // member: is_enabled
  {
    out << "is_enabled: ";
    rosidl_generator_traits::value_to_yaml(msg.is_enabled, out);
    out << ", ";
  }

  // member: has_fault
  {
    out << "has_fault: ";
    rosidl_generator_traits::value_to_yaml(msg.has_fault, out);
    out << ", ";
  }

  // member: has_communication_timeout
  {
    out << "has_communication_timeout: ";
    rosidl_generator_traits::value_to_yaml(msg.has_communication_timeout, out);
    out << ", ";
  }

  // member: is_emergency_stopped
  {
    out << "is_emergency_stopped: ";
    rosidl_generator_traits::value_to_yaml(msg.is_emergency_stopped, out);
    out << ", ";
  }

  // member: emergency_stop_count
  {
    out << "emergency_stop_count: ";
    rosidl_generator_traits::value_to_yaml(msg.emergency_stop_count, out);
    out << ", ";
  }

  // member: motors
  {
    if (msg.motors.size() == 0) {
      out << "motors: []";
    } else {
      out << "motors: [";
      size_t pending_items = msg.motors.size();
      for (auto item : msg.motors) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: last_failed_joint
  {
    out << "last_failed_joint: ";
    rosidl_generator_traits::value_to_yaml(msg.last_failed_joint, out);
    out << ", ";
  }

  // member: last_failure_reason
  {
    out << "last_failure_reason: ";
    rosidl_generator_traits::value_to_yaml(msg.last_failure_reason, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const LimbStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: limb_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "limb_name: ";
    rosidl_generator_traits::value_to_yaml(msg.limb_name, out);
    out << "\n";
  }

  // member: limb_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "limb_status: ";
    rosidl_generator_traits::value_to_yaml(msg.limb_status, out);
    out << "\n";
  }

  // member: is_enabled
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_enabled: ";
    rosidl_generator_traits::value_to_yaml(msg.is_enabled, out);
    out << "\n";
  }

  // member: has_fault
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "has_fault: ";
    rosidl_generator_traits::value_to_yaml(msg.has_fault, out);
    out << "\n";
  }

  // member: has_communication_timeout
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "has_communication_timeout: ";
    rosidl_generator_traits::value_to_yaml(msg.has_communication_timeout, out);
    out << "\n";
  }

  // member: is_emergency_stopped
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "is_emergency_stopped: ";
    rosidl_generator_traits::value_to_yaml(msg.is_emergency_stopped, out);
    out << "\n";
  }

  // member: emergency_stop_count
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "emergency_stop_count: ";
    rosidl_generator_traits::value_to_yaml(msg.emergency_stop_count, out);
    out << "\n";
  }

  // member: motors
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.motors.size() == 0) {
      out << "motors: []\n";
    } else {
      out << "motors:\n";
      for (auto item : msg.motors) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: last_failed_joint
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "last_failed_joint: ";
    rosidl_generator_traits::value_to_yaml(msg.last_failed_joint, out);
    out << "\n";
  }

  // member: last_failure_reason
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "last_failure_reason: ";
    rosidl_generator_traits::value_to_yaml(msg.last_failure_reason, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const LimbStatus & msg, bool use_flow_style = false)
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
  const humanoid_msgs::msg::LimbStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  humanoid_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use humanoid_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const humanoid_msgs::msg::LimbStatus & msg)
{
  return humanoid_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<humanoid_msgs::msg::LimbStatus>()
{
  return "humanoid_msgs::msg::LimbStatus";
}

template<>
inline const char * name<humanoid_msgs::msg::LimbStatus>()
{
  return "humanoid_msgs/msg/LimbStatus";
}

template<>
struct has_fixed_size<humanoid_msgs::msg::LimbStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<humanoid_msgs::msg::LimbStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<humanoid_msgs::msg::LimbStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // HUMANOID_MSGS__MSG__DETAIL__LIMB_STATUS__TRAITS_HPP_

// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from humanoid_msgs:msg/HardwareStatus.idl
// generated code does not contain a copyright notice

#ifndef HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__TRAITS_HPP_
#define HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "humanoid_msgs/msg/detail/hardware_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'limbs'
#include "humanoid_msgs/msg/detail/limb_status__traits.hpp"

namespace humanoid_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const HardwareStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: robot_name
  {
    out << "robot_name: ";
    rosidl_generator_traits::value_to_yaml(msg.robot_name, out);
    out << ", ";
  }

  // member: system_status
  {
    out << "system_status: ";
    rosidl_generator_traits::value_to_yaml(msg.system_status, out);
    out << ", ";
  }

  // member: is_emergency_stopped
  {
    out << "is_emergency_stopped: ";
    rosidl_generator_traits::value_to_yaml(msg.is_emergency_stopped, out);
    out << ", ";
  }

  // member: emergency_reason
  {
    out << "emergency_reason: ";
    rosidl_generator_traits::value_to_yaml(msg.emergency_reason, out);
    out << ", ";
  }

  // member: emergency_stop_count
  {
    out << "emergency_stop_count: ";
    rosidl_generator_traits::value_to_yaml(msg.emergency_stop_count, out);
    out << ", ";
  }

  // member: last_fault_limb
  {
    out << "last_fault_limb: ";
    rosidl_generator_traits::value_to_yaml(msg.last_fault_limb, out);
    out << ", ";
  }

  // member: last_fault_joint
  {
    out << "last_fault_joint: ";
    rosidl_generator_traits::value_to_yaml(msg.last_fault_joint, out);
    out << ", ";
  }

  // member: last_fault_reason
  {
    out << "last_fault_reason: ";
    rosidl_generator_traits::value_to_yaml(msg.last_fault_reason, out);
    out << ", ";
  }

  // member: limbs
  {
    if (msg.limbs.size() == 0) {
      out << "limbs: []";
    } else {
      out << "limbs: [";
      size_t pending_items = msg.limbs.size();
      for (auto item : msg.limbs) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: total_joints
  {
    out << "total_joints: ";
    rosidl_generator_traits::value_to_yaml(msg.total_joints, out);
    out << ", ";
  }

  // member: enabled_joints
  {
    out << "enabled_joints: ";
    rosidl_generator_traits::value_to_yaml(msg.enabled_joints, out);
    out << ", ";
  }

  // member: fault_joints
  {
    out << "fault_joints: ";
    rosidl_generator_traits::value_to_yaml(msg.fault_joints, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const HardwareStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: robot_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "robot_name: ";
    rosidl_generator_traits::value_to_yaml(msg.robot_name, out);
    out << "\n";
  }

  // member: system_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "system_status: ";
    rosidl_generator_traits::value_to_yaml(msg.system_status, out);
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

  // member: emergency_reason
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "emergency_reason: ";
    rosidl_generator_traits::value_to_yaml(msg.emergency_reason, out);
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

  // member: last_fault_limb
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "last_fault_limb: ";
    rosidl_generator_traits::value_to_yaml(msg.last_fault_limb, out);
    out << "\n";
  }

  // member: last_fault_joint
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "last_fault_joint: ";
    rosidl_generator_traits::value_to_yaml(msg.last_fault_joint, out);
    out << "\n";
  }

  // member: last_fault_reason
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "last_fault_reason: ";
    rosidl_generator_traits::value_to_yaml(msg.last_fault_reason, out);
    out << "\n";
  }

  // member: limbs
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.limbs.size() == 0) {
      out << "limbs: []\n";
    } else {
      out << "limbs:\n";
      for (auto item : msg.limbs) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: total_joints
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "total_joints: ";
    rosidl_generator_traits::value_to_yaml(msg.total_joints, out);
    out << "\n";
  }

  // member: enabled_joints
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enabled_joints: ";
    rosidl_generator_traits::value_to_yaml(msg.enabled_joints, out);
    out << "\n";
  }

  // member: fault_joints
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "fault_joints: ";
    rosidl_generator_traits::value_to_yaml(msg.fault_joints, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const HardwareStatus & msg, bool use_flow_style = false)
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
  const humanoid_msgs::msg::HardwareStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  humanoid_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use humanoid_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const humanoid_msgs::msg::HardwareStatus & msg)
{
  return humanoid_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<humanoid_msgs::msg::HardwareStatus>()
{
  return "humanoid_msgs::msg::HardwareStatus";
}

template<>
inline const char * name<humanoid_msgs::msg::HardwareStatus>()
{
  return "humanoid_msgs/msg/HardwareStatus";
}

template<>
struct has_fixed_size<humanoid_msgs::msg::HardwareStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<humanoid_msgs::msg::HardwareStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<humanoid_msgs::msg::HardwareStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // HUMANOID_MSGS__MSG__DETAIL__HARDWARE_STATUS__TRAITS_HPP_

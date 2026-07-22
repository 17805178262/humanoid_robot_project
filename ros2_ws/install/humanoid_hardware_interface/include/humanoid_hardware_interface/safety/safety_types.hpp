#ifndef HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_TYPES_HPP
#define HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_TYPES_HPP

#include <string>
#include <cstdint>

namespace humanoid_hardware_interface {
namespace safety {

enum class SafetyEvent
{
    NONE,
    POSITION_LIMIT,
    VELOCITY_LIMIT,
    TORQUE_LIMIT,
    MOTOR_ERROR,
    COMMUNICATION_TIMEOUT,
    EMERGENCY_STOP,
};

inline std::string safetyEventToString(SafetyEvent event)
{
    switch (event) {
        case SafetyEvent::NONE:                  return "NONE";
        case SafetyEvent::POSITION_LIMIT:        return "POSITION_LIMIT";
        case SafetyEvent::VELOCITY_LIMIT:        return "VELOCITY_LIMIT";
        case SafetyEvent::TORQUE_LIMIT:          return "TORQUE_LIMIT";
        case SafetyEvent::MOTOR_ERROR:           return "MOTOR_ERROR";
        case SafetyEvent::COMMUNICATION_TIMEOUT: return "COMMUNICATION_TIMEOUT";
        case SafetyEvent::EMERGENCY_STOP:        return "EMERGENCY_STOP";
        default:                                 return "UNKNOWN";
    }
}

struct SafetyCheckResult
{
    bool safe {true};
    SafetyEvent event {SafetyEvent::NONE};
    std::string joint_name;
    std::string message;

    static SafetyCheckResult ok()
    {
        return SafetyCheckResult{true, SafetyEvent::NONE, "", ""};
    }

    static SafetyCheckResult violation(SafetyEvent evt, const std::string& joint, const std::string& msg)
    {
        return SafetyCheckResult{false, evt, joint, msg};
    }
};

} // namespace safety
} // namespace humanoid_hardware_interface

#endif // HUMANOID_HARDWARE_INTERFACE_SAFETY_SAFETY_TYPES_HPP
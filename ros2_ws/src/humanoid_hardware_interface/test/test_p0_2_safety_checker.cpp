#include <gtest/gtest.h>

#include "humanoid_hardware_interface/safety/safety_checker.hpp"

#include <atomic>
#include <thread>
#include <chrono>
#include <memory>

using namespace humanoid_hardware_interface;

class SafetyCheckerP02Test : public ::testing::Test
{
protected:
    void SetUp() override
    {
        joint_names_ = {"joint1", "joint2"};

        safety::JointSafetyConfig j1;
        j1.pos_limit_min = -1.0;
        j1.pos_limit_max =  1.0;
        j1.pos_limit_margin = 0.05;
        j1.max_velocity = 2.0;
        j1.max_torque = 100;
        j1.max_position_error = 0.2;

        safety::JointSafetyConfig j2 = j1;

        joint_configs_ = {j1, j2};

        limb_config_.communication_timeout_ms = 50;
        limb_config_.enable_torque_check = true;
        limb_config_.enable_velocity_check = true;
        limb_config_.enable_position_error_check = true;

        checker_ = std::make_unique<safety::SafetyChecker>(
            joint_names_, joint_configs_, limb_config_);
    }

    std::vector<std::string> joint_names_;
    std::vector<safety::JointSafetyConfig> joint_configs_;
    safety::LimbSafetyConfig limb_config_;
    std::unique_ptr<safety::SafetyChecker> checker_;
};

// ------------------------------------------------------------------
// 1. 正常位置命令应该通过
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, PositionCommandWithinLimitIsSafe)
{
    auto result = checker_->checkPositionCommand(0, 0.5);

    EXPECT_TRUE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::NONE);
}

// ------------------------------------------------------------------
// 2. 超限位置命令应该被拒绝
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, PositionCommandOutOfLimitIsRejected)
{
    auto result = checker_->checkPositionCommand(0, 1.5);

    EXPECT_FALSE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::POSITION_LIMIT);
    EXPECT_EQ(result.joint_name, "joint1");
}

// ------------------------------------------------------------------
// 3. 急停后所有命令都应拒绝
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, EmergencyStopBlocksAllCommands)
{
    checker_->triggerEmergencyStop("manual test");

    auto result = checker_->checkPositionCommand(0, 0.0);

    EXPECT_FALSE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::EMERGENCY_STOP);
    EXPECT_EQ(result.joint_name, "joint1");
}

// ------------------------------------------------------------------
// 4. reset 后恢复正常
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, ResetEmergencyStopRecoversCommandCheck)
{
    checker_->triggerEmergencyStop("manual test");
    checker_->resetEmergencyStop();

    auto result = checker_->checkPositionCommand(0, 0.0);

    EXPECT_TRUE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::NONE);
}

// ------------------------------------------------------------------
// 5. 通信超时检测
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, CommunicationTimeoutDetected)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(80));

    auto result = checker_->checkCommunicationTimeout();

    EXPECT_FALSE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::COMMUNICATION_TIMEOUT);
}

// ------------------------------------------------------------------
// 6. 更新时间戳后，通信应恢复正常
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, UpdateLastCommTimeClearsTimeout)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(80));

    // 此时理论上已经超时
    auto timeout_result = checker_->checkCommunicationTimeout();
    EXPECT_FALSE(timeout_result.safe);

    // 更新所有关节的通信时间
    checker_->updateLastCommTime(0);
    checker_->updateLastCommTime(1);

    auto recovered_result = checker_->checkCommunicationTimeout();
    EXPECT_TRUE(recovered_result.safe);
    EXPECT_EQ(recovered_result.event, safety::SafetyEvent::NONE);
}

// ------------------------------------------------------------------
// 7. 电机 error_code 应触发 MOTOR_ERROR
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, FeedbackMotorErrorDetected)
{
    protocol::MotorFeedback fb;
    fb.position = 0.0;
    fb.velocity = 0.0;
    fb.torque = 0;
    fb.error_code = 0x8611;  // 位置误差过大

    auto result = checker_->checkFeedback(0, fb, 0.0);

    EXPECT_FALSE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::MOTOR_ERROR);
    EXPECT_EQ(result.joint_name, "joint1");
}

// ------------------------------------------------------------------
// 8. 速度超限应触发 VELOCITY_LIMIT
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, FeedbackVelocityLimitDetected)
{
    protocol::MotorFeedback fb;
    fb.position = 0.0;
    fb.velocity = 3.0;   // 超过 2.0
    fb.torque = 0;
    fb.error_code = 0;

    auto result = checker_->checkFeedback(0, fb, 0.0);

    EXPECT_FALSE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::VELOCITY_LIMIT);
    EXPECT_EQ(result.joint_name, "joint1");
}

// ------------------------------------------------------------------
// 9. 力矩超限应触发 TORQUE_LIMIT
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, FeedbackTorqueLimitDetected)
{
    protocol::MotorFeedback fb;
    fb.position = 0.0;
    fb.velocity = 0.0;
    fb.torque = 150;   // 超过 100
    fb.error_code = 0;

    auto result = checker_->checkFeedback(0, fb, 0.0);

    EXPECT_FALSE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::TORQUE_LIMIT);
    EXPECT_EQ(result.joint_name, "joint1");
}

// ------------------------------------------------------------------
// 10. 跟踪误差过大应触发 POSITION_LIMIT
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, FeedbackPositionErrorDetected)
{
    protocol::MotorFeedback fb;
    fb.position = 0.8;   // 实际
    fb.velocity = 0.0;
    fb.torque = 0;
    fb.error_code = 0;

    double cmd_pos = 0.0;   // 命令位置
    // 误差 = 0.8 > 0.2

    auto result = checker_->checkFeedback(0, fb, cmd_pos);

    EXPECT_FALSE(result.safe);
    EXPECT_EQ(result.event, safety::SafetyEvent::POSITION_LIMIT);
    EXPECT_EQ(result.joint_name, "joint1");
}

// ------------------------------------------------------------------
// 11. 注册事件回调：超限时应被触发
// ------------------------------------------------------------------
TEST_F(SafetyCheckerP02Test, EventCallbackIsCalledOnViolation)
{
    std::atomic<int> callback_count {0};
    safety::SafetyEvent last_event = safety::SafetyEvent::NONE;
    std::string last_joint;

    checker_->setEventCallback(
        [&](const safety::SafetyCheckResult& result)
        {
            callback_count++;
            last_event = result.event;
            last_joint = result.joint_name;
        });

    auto result = checker_->checkPositionCommand(0, 2.0);

    EXPECT_FALSE(result.safe);
    EXPECT_EQ(callback_count.load(), 1);
    EXPECT_EQ(last_event, safety::SafetyEvent::POSITION_LIMIT);
    EXPECT_EQ(last_joint, "joint1");
}
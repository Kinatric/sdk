#pragma once

#include <kinatric/robot/d2/low_level/low_level_client.hpp>

namespace kinatric::robot::d2w {
inline constexpr size_t LegJointCount = d2::JointCount;
inline constexpr size_t WheelCount = 4;
inline constexpr size_t ActuatorCount = LegJointCount + WheelCount;
using d2::CalculateCrc;
using d2::VerifyCrc;
using LowCmd = kinatric::d2::msg::dds_::LowCmd_;
using LowState = kinatric::d2::msg::dds_::LowState_;

class LowLevelClient {
  public:
    void Init() { client_.Init(); }

    static LowCmd MakeNeutralCommand() { return d2::LowLevelClient::MakeNeutralCommand(); }

    static int32_t MakeHoldCommand(const d2::StateSnapshot &measured,
                                   const std::array<float, LegJointCount> &kp,
                                   const std::array<float, LegJointCount> &kd, LowCmd &output) {
        return d2::LowLevelClient::MakeHoldCommand(d2::RobotModel::D2W, measured, kp, kd, output);
    }

    // Wheel indices 0..3 follow FR, FL, RR, RL. Velocity is in rad/s.
    static int32_t SetWheelTarget(LowCmd &command, size_t wheel, float velocity, float kd);

    int32_t Write(const LowCmd &command, int64_t discovery_wait_us = 0) {
        return client_.Write(command, discovery_wait_us);
    }

  private:
    d2::LowLevelClient client_{d2::RobotModel::D2W};
};
} // namespace kinatric::robot::d2w

#pragma once
#include <kinatric/idl/d2/LowCmd_.hpp>
#include <kinatric/robot/d2/state/state_subscriber.hpp>
namespace kinatric::robot::d2 {
// CRCs use the fixed wire layout, independent of the C++ message object layout.
uint32_t CalculateCrc(const kinatric::d2::msg::dds_::LowCmd_ &command);
uint32_t CalculateCrc(const kinatric::d2::msg::dds_::LowState_ &state);
bool VerifyCrc(const kinatric::d2::msg::dds_::LowState_ &state);
class LowLevelClient {
  public:
    LowLevelClient();
    explicit LowLevelClient(RobotModel model);
    ~LowLevelClient();
    LowLevelClient(const LowLevelClient &) = delete;
    LowLevelClient &operator=(const LowLevelClient &) = delete;
    void Init();
    // Builds a frame with a valid header and all 20 actuator slots neutral.
    static kinatric::d2::msg::dds_::LowCmd_ MakeNeutralCommand();
    // Builds a hold frame from valid joint feedback at most 100 ms old and caller-supplied gains.
    // The caller manages mode handoff and publishing. On failure, output retains its previous value.
    static int32_t MakeHoldCommand(const StateSnapshot &measured,
                                   const std::array<float, JointCount> &kp,
                                   const std::array<float, JointCount> &kd,
                                   kinatric::d2::msg::dds_::LowCmd_ &output);
    // Applies the same feedback checks with an explicit model. For D2W, wheel slots stay neutral.
    static int32_t MakeHoldCommand(RobotModel model, const StateSnapshot &measured,
                                   const std::array<float, JointCount> &kp,
                                   const std::array<float, JointCount> &kd,
                                   kinatric::d2::msg::dds_::LowCmd_ &output);
    // Validates the frame and publishes it once with a recalculated CRC. Zero means local DDS write success.
    // Check StateSnapshot::operation and StateSnapshot::low_command for remote feedback.
    // Confirm high-level mode release before streaming. Send at intervals shorter than the robot's 60 ms expiry.
    // When returning to normal mode, keep sending until CheckMode confirms the handoff.
    int32_t Write(const kinatric::d2::msg::dds_::LowCmd_ &command, int64_t discovery_wait_us = 0);

  private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace kinatric::robot::d2

#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/LowState_.hpp>
#include <kinatric/idl/detail/status/kinatric_native.hpp>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace kinatric::robot::d2 {
// Joint order is FR, FL, RR, RL, with hip, thigh and calf in each leg.
inline constexpr size_t JointCount = 12;
enum class RobotModel { D2, D2W };
// All received_ms values use the local monotonic clock and are suitable for age checks.
struct AuthorizationState {
    std::string participant, reason, writer_guid, relay_writer;
    uint64_t epoch = 0, low_writer = 0; // Authorization epoch and the bound low-level writer.
    bool local_stop_pending = false;
    bool profile_ready = false;
    bool automatic_claim = false;
    int64_t last_activity_ns = 0; // Robot-side monotonic timestamp for diagnostics.
};
struct ControlState {
    int64_t received_ms = 0;
    AuthorizationState authorization;
    std::string state, action_phase, controller, first_fault, hardware_phase;
    int mode = -1; // Also used during transitions such as standing up.
    bool fault_known = false, fault = false, hardware_fault_known = false, hardware_fault = false;
    bool sdk_blocked = false, gamepad_damp_lock = false;
};
struct FieldValidity {
    int64_t received_ms = 0;
    uint32_t tick = 0;
    bool has_tick = false, joints = false, imu = false, acceleration = false, temperature = false;
    bool sport_mode = false, odometry = false, bms = false, foot_force = false;
    std::string source, environment; // Identifies mock, simulated or hardware feedback.
};
struct RobotDescription {
    int64_t received_ms = 0;
    std::string model, authorization;
    std::string profile_hash;
    size_t joint_count = 0, wire_motor_slots = 0;
    bool mock = false;
    std::vector<std::string> joint_order, joint_units, sport, motion_switcher, robot_state;
    std::vector<::kinatric::ActuatorDescriptionV1> actuators;
    std::array<double, 3> command_max_velocity{};
    bool Matches(RobotModel expected) const;
    bool Supports(const std::string &service, const std::string &method) const;
};
struct OperationState {
    int64_t received_ms = 0, request_id = 0;
    uint64_t grant_epoch = 0, writer = 0;
    int32_t api_id = 0, code = 0;
    std::string service, topic, participant, status, stage, reason, writer_guid;
    uint64_t edge_session = 0;
    uint32_t crc = 0;
    int64_t source_ns = 0, relay_source_ns = 0;
    bool noreply = false;
};
struct BatteryState {
    int64_t received_ms = 0, sampled_ns = 0;
    uint64_t sequence = 0;
    bool available = false, connected = false, valid = false;
    double percentage = 0, voltage = 0, current = 0; // percentage uses the range 0–1.
};
struct LowCommandFeedback {
    int64_t received_ms = 0;
    ::kinatric::ExternalLowCmdOriginV1 origin;
    ::kinatric::LowCmdReceiptV1 receipt;
};
// A value copy of the latest state. Use validity checks before consuming low-level data.
struct StateSnapshot {
    std::string participant;
    ControlState control;
    FieldValidity validity;
    RobotDescription description;
    OperationState operation; // Results for this DDS participant only.
    BatteryState battery;
    LowCommandFeedback low_command; // Correlated HAL feedback for this DDS participant.
    kinatric::d2::msg::dds_::LowState_ low_state;
    int64_t low_received_ms = 0;
    bool low_crc_valid = false;
    uint64_t malformed_messages = 0;
    bool Online(int64_t maximum_age_ms = 500) const;
    // Reports whether this participant currently owns control.
    bool Authorized(int64_t maximum_age_ms = 500) const;
    // Reports eligibility based on this snapshot. The robot decides whether to grant control.
    bool CanRequestControl(int64_t maximum_age_ms = 500) const;
    // Reports whether the snapshot permits a StopMove or Damp request.
    bool CanRequestStop(int64_t maximum_age_ms = 500) const;
    // Joint feedback requires a CRC-valid LowState and a validity record with the same tick.
    bool JointFeedbackValid(int64_t maximum_age_ms = 500) const;
    bool ImuValid(int64_t maximum_age_ms = 500) const;
    static int64_t NowMs();
};
// Passively collects D2 and D2W state, model metadata, battery data and HAL feedback.
class StateSubscriber {
  public:
    StateSubscriber();
    ~StateSubscriber();
    StateSubscriber(const StateSubscriber &) = delete;
    StateSubscriber &operator=(const StateSubscriber &) = delete;
    // Initialize ChannelFactory first. Calling Init again while active is safe.
    void Init();
    // Stops local callbacks without changing robot control or authorization.
    void Close();
    StateSnapshot Read() const; // Copies the snapshot under the subscriber mutex.
  private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace kinatric::robot::d2

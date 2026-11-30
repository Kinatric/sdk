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
inline constexpr size_t JointCount = 12;  
enum class RobotModel { D2, D2W };
 
struct AuthorizationState {
    std::string participant, reason, writer_guid, relay_writer;
    uint64_t epoch = 0, low_writer = 0;  
    bool local_stop_pending = false;     
    bool profile_ready = false;
    bool automatic_claim = false;
    int64_t last_activity_ns = 0;  
};
struct ControlState {
    int64_t received_ms = 0;
    AuthorizationState authorization;
    std::string state, action_phase, controller, first_fault, hardware_phase;
    int mode = -1;  
    bool fault_known = false, fault = false, hardware_fault_known = false, hardware_fault = false;
    bool sdk_blocked = false, gamepad_damp_lock = false;
};
struct FieldValidity {
    int64_t received_ms = 0;
    uint32_t tick = 0;
    bool has_tick = false, joints = false, imu = false, acceleration = false, temperature = false;
    bool sport_mode = false, odometry = false, bms = false, foot_force = false;
    std::string source, environment;  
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
    double percentage = 0, voltage = 0, current = 0;  
};
struct LowCommandFeedback {
    int64_t received_ms = 0;
    ::kinatric::ExternalLowCmdOriginV1 origin;
    ::kinatric::LowCmdReceiptV1 receipt;
};
 
struct StateSnapshot {
    std::string participant;  
    ControlState control;
    FieldValidity validity;
    RobotDescription description;
    OperationState operation;  
    BatteryState battery;
    LowCommandFeedback low_command;  
    kinatric::d2::msg::dds_::LowState_ low_state;
    int64_t low_received_ms = 0;
    bool low_crc_valid = false;
    uint64_t malformed_messages = 0;  
    bool Online(int64_t maximum_age_ms = 500) const;
     
    bool Authorized(int64_t maximum_age_ms = 500) const;
     
    bool CanRequestControl(int64_t maximum_age_ms = 500) const;
     
    bool CanRequestStop(int64_t maximum_age_ms = 500) const;
    bool JointFeedbackValid(int64_t maximum_age_ms = 500) const;
    bool ImuValid(int64_t maximum_age_ms = 500) const;
    static int64_t NowMs();
};
 
 
class StateSubscriber {
  public:
    StateSubscriber();
    ~StateSubscriber();
    StateSubscriber(const StateSubscriber &) = delete;
    StateSubscriber &operator=(const StateSubscriber &) = delete;
    void Init();                 
    void Close();                
    StateSnapshot Read() const;  
  private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}  

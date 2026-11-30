 \
\
\
\
\
\
\

#ifndef DDSCXX_KINATRIC_NATIVE_HPP
#define DDSCXX_KINATRIC_NATIVE_HPP

#include <cstdint>
#include <array>
#include <vector>
#include <string>

namespace kinatric
{
enum class ActuatorKindV1
{
  POSITION_ACTUATOR,
  VELOCITY_ACTUATOR};

class ActuatorDescriptionV1
{
private:
 std::string name_;
 ::kinatric::ActuatorKindV1 kind_ = ::kinatric::ActuatorKindV1::POSITION_ACTUATOR;
 std::string motor_;
 bool has_position_limits_ = false;
 std::array<double, 2> hard_limits_ = { };
 std::array<double, 2> soft_limits_ = { };
 double max_velocity_rad_s_ = 0.0;

public:
  ActuatorDescriptionV1() = default;

  explicit ActuatorDescriptionV1(
    const std::string& name,
    ::kinatric::ActuatorKindV1 kind,
    const std::string& motor,
    bool has_position_limits,
    const std::array<double, 2>& hard_limits,
    const std::array<double, 2>& soft_limits,
    double max_velocity_rad_s) :
    name_(name),
    kind_(kind),
    motor_(motor),
    has_position_limits_(has_position_limits),
    hard_limits_(hard_limits),
    soft_limits_(soft_limits),
    max_velocity_rad_s_(max_velocity_rad_s) { }

  const std::string& name() const { return this->name_; }
  std::string& name() { return this->name_; }
  void name(const std::string& _val_) { this->name_ = _val_; }
  void name(std::string&& _val_) { this->name_ = _val_; }
  ::kinatric::ActuatorKindV1 kind() const { return this->kind_; }
  ::kinatric::ActuatorKindV1& kind() { return this->kind_; }
  void kind(::kinatric::ActuatorKindV1 _val_) { this->kind_ = _val_; }
  const std::string& motor() const { return this->motor_; }
  std::string& motor() { return this->motor_; }
  void motor(const std::string& _val_) { this->motor_ = _val_; }
  void motor(std::string&& _val_) { this->motor_ = _val_; }
  bool has_position_limits() const { return this->has_position_limits_; }
  bool& has_position_limits() { return this->has_position_limits_; }
  void has_position_limits(bool _val_) { this->has_position_limits_ = _val_; }
  const std::array<double, 2>& hard_limits() const { return this->hard_limits_; }
  std::array<double, 2>& hard_limits() { return this->hard_limits_; }
  void hard_limits(const std::array<double, 2>& _val_) { this->hard_limits_ = _val_; }
  void hard_limits(std::array<double, 2>&& _val_) { this->hard_limits_ = _val_; }
  const std::array<double, 2>& soft_limits() const { return this->soft_limits_; }
  std::array<double, 2>& soft_limits() { return this->soft_limits_; }
  void soft_limits(const std::array<double, 2>& _val_) { this->soft_limits_ = _val_; }
  void soft_limits(std::array<double, 2>&& _val_) { this->soft_limits_ = _val_; }
  double max_velocity_rad_s() const { return this->max_velocity_rad_s_; }
  double& max_velocity_rad_s() { return this->max_velocity_rad_s_; }
  void max_velocity_rad_s(double _val_) { this->max_velocity_rad_s_ = _val_; }

  bool operator==(const ActuatorDescriptionV1& _other) const
  {
    (void) _other;
    return name_ == _other.name_ &&
      kind_ == _other.kind_ &&
      motor_ == _other.motor_ &&
      has_position_limits_ == _other.has_position_limits_ &&
      hard_limits_ == _other.hard_limits_ &&
      soft_limits_ == _other.soft_limits_ &&
      max_velocity_rad_s_ == _other.max_velocity_rad_s_;
  }

  bool operator!=(const ActuatorDescriptionV1& _other) const
  {
    return !(*this == _other);
  }

};

class RobotDescriptionV1
{
private:
 std::string model_;
 std::string profile_hash_;
 uint32_t actuator_count_ = 0;
 std::vector<::kinatric::ActuatorDescriptionV1> actuators_;
 std::array<double, 3> command_max_velocity_ = { };

public:
  RobotDescriptionV1() = default;

  explicit RobotDescriptionV1(
    const std::string& model,
    const std::string& profile_hash,
    uint32_t actuator_count,
    const std::vector<::kinatric::ActuatorDescriptionV1>& actuators,
    const std::array<double, 3>& command_max_velocity) :
    model_(model),
    profile_hash_(profile_hash),
    actuator_count_(actuator_count),
    actuators_(actuators),
    command_max_velocity_(command_max_velocity) { }

  const std::string& model() const { return this->model_; }
  std::string& model() { return this->model_; }
  void model(const std::string& _val_) { this->model_ = _val_; }
  void model(std::string&& _val_) { this->model_ = _val_; }
  const std::string& profile_hash() const { return this->profile_hash_; }
  std::string& profile_hash() { return this->profile_hash_; }
  void profile_hash(const std::string& _val_) { this->profile_hash_ = _val_; }
  void profile_hash(std::string&& _val_) { this->profile_hash_ = _val_; }
  uint32_t actuator_count() const { return this->actuator_count_; }
  uint32_t& actuator_count() { return this->actuator_count_; }
  void actuator_count(uint32_t _val_) { this->actuator_count_ = _val_; }
  const std::vector<::kinatric::ActuatorDescriptionV1>& actuators() const { return this->actuators_; }
  std::vector<::kinatric::ActuatorDescriptionV1>& actuators() { return this->actuators_; }
  void actuators(const std::vector<::kinatric::ActuatorDescriptionV1>& _val_) { this->actuators_ = _val_; }
  void actuators(std::vector<::kinatric::ActuatorDescriptionV1>&& _val_) { this->actuators_ = _val_; }
  const std::array<double, 3>& command_max_velocity() const { return this->command_max_velocity_; }
  std::array<double, 3>& command_max_velocity() { return this->command_max_velocity_; }
  void command_max_velocity(const std::array<double, 3>& _val_) { this->command_max_velocity_ = _val_; }
  void command_max_velocity(std::array<double, 3>&& _val_) { this->command_max_velocity_ = _val_; }

  bool operator==(const RobotDescriptionV1& _other) const
  {
    (void) _other;
    return model_ == _other.model_ &&
      profile_hash_ == _other.profile_hash_ &&
      actuator_count_ == _other.actuator_count_ &&
      actuators_ == _other.actuators_ &&
      command_max_velocity_ == _other.command_max_velocity_;
  }

  bool operator!=(const RobotDescriptionV1& _other) const
  {
    return !(*this == _other);
  }

};

}

namespace kinatric
{
class AppliedJointV1
{
private:
 double q_ = 0.0;
 double dq_ = 0.0;
 double kp_ = 0.0;
 double kd_ = 0.0;
 double tau_ff_ = 0.0;

public:
  AppliedJointV1() = default;

  explicit AppliedJointV1(
    double q,
    double dq,
    double kp,
    double kd,
    double tau_ff) :
    q_(q),
    dq_(dq),
    kp_(kp),
    kd_(kd),
    tau_ff_(tau_ff) { }

  double q() const { return this->q_; }
  double& q() { return this->q_; }
  void q(double _val_) { this->q_ = _val_; }
  double dq() const { return this->dq_; }
  double& dq() { return this->dq_; }
  void dq(double _val_) { this->dq_ = _val_; }
  double kp() const { return this->kp_; }
  double& kp() { return this->kp_; }
  void kp(double _val_) { this->kp_ = _val_; }
  double kd() const { return this->kd_; }
  double& kd() { return this->kd_; }
  void kd(double _val_) { this->kd_ = _val_; }
  double tau_ff() const { return this->tau_ff_; }
  double& tau_ff() { return this->tau_ff_; }
  void tau_ff(double _val_) { this->tau_ff_ = _val_; }

  bool operator==(const AppliedJointV1& _other) const
  {
    (void) _other;
    return q_ == _other.q_ &&
      dq_ == _other.dq_ &&
      kp_ == _other.kp_ &&
      kd_ == _other.kd_ &&
      tau_ff_ == _other.tau_ff_;
  }

  bool operator!=(const AppliedJointV1& _other) const
  {
    return !(*this == _other);
  }

};

enum class LowCmdOutcomeV1
{
  RECEIPT_UNKNOWN,
  RECEIPT_REJECTED,
  RECEIPT_APPLIED,
  RECEIPT_PARTIAL};

class LowCmdReceiptV1
{
private:
 uint64_t owner_ = 0;
 uint64_t session_id_ = 0;
 uint32_t owner_pid_ = 0;
 uint64_t tick_ = 0;
 int64_t planned_ns_ = 0;
 int64_t sampled_ns_ = 0;
 int64_t completed_ns_ = 0;
 int64_t apply_before_ns_ = 0;
 int64_t deadline_ns_ = 0;
 uint32_t requested_mask_ = 0;
 uint32_t accepted_mask_ = 0;
 ::kinatric::LowCmdOutcomeV1 outcome_ = ::kinatric::LowCmdOutcomeV1::RECEIPT_UNKNOWN;
 bool passive_ = false;
 std::array<::kinatric::AppliedJointV1, 20> applied_ = { };

public:
  LowCmdReceiptV1() = default;

  explicit LowCmdReceiptV1(
    uint64_t owner,
    uint64_t session_id,
    uint32_t owner_pid,
    uint64_t tick,
    int64_t planned_ns,
    int64_t sampled_ns,
    int64_t completed_ns,
    int64_t apply_before_ns,
    int64_t deadline_ns,
    uint32_t requested_mask,
    uint32_t accepted_mask,
    ::kinatric::LowCmdOutcomeV1 outcome,
    bool passive,
    const std::array<::kinatric::AppliedJointV1, 20>& applied) :
    owner_(owner),
    session_id_(session_id),
    owner_pid_(owner_pid),
    tick_(tick),
    planned_ns_(planned_ns),
    sampled_ns_(sampled_ns),
    completed_ns_(completed_ns),
    apply_before_ns_(apply_before_ns),
    deadline_ns_(deadline_ns),
    requested_mask_(requested_mask),
    accepted_mask_(accepted_mask),
    outcome_(outcome),
    passive_(passive),
    applied_(applied) { }

  uint64_t owner() const { return this->owner_; }
  uint64_t& owner() { return this->owner_; }
  void owner(uint64_t _val_) { this->owner_ = _val_; }
  uint64_t session_id() const { return this->session_id_; }
  uint64_t& session_id() { return this->session_id_; }
  void session_id(uint64_t _val_) { this->session_id_ = _val_; }
  uint32_t owner_pid() const { return this->owner_pid_; }
  uint32_t& owner_pid() { return this->owner_pid_; }
  void owner_pid(uint32_t _val_) { this->owner_pid_ = _val_; }
  uint64_t tick() const { return this->tick_; }
  uint64_t& tick() { return this->tick_; }
  void tick(uint64_t _val_) { this->tick_ = _val_; }
  int64_t planned_ns() const { return this->planned_ns_; }
  int64_t& planned_ns() { return this->planned_ns_; }
  void planned_ns(int64_t _val_) { this->planned_ns_ = _val_; }
  int64_t sampled_ns() const { return this->sampled_ns_; }
  int64_t& sampled_ns() { return this->sampled_ns_; }
  void sampled_ns(int64_t _val_) { this->sampled_ns_ = _val_; }
  int64_t completed_ns() const { return this->completed_ns_; }
  int64_t& completed_ns() { return this->completed_ns_; }
  void completed_ns(int64_t _val_) { this->completed_ns_ = _val_; }
  int64_t apply_before_ns() const { return this->apply_before_ns_; }
  int64_t& apply_before_ns() { return this->apply_before_ns_; }
  void apply_before_ns(int64_t _val_) { this->apply_before_ns_ = _val_; }
  int64_t deadline_ns() const { return this->deadline_ns_; }
  int64_t& deadline_ns() { return this->deadline_ns_; }
  void deadline_ns(int64_t _val_) { this->deadline_ns_ = _val_; }
  uint32_t requested_mask() const { return this->requested_mask_; }
  uint32_t& requested_mask() { return this->requested_mask_; }
  void requested_mask(uint32_t _val_) { this->requested_mask_ = _val_; }
  uint32_t accepted_mask() const { return this->accepted_mask_; }
  uint32_t& accepted_mask() { return this->accepted_mask_; }
  void accepted_mask(uint32_t _val_) { this->accepted_mask_ = _val_; }
  ::kinatric::LowCmdOutcomeV1 outcome() const { return this->outcome_; }
  ::kinatric::LowCmdOutcomeV1& outcome() { return this->outcome_; }
  void outcome(::kinatric::LowCmdOutcomeV1 _val_) { this->outcome_ = _val_; }
  bool passive() const { return this->passive_; }
  bool& passive() { return this->passive_; }
  void passive(bool _val_) { this->passive_ = _val_; }
  const std::array<::kinatric::AppliedJointV1, 20>& applied() const { return this->applied_; }
  std::array<::kinatric::AppliedJointV1, 20>& applied() { return this->applied_; }
  void applied(const std::array<::kinatric::AppliedJointV1, 20>& _val_) { this->applied_ = _val_; }
  void applied(std::array<::kinatric::AppliedJointV1, 20>&& _val_) { this->applied_ = _val_; }

  bool operator==(const LowCmdReceiptV1& _other) const
  {
    (void) _other;
    return owner_ == _other.owner_ &&
      session_id_ == _other.session_id_ &&
      owner_pid_ == _other.owner_pid_ &&
      tick_ == _other.tick_ &&
      planned_ns_ == _other.planned_ns_ &&
      sampled_ns_ == _other.sampled_ns_ &&
      completed_ns_ == _other.completed_ns_ &&
      apply_before_ns_ == _other.apply_before_ns_ &&
      deadline_ns_ == _other.deadline_ns_ &&
      requested_mask_ == _other.requested_mask_ &&
      accepted_mask_ == _other.accepted_mask_ &&
      outcome_ == _other.outcome_ &&
      passive_ == _other.passive_ &&
      applied_ == _other.applied_;
  }

  bool operator!=(const LowCmdReceiptV1& _other) const
  {
    return !(*this == _other);
  }

};

}

namespace kinatric
{
class ExternalLowCmdOriginV1
{
private:
 uint64_t owner_ = 0;
 uint64_t session_id_ = 0;
 uint64_t tick_ = 0;
 uint64_t edge_session_ = 0;
 uint64_t grant_epoch_ = 0;
 std::array<uint8_t, 16> participant_ = { };
 std::array<uint8_t, 16> writer_ = { };
 int64_t relay_source_ns_ = 0;
 uint32_t command_crc_ = 0;

public:
  ExternalLowCmdOriginV1() = default;

  explicit ExternalLowCmdOriginV1(
    uint64_t owner,
    uint64_t session_id,
    uint64_t tick,
    uint64_t edge_session,
    uint64_t grant_epoch,
    const std::array<uint8_t, 16>& participant,
    const std::array<uint8_t, 16>& writer,
    int64_t relay_source_ns,
    uint32_t command_crc) :
    owner_(owner),
    session_id_(session_id),
    tick_(tick),
    edge_session_(edge_session),
    grant_epoch_(grant_epoch),
    participant_(participant),
    writer_(writer),
    relay_source_ns_(relay_source_ns),
    command_crc_(command_crc) { }

  uint64_t owner() const { return this->owner_; }
  uint64_t& owner() { return this->owner_; }
  void owner(uint64_t _val_) { this->owner_ = _val_; }
  uint64_t session_id() const { return this->session_id_; }
  uint64_t& session_id() { return this->session_id_; }
  void session_id(uint64_t _val_) { this->session_id_ = _val_; }
  uint64_t tick() const { return this->tick_; }
  uint64_t& tick() { return this->tick_; }
  void tick(uint64_t _val_) { this->tick_ = _val_; }
  uint64_t edge_session() const { return this->edge_session_; }
  uint64_t& edge_session() { return this->edge_session_; }
  void edge_session(uint64_t _val_) { this->edge_session_ = _val_; }
  uint64_t grant_epoch() const { return this->grant_epoch_; }
  uint64_t& grant_epoch() { return this->grant_epoch_; }
  void grant_epoch(uint64_t _val_) { this->grant_epoch_ = _val_; }
  const std::array<uint8_t, 16>& participant() const { return this->participant_; }
  std::array<uint8_t, 16>& participant() { return this->participant_; }
  void participant(const std::array<uint8_t, 16>& _val_) { this->participant_ = _val_; }
  void participant(std::array<uint8_t, 16>&& _val_) { this->participant_ = _val_; }
  const std::array<uint8_t, 16>& writer() const { return this->writer_; }
  std::array<uint8_t, 16>& writer() { return this->writer_; }
  void writer(const std::array<uint8_t, 16>& _val_) { this->writer_ = _val_; }
  void writer(std::array<uint8_t, 16>&& _val_) { this->writer_ = _val_; }
  int64_t relay_source_ns() const { return this->relay_source_ns_; }
  int64_t& relay_source_ns() { return this->relay_source_ns_; }
  void relay_source_ns(int64_t _val_) { this->relay_source_ns_ = _val_; }
  uint32_t command_crc() const { return this->command_crc_; }
  uint32_t& command_crc() { return this->command_crc_; }
  void command_crc(uint32_t _val_) { this->command_crc_ = _val_; }

  bool operator==(const ExternalLowCmdOriginV1& _other) const
  {
    (void) _other;
    return owner_ == _other.owner_ &&
      session_id_ == _other.session_id_ &&
      tick_ == _other.tick_ &&
      edge_session_ == _other.edge_session_ &&
      grant_epoch_ == _other.grant_epoch_ &&
      participant_ == _other.participant_ &&
      writer_ == _other.writer_ &&
      relay_source_ns_ == _other.relay_source_ns_ &&
      command_crc_ == _other.command_crc_;
  }

  bool operator!=(const ExternalLowCmdOriginV1& _other) const
  {
    return !(*this == _other);
  }

};

}

#include "dds/topic/TopicTraits.hpp"
#include "org/eclipse/cyclonedds/topic/datatopic.hpp"

namespace org {
namespace eclipse {
namespace cyclonedds {
namespace topic {

template <> constexpr const char* TopicTraits<::kinatric::ActuatorDescriptionV1>::getTypeName()
{
  return "kinatric::ActuatorDescriptionV1";
}

template <> constexpr bool TopicTraits<::kinatric::ActuatorDescriptionV1>::isSelfContained()
{
  return false;
}

template <> constexpr bool TopicTraits<::kinatric::ActuatorDescriptionV1>::isKeyless()
{
  return true;
}

#ifdef DDSCXX_HAS_TYPE_DISCOVERY
template<> constexpr unsigned int TopicTraits<::kinatric::ActuatorDescriptionV1>::type_map_blob_sz() { return 836; }
template<> constexpr unsigned int TopicTraits<::kinatric::ActuatorDescriptionV1>::type_info_blob_sz() { return 148; }
template<> inline const uint8_t * TopicTraits<::kinatric::ActuatorDescriptionV1>::type_map_blob() {
  static const uint8_t blob[] = {
 0x12,  0x01,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0xf1,  0x6b,  0xe2,  0xa1,  0xc7,  0x04,  0x74,  0xe0, 
 0xc3,  0xf1,  0x3e,  0xe7,  0xdb,  0x57,  0xb0,  0x00,  0xab,  0x00,  0x00,  0x00,  0xf1,  0x51,  0x01,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x9b,  0x00,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00, 
 0x0c,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0xb0,  0x68,  0x93,  0x1c, 
 0x19,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0xf1,  0x92,  0x81,  0x53,  0x9d,  0x9d, 
 0x5e,  0x70,  0x07,  0xc5,  0x50,  0x7f,  0xce,  0x35,  0xce,  0xd9,  0x39,  0xaa,  0xf7,  0x00,  0x00,  0x00, 
 0x0c,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0x59,  0x41,  0x71,  0x66, 
 0x0b,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x01,  0x50,  0xb7,  0xa2,  0x90,  0x00, 
 0x16,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x02,  0x0a,  0x2b,  0x86,  0x1a,  0xf9,  0x00,  0x00,  0x16,  0x00,  0x00,  0x00, 
 0x05,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x02,  0x0a,  0x84,  0x07,  0xf8,  0xc5,  0x00,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x0a,  0x59,  0x16,  0x43,  0x53,  0xf1,  0x92,  0x81,  0x53,  0x9d,  0x9d,  0x5e,  0x70,  0x07, 
 0xc5,  0x50,  0x7f,  0xce,  0x35,  0xce,  0x00,  0x00,  0x3a,  0x00,  0x00,  0x00,  0xf1,  0x40,  0x01,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x20,  0x00,  0x00,  0x00,  0x2a,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00, 
 0x0e,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x58,  0x81, 
 0xfd,  0x23,  0x00,  0x00,  0x0e,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0xf7,  0x87,  0xf5,  0x35,  0x00,  0x00,  0xe4,  0x01,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00, 
 0xf2,  0x21,  0x92,  0xf8,  0xa8,  0x4a,  0xd4,  0xf2,  0x1f,  0xe2,  0x11,  0x8e,  0x18,  0x52,  0xf7,  0x00, 
 0x35,  0x01,  0x00,  0x00,  0xf2,  0x51,  0x01,  0x00,  0x28,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x20,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61,  0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x41,  0x63, 
 0x74,  0x75,  0x61,  0x74,  0x6f,  0x72,  0x44,  0x65,  0x73,  0x63,  0x72,  0x69,  0x70,  0x74,  0x69,  0x6f, 
 0x6e,  0x56,  0x31,  0x00,  0x01,  0x01,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00,  0x13,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0x05,  0x00,  0x00,  0x00,  0x6e,  0x61,  0x6d,  0x65, 
 0x00,  0x00,  0x00,  0x00,  0x23,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0xf2,  0x71, 
 0xa6,  0xc6,  0xbc,  0xe2,  0x67,  0xef,  0xea,  0x2e,  0x25,  0xc0,  0x29,  0x6d,  0xed,  0x00,  0x00,  0x00, 
 0x05,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x64,  0x00,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0x06,  0x00,  0x00,  0x00,  0x6d,  0x6f,  0x74,  0x6f, 
 0x72,  0x00,  0x00,  0x00,  0x22,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x01,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0x68,  0x61,  0x73,  0x5f,  0x70,  0x6f,  0x73,  0x69,  0x74,  0x69,  0x6f,  0x6e, 
 0x5f,  0x6c,  0x69,  0x6d,  0x69,  0x74,  0x73,  0x00,  0x00,  0x00,  0x00,  0x00,  0x26,  0x00,  0x00,  0x00, 
 0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x02,  0x0a,  0x00,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x68,  0x61,  0x72,  0x64,  0x5f,  0x6c,  0x69,  0x6d, 
 0x69,  0x74,  0x73,  0x00,  0x00,  0x00,  0x00,  0x00,  0x26,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x02,  0x0a,  0x00,  0x00, 
 0x0c,  0x00,  0x00,  0x00,  0x73,  0x6f,  0x66,  0x74,  0x5f,  0x6c,  0x69,  0x6d,  0x69,  0x74,  0x73,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x21,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00, 
 0x13,  0x00,  0x00,  0x00,  0x6d,  0x61,  0x78,  0x5f,  0x76,  0x65,  0x6c,  0x6f,  0x63,  0x69,  0x74,  0x79, 
 0x5f,  0x72,  0x61,  0x64,  0x5f,  0x73,  0x00,  0x00,  0x00,  0xf2,  0x71,  0xa6,  0xc6,  0xbc,  0xe2,  0x67, 
 0xef,  0xea,  0x2e,  0x25,  0xc0,  0x29,  0x6d,  0xed,  0x84,  0x00,  0x00,  0x00,  0xf2,  0x40,  0x01,  0x00, 
 0x21,  0x00,  0x00,  0x00,  0x20,  0x00,  0x00,  0x00,  0x19,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61, 
 0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x41,  0x63,  0x74,  0x75,  0x61,  0x74,  0x6f,  0x72,  0x4b,  0x69, 
 0x6e,  0x64,  0x56,  0x31,  0x00,  0x00,  0x00,  0x00,  0x54,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00, 
 0x24,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x12,  0x00,  0x00,  0x00,  0x50,  0x4f,  0x53,  0x49,  0x54,  0x49,  0x4f,  0x4e,  0x5f,  0x41,  0x43,  0x54, 
 0x55,  0x41,  0x54,  0x4f,  0x52,  0x00,  0x00,  0x00,  0x24,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x12,  0x00,  0x00,  0x00,  0x56,  0x45,  0x4c,  0x4f, 
 0x43,  0x49,  0x54,  0x59,  0x5f,  0x41,  0x43,  0x54,  0x55,  0x41,  0x54,  0x4f,  0x52,  0x00,  0x00,  0x00, 
 0x40,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0xf2,  0x21,  0x92,  0xf8,  0xa8,  0x4a,  0xd4,  0xf2, 
 0x1f,  0xe2,  0x11,  0x8e,  0x18,  0x52,  0xf7,  0xf1,  0x6b,  0xe2,  0xa1,  0xc7,  0x04,  0x74,  0xe0,  0xc3, 
 0xf1,  0x3e,  0xe7,  0xdb,  0x57,  0xb0,  0xf2,  0x71,  0xa6,  0xc6,  0xbc,  0xe2,  0x67,  0xef,  0xea,  0x2e, 
 0x25,  0xc0,  0x29,  0x6d,  0xed,  0xf1,  0x92,  0x81,  0x53,  0x9d,  0x9d,  0x5e,  0x70,  0x07,  0xc5,  0x50, 
 0x7f,  0xce,  0x35,  0xce, };
  return blob;
}
template<> inline const uint8_t * TopicTraits<::kinatric::ActuatorDescriptionV1>::type_info_blob() {
  static const uint8_t blob[] = {
 0x90,  0x00,  0x00,  0x00,  0x01,  0x10,  0x00,  0x40,  0x40,  0x00,  0x00,  0x00,  0x3c,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf1,  0x6b,  0xe2,  0xa1,  0xc7,  0x04,  0x74,  0xe0,  0xc3,  0xf1,  0x3e,  0xe7, 
 0xdb,  0x57,  0xb0,  0x00,  0xaf,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x1c,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00,  0xf1,  0x92,  0x81,  0x53,  0x9d,  0x9d,  0x5e,  0x70, 
 0x07,  0xc5,  0x50,  0x7f,  0xce,  0x35,  0xce,  0x00,  0x3e,  0x00,  0x00,  0x00,  0x02,  0x10,  0x00,  0x40, 
 0x40,  0x00,  0x00,  0x00,  0x3c,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00,  0xf2,  0x21,  0x92,  0xf8, 
 0xa8,  0x4a,  0xd4,  0xf2,  0x1f,  0xe2,  0x11,  0x8e,  0x18,  0x52,  0xf7,  0x00,  0x39,  0x01,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x1c,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00, 
 0xf2,  0x71,  0xa6,  0xc6,  0xbc,  0xe2,  0x67,  0xef,  0xea,  0x2e,  0x25,  0xc0,  0x29,  0x6d,  0xed,  0x00, 
 0x88,  0x00,  0x00,  0x00, };
  return blob;
}
#endif  

template <> constexpr const char* TopicTraits<::kinatric::RobotDescriptionV1>::getTypeName()
{
  return "kinatric::RobotDescriptionV1";
}

template <> constexpr bool TopicTraits<::kinatric::RobotDescriptionV1>::isSelfContained()
{
  return false;
}

template <> constexpr bool TopicTraits<::kinatric::RobotDescriptionV1>::isKeyless()
{
  return true;
}

#ifdef DDSCXX_HAS_TYPE_DISCOVERY
template<> constexpr unsigned int TopicTraits<::kinatric::RobotDescriptionV1>::type_map_blob_sz() { return 1286; }
template<> constexpr unsigned int TopicTraits<::kinatric::RobotDescriptionV1>::type_info_blob_sz() { return 196; }
template<> inline const uint8_t * TopicTraits<::kinatric::RobotDescriptionV1>::type_map_blob() {
  static const uint8_t blob[] = {
 0xaa,  0x01,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0xf1,  0x54,  0x08,  0xe2,  0x54,  0x7c,  0x74,  0x39, 
 0xc2,  0x79,  0xc5,  0xce,  0xf5,  0xca,  0x59,  0x00,  0x82,  0x00,  0x00,  0x00,  0xf1,  0x51,  0x01,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x72,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00, 
 0x0c,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0x20,  0xf3,  0x5e,  0x63, 
 0x0c,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0x80,  0x6a,  0x5f,  0x8d, 
 0x0b,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x07,  0x30,  0xfd,  0x05,  0xc4,  0x00, 
 0x1e,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x80,  0xf1,  0x01,  0x00,  0x14,  0xf1, 
 0x6b,  0xe2,  0xa1,  0xc7,  0x04,  0x74,  0xe0,  0xc3,  0xf1,  0x3e,  0xe7,  0xdb,  0x57,  0xb0,  0x30,  0x62, 
 0xba,  0x69,  0x00,  0x00,  0x16,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3, 
 0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x03,  0x0a,  0x67,  0x4d,  0x3f,  0x0a,  0xf1,  0x6b, 
 0xe2,  0xa1,  0xc7,  0x04,  0x74,  0xe0,  0xc3,  0xf1,  0x3e,  0xe7,  0xdb,  0x57,  0xb0,  0x00,  0x00,  0x00, 
 0xab,  0x00,  0x00,  0x00,  0xf1,  0x51,  0x01,  0x00,  0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x9b,  0x00,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x70,  0x00,  0xb0,  0x68,  0x93,  0x1c,  0x19,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0xf1,  0x92,  0x81,  0x53,  0x9d,  0x9d,  0x5e,  0x70,  0x07,  0xc5,  0x50,  0x7f,  0xce,  0x35, 
 0xce,  0xd9,  0x39,  0xaa,  0xf7,  0x00,  0x00,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x70,  0x00,  0x59,  0x41,  0x71,  0x66,  0x0b,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x01,  0x50,  0xb7,  0xa2,  0x90,  0x00,  0x16,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x02,  0x0a,  0x2b,  0x86, 
 0x1a,  0xf9,  0x00,  0x00,  0x16,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3, 
 0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x02,  0x0a,  0x84,  0x07,  0xf8,  0xc5,  0x00,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x59,  0x16,  0x43,  0x53,  0xf1, 
 0x92,  0x81,  0x53,  0x9d,  0x9d,  0x5e,  0x70,  0x07,  0xc5,  0x50,  0x7f,  0xce,  0x35,  0xce,  0x00,  0x00, 
 0x3a,  0x00,  0x00,  0x00,  0xf1,  0x40,  0x01,  0x00,  0x02,  0x00,  0x00,  0x00,  0x20,  0x00,  0x00,  0x00, 
 0x2a,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x0e,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x58,  0x81,  0xfd,  0x23,  0x00,  0x00,  0x0e,  0x00,  0x00,  0x00, 
 0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0xf7,  0x87,  0xf5,  0x35,  0x00,  0x00, 
 0xf0,  0x02,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0xf2,  0x10,  0x53,  0xe4,  0x2b,  0xf7,  0xe1,  0x3b, 
 0x37,  0x09,  0x59,  0x76,  0x14,  0x3f,  0x08,  0x00,  0xf7,  0x00,  0x00,  0x00,  0xf2,  0x51,  0x01,  0x00, 
 0x25,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x1d,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61, 
 0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x52,  0x6f,  0x62,  0x6f,  0x74,  0x44,  0x65,  0x73,  0x63,  0x72, 
 0x69,  0x70,  0x74,  0x69,  0x6f,  0x6e,  0x56,  0x31,  0x00,  0x00,  0x00,  0x00,  0xc3,  0x00,  0x00,  0x00, 
 0x05,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00, 
 0x06,  0x00,  0x00,  0x00,  0x6d,  0x6f,  0x64,  0x65,  0x6c,  0x00,  0x00,  0x00,  0x1b,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0x0d,  0x00,  0x00,  0x00,  0x70,  0x72,  0x6f,  0x66, 
 0x69,  0x6c,  0x65,  0x5f,  0x68,  0x61,  0x73,  0x68,  0x00,  0x00,  0x00,  0x00,  0x1d,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x07,  0x00,  0x0f,  0x00,  0x00,  0x00,  0x61,  0x63,  0x74,  0x75, 
 0x61,  0x74,  0x6f,  0x72,  0x5f,  0x63,  0x6f,  0x75,  0x6e,  0x74,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x2c,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x80,  0xf2,  0x01,  0x00,  0x14,  0xf2, 
 0x21,  0x92,  0xf8,  0xa8,  0x4a,  0xd4,  0xf2,  0x1f,  0xe2,  0x11,  0x8e,  0x18,  0x52,  0xf7,  0x00,  0x00, 
 0x0a,  0x00,  0x00,  0x00,  0x61,  0x63,  0x74,  0x75,  0x61,  0x74,  0x6f,  0x72,  0x73,  0x00,  0x00,  0x00, 
 0x2f,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x03,  0x0a,  0x00,  0x00,  0x15,  0x00,  0x00,  0x00,  0x63,  0x6f,  0x6d,  0x6d, 
 0x61,  0x6e,  0x64,  0x5f,  0x6d,  0x61,  0x78,  0x5f,  0x76,  0x65,  0x6c,  0x6f,  0x63,  0x69,  0x74,  0x79, 
 0x00,  0x00,  0x00,  0xf2,  0x21,  0x92,  0xf8,  0xa8,  0x4a,  0xd4,  0xf2,  0x1f,  0xe2,  0x11,  0x8e,  0x18, 
 0x52,  0xf7,  0x00,  0x00,  0x35,  0x01,  0x00,  0x00,  0xf2,  0x51,  0x01,  0x00,  0x28,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x20,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61,  0x74,  0x72,  0x69,  0x63, 
 0x3a,  0x3a,  0x41,  0x63,  0x74,  0x75,  0x61,  0x74,  0x6f,  0x72,  0x44,  0x65,  0x73,  0x63,  0x72,  0x69, 
 0x70,  0x74,  0x69,  0x6f,  0x6e,  0x56,  0x31,  0x00,  0x01,  0x01,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00, 
 0x13,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0x05,  0x00,  0x00,  0x00, 
 0x6e,  0x61,  0x6d,  0x65,  0x00,  0x00,  0x00,  0x00,  0x23,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0xf2,  0x71,  0xa6,  0xc6,  0xbc,  0xe2,  0x67,  0xef,  0xea,  0x2e,  0x25,  0xc0,  0x29,  0x6d, 
 0xed,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x64,  0x00,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x70,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x6d,  0x6f,  0x74,  0x6f,  0x72,  0x00,  0x00,  0x00,  0x22,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x01,  0x00,  0x14,  0x00,  0x00,  0x00,  0x68,  0x61,  0x73,  0x5f,  0x70,  0x6f,  0x73,  0x69, 
 0x74,  0x69,  0x6f,  0x6e,  0x5f,  0x6c,  0x69,  0x6d,  0x69,  0x74,  0x73,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x26,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x02,  0x0a,  0x00,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x68,  0x61,  0x72,  0x64, 
 0x5f,  0x6c,  0x69,  0x6d,  0x69,  0x74,  0x73,  0x00,  0x00,  0x00,  0x00,  0x00,  0x26,  0x00,  0x00,  0x00, 
 0x05,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x02,  0x0a,  0x00,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x73,  0x6f,  0x66,  0x74,  0x5f,  0x6c,  0x69,  0x6d, 
 0x69,  0x74,  0x73,  0x00,  0x00,  0x00,  0x00,  0x00,  0x21,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x0a,  0x00,  0x13,  0x00,  0x00,  0x00,  0x6d,  0x61,  0x78,  0x5f,  0x76,  0x65,  0x6c,  0x6f, 
 0x63,  0x69,  0x74,  0x79,  0x5f,  0x72,  0x61,  0x64,  0x5f,  0x73,  0x00,  0x00,  0x00,  0xf2,  0x71,  0xa6, 
 0xc6,  0xbc,  0xe2,  0x67,  0xef,  0xea,  0x2e,  0x25,  0xc0,  0x29,  0x6d,  0xed,  0x84,  0x00,  0x00,  0x00, 
 0xf2,  0x40,  0x01,  0x00,  0x21,  0x00,  0x00,  0x00,  0x20,  0x00,  0x00,  0x00,  0x19,  0x00,  0x00,  0x00, 
 0x6b,  0x69,  0x6e,  0x61,  0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x41,  0x63,  0x74,  0x75,  0x61,  0x74, 
 0x6f,  0x72,  0x4b,  0x69,  0x6e,  0x64,  0x56,  0x31,  0x00,  0x00,  0x00,  0x00,  0x54,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x24,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x12,  0x00,  0x00,  0x00,  0x50,  0x4f,  0x53,  0x49,  0x54,  0x49,  0x4f,  0x4e, 
 0x5f,  0x41,  0x43,  0x54,  0x55,  0x41,  0x54,  0x4f,  0x52,  0x00,  0x00,  0x00,  0x24,  0x00,  0x00,  0x00, 
 0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x12,  0x00,  0x00,  0x00, 
 0x56,  0x45,  0x4c,  0x4f,  0x43,  0x49,  0x54,  0x59,  0x5f,  0x41,  0x43,  0x54,  0x55,  0x41,  0x54,  0x4f, 
 0x52,  0x00,  0x00,  0x00,  0x5e,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0xf2,  0x10,  0x53,  0xe4, 
 0x2b,  0xf7,  0xe1,  0x3b,  0x37,  0x09,  0x59,  0x76,  0x14,  0x3f,  0x08,  0xf1,  0x54,  0x08,  0xe2,  0x54, 
 0x7c,  0x74,  0x39,  0xc2,  0x79,  0xc5,  0xce,  0xf5,  0xca,  0x59,  0xf2,  0x21,  0x92,  0xf8,  0xa8,  0x4a, 
 0xd4,  0xf2,  0x1f,  0xe2,  0x11,  0x8e,  0x18,  0x52,  0xf7,  0xf1,  0x6b,  0xe2,  0xa1,  0xc7,  0x04,  0x74, 
 0xe0,  0xc3,  0xf1,  0x3e,  0xe7,  0xdb,  0x57,  0xb0,  0xf2,  0x71,  0xa6,  0xc6,  0xbc,  0xe2,  0x67,  0xef, 
 0xea,  0x2e,  0x25,  0xc0,  0x29,  0x6d,  0xed,  0xf1,  0x92,  0x81,  0x53,  0x9d,  0x9d,  0x5e,  0x70,  0x07, 
 0xc5,  0x50,  0x7f,  0xce,  0x35,  0xce, };
  return blob;
}
template<> inline const uint8_t * TopicTraits<::kinatric::RobotDescriptionV1>::type_info_blob() {
  static const uint8_t blob[] = {
 0xc0,  0x00,  0x00,  0x00,  0x01,  0x10,  0x00,  0x40,  0x58,  0x00,  0x00,  0x00,  0x54,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf1,  0x54,  0x08,  0xe2,  0x54,  0x7c,  0x74,  0x39,  0xc2,  0x79,  0xc5,  0xce, 
 0xf5,  0xca,  0x59,  0x00,  0x86,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x34,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00,  0xf1,  0x6b,  0xe2,  0xa1,  0xc7,  0x04,  0x74,  0xe0, 
 0xc3,  0xf1,  0x3e,  0xe7,  0xdb,  0x57,  0xb0,  0x00,  0xaf,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00, 
 0xf1,  0x92,  0x81,  0x53,  0x9d,  0x9d,  0x5e,  0x70,  0x07,  0xc5,  0x50,  0x7f,  0xce,  0x35,  0xce,  0x00, 
 0x3e,  0x00,  0x00,  0x00,  0x02,  0x10,  0x00,  0x40,  0x58,  0x00,  0x00,  0x00,  0x54,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf2,  0x10,  0x53,  0xe4,  0x2b,  0xf7,  0xe1,  0x3b,  0x37,  0x09,  0x59,  0x76, 
 0x14,  0x3f,  0x08,  0x00,  0xfb,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x34,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00,  0xf2,  0x21,  0x92,  0xf8,  0xa8,  0x4a,  0xd4,  0xf2, 
 0x1f,  0xe2,  0x11,  0x8e,  0x18,  0x52,  0xf7,  0x00,  0x39,  0x01,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00, 
 0xf2,  0x71,  0xa6,  0xc6,  0xbc,  0xe2,  0x67,  0xef,  0xea,  0x2e,  0x25,  0xc0,  0x29,  0x6d,  0xed,  0x00, 
 0x88,  0x00,  0x00,  0x00, };
  return blob;
}
#endif  

template <> constexpr const char* TopicTraits<::kinatric::AppliedJointV1>::getTypeName()
{
  return "kinatric::AppliedJointV1";
}

template <> constexpr bool TopicTraits<::kinatric::AppliedJointV1>::isKeyless()
{
  return true;
}

#ifdef DDSCXX_HAS_TYPE_DISCOVERY
template<> constexpr unsigned int TopicTraits<::kinatric::AppliedJointV1>::type_map_blob_sz() { return 366; }
template<> constexpr unsigned int TopicTraits<::kinatric::AppliedJointV1>::type_info_blob_sz() { return 100; }
template<> inline const uint8_t * TopicTraits<::kinatric::AppliedJointV1>::type_map_blob() {
  static const uint8_t blob[] = {
 0x7b,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0xf1,  0x4a,  0xdc,  0x64,  0xc0,  0xc2,  0xcc,  0xb9, 
 0xbc,  0xb4,  0x4e,  0x5a,  0xe1,  0xea,  0x4a,  0x00,  0x63,  0x00,  0x00,  0x00,  0xf1,  0x51,  0x01,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x53,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x76,  0x94,  0xf4,  0xa6,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x47,  0xbc,  0xdc,  0xd7,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x26,  0xb5,  0x68,  0xe4,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x87,  0x22,  0x16,  0x52,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x16,  0xfc,  0x75,  0xc7,  0x00, 
 0xc1,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0xf2,  0xf8,  0x9e,  0xad,  0x9d,  0x8a,  0xb5,  0x66, 
 0x46,  0xc8,  0x2a,  0x50,  0x88,  0x93,  0x7a,  0x00,  0xa9,  0x00,  0x00,  0x00,  0xf2,  0x51,  0x01,  0x00, 
 0x21,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x19,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61, 
 0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x41,  0x70,  0x70,  0x6c,  0x69,  0x65,  0x64,  0x4a,  0x6f,  0x69, 
 0x6e,  0x74,  0x56,  0x31,  0x00,  0x00,  0x00,  0x00,  0x79,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00, 
 0x10,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00,  0x02,  0x00,  0x00,  0x00, 
 0x71,  0x00,  0x00,  0x00,  0x11,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00, 
 0x03,  0x00,  0x00,  0x00,  0x64,  0x71,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x11,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00,  0x03,  0x00,  0x00,  0x00,  0x6b,  0x70,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x11,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00, 
 0x03,  0x00,  0x00,  0x00,  0x6b,  0x64,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x15,  0x00,  0x00,  0x00, 
 0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00,  0x07,  0x00,  0x00,  0x00,  0x74,  0x61,  0x75,  0x5f, 
 0x66,  0x66,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x22,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0xf2,  0xf8,  0x9e,  0xad,  0x9d,  0x8a,  0xb5,  0x66,  0x46,  0xc8,  0x2a,  0x50,  0x88,  0x93,  0x7a,  0xf1, 
 0x4a,  0xdc,  0x64,  0xc0,  0xc2,  0xcc,  0xb9,  0xbc,  0xb4,  0x4e,  0x5a,  0xe1,  0xea,  0x4a, };
  return blob;
}
template<> inline const uint8_t * TopicTraits<::kinatric::AppliedJointV1>::type_info_blob() {
  static const uint8_t blob[] = {
 0x60,  0x00,  0x00,  0x00,  0x01,  0x10,  0x00,  0x40,  0x28,  0x00,  0x00,  0x00,  0x24,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf1,  0x4a,  0xdc,  0x64,  0xc0,  0xc2,  0xcc,  0xb9,  0xbc,  0xb4,  0x4e,  0x5a, 
 0xe1,  0xea,  0x4a,  0x00,  0x67,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x02,  0x10,  0x00,  0x40,  0x28,  0x00,  0x00,  0x00,  0x24,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf2,  0xf8,  0x9e,  0xad,  0x9d,  0x8a,  0xb5,  0x66,  0x46,  0xc8,  0x2a,  0x50, 
 0x88,  0x93,  0x7a,  0x00,  0xad,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00, };
  return blob;
}
#endif  

template <> constexpr const char* TopicTraits<::kinatric::LowCmdReceiptV1>::getTypeName()
{
  return "kinatric::LowCmdReceiptV1";
}

template <> constexpr bool TopicTraits<::kinatric::LowCmdReceiptV1>::isKeyless()
{
  return true;
}

#ifdef DDSCXX_HAS_TYPE_DISCOVERY
template<> constexpr unsigned int TopicTraits<::kinatric::LowCmdReceiptV1>::type_map_blob_sz() { return 1618; }
template<> constexpr unsigned int TopicTraits<::kinatric::LowCmdReceiptV1>::type_info_blob_sz() { return 196; }
template<> inline const uint8_t * TopicTraits<::kinatric::LowCmdReceiptV1>::type_map_blob() {
  static const uint8_t blob[] = {
 0x23,  0x02,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0xf1,  0x49,  0x9f,  0xf2,  0xca,  0x9f,  0xad,  0x09, 
 0x6f,  0x2a,  0x50,  0x0c,  0x1e,  0x6e,  0xe9,  0x00,  0x1c,  0x01,  0x00,  0x00,  0xf1,  0x51,  0x01,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x0c,  0x01,  0x00,  0x00,  0x0e,  0x00,  0x00,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x72,  0x12,  0x2c,  0xe9,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x7f,  0xc8,  0xef,  0x54,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x07,  0x72,  0xbc,  0xc3,  0xd0,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0xe5,  0xe5,  0xc0,  0x75,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0xbf,  0x82,  0xf1,  0x99,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0xbd,  0xab,  0x93,  0xf9,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0xc5,  0x04,  0xa2,  0x83,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0xc7,  0xec,  0x27,  0xb0,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x08,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0x59,  0x99,  0xa1,  0xa8,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x09,  0x00,  0x00,  0x00,  0x01,  0x00,  0x07,  0xa1,  0x10,  0x3b,  0x96,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x0a,  0x00,  0x00,  0x00,  0x01,  0x00,  0x07,  0x24,  0x9d,  0x37,  0x99,  0x00, 
 0x19,  0x00,  0x00,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x01,  0x00,  0xf1,  0x3e,  0x02,  0xfc,  0x25,  0xea, 
 0x9f,  0x5b,  0xea,  0x8d,  0x10,  0xec,  0xcd,  0xe9,  0xf3,  0x30,  0x32,  0xad,  0x6a,  0x00,  0x00,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x01,  0x00,  0x01,  0x83,  0x19,  0x96,  0xce,  0x00, 
 0x24,  0x00,  0x00,  0x00,  0x0d,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf1,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x14,  0xf1,  0x4a,  0xdc,  0x64,  0xc0,  0xc2,  0xcc,  0xb9,  0xbc,  0xb4,  0x4e, 
 0x5a,  0xe1,  0xea,  0x4a,  0xad,  0x84,  0x37,  0xd4,  0xf1,  0x3e,  0x02,  0xfc,  0x25,  0xea,  0x9f,  0x5b, 
 0xea,  0x8d,  0x10,  0xec,  0xcd,  0xe9,  0xf3,  0x00,  0x62,  0x00,  0x00,  0x00,  0xf1,  0x40,  0x01,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x20,  0x00,  0x00,  0x00,  0x52,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00, 
 0x0e,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0xc8,  0x27, 
 0xbb,  0x21,  0x00,  0x00,  0x0e,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x1f,  0x31,  0xe2,  0x39,  0x00,  0x00,  0x0e,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x00,  0x00,  0x96,  0x6a,  0x08,  0x8b,  0x00,  0x00,  0x0e,  0x00,  0x00,  0x00, 
 0x06,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x00,  0x00,  0x9c,  0xa6,  0xdb,  0x94,  0xf1,  0x4a, 
 0xdc,  0x64,  0xc0,  0xc2,  0xcc,  0xb9,  0xbc,  0xb4,  0x4e,  0x5a,  0xe1,  0xea,  0x4a,  0x00,  0x00,  0x00, 
 0x63,  0x00,  0x00,  0x00,  0xf1,  0x51,  0x01,  0x00,  0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x53,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x0a,  0x76,  0x94,  0xf4,  0xa6,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x0a,  0x47,  0xbc,  0xdc,  0xd7,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x0a,  0x26,  0xb5,  0x68,  0xe4,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x0a,  0x87,  0x22,  0x16,  0x52,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x0a,  0x16,  0xfc,  0x75,  0xc7,  0x00,  0xc1,  0x03,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00, 
 0xf2,  0x5d,  0x94,  0x42,  0x53,  0xe3,  0xfe,  0xe3,  0xb0,  0xaf,  0x25,  0xb9,  0xd7,  0x64,  0xac,  0x00, 
 0x02,  0x02,  0x00,  0x00,  0xf2,  0x51,  0x01,  0x00,  0x22,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x1a,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61,  0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x4c,  0x6f, 
 0x77,  0x43,  0x6d,  0x64,  0x52,  0x65,  0x63,  0x65,  0x69,  0x70,  0x74,  0x56,  0x31,  0x00,  0x00,  0x00, 
 0xd2,  0x01,  0x00,  0x00,  0x0e,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x08,  0x00,  0x06,  0x00,  0x00,  0x00,  0x6f,  0x77,  0x6e,  0x65,  0x72,  0x00,  0x00,  0x00, 
 0x19,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x00,  0x0b,  0x00,  0x00,  0x00, 
 0x73,  0x65,  0x73,  0x73,  0x69,  0x6f,  0x6e,  0x5f,  0x69,  0x64,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x18,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x07,  0x00,  0x0a,  0x00,  0x00,  0x00, 
 0x6f,  0x77,  0x6e,  0x65,  0x72,  0x5f,  0x70,  0x69,  0x64,  0x00,  0x00,  0x00,  0x13,  0x00,  0x00,  0x00, 
 0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x00,  0x05,  0x00,  0x00,  0x00,  0x74,  0x69,  0x63,  0x6b, 
 0x00,  0x00,  0x00,  0x00,  0x19,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x70,  0x6c,  0x61,  0x6e,  0x6e,  0x65,  0x64,  0x5f,  0x6e,  0x73,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x19,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x73,  0x61,  0x6d,  0x70,  0x6c,  0x65,  0x64,  0x5f,  0x6e,  0x73,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x1b,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0x00, 
 0x0d,  0x00,  0x00,  0x00,  0x63,  0x6f,  0x6d,  0x70,  0x6c,  0x65,  0x74,  0x65,  0x64,  0x5f,  0x6e,  0x73, 
 0x00,  0x00,  0x00,  0x00,  0x1e,  0x00,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0x00, 
 0x10,  0x00,  0x00,  0x00,  0x61,  0x70,  0x70,  0x6c,  0x79,  0x5f,  0x62,  0x65,  0x66,  0x6f,  0x72,  0x65, 
 0x5f,  0x6e,  0x73,  0x00,  0x00,  0x00,  0x00,  0x00,  0x1a,  0x00,  0x00,  0x00,  0x08,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x05,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x64,  0x65,  0x61,  0x64,  0x6c,  0x69,  0x6e,  0x65, 
 0x5f,  0x6e,  0x73,  0x00,  0x00,  0x00,  0x00,  0x00,  0x1d,  0x00,  0x00,  0x00,  0x09,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x07,  0x00,  0x0f,  0x00,  0x00,  0x00,  0x72,  0x65,  0x71,  0x75,  0x65,  0x73,  0x74,  0x65, 
 0x64,  0x5f,  0x6d,  0x61,  0x73,  0x6b,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x1c,  0x00,  0x00,  0x00, 
 0x0a,  0x00,  0x00,  0x00,  0x01,  0x00,  0x07,  0x00,  0x0e,  0x00,  0x00,  0x00,  0x61,  0x63,  0x63,  0x65, 
 0x70,  0x74,  0x65,  0x64,  0x5f,  0x6d,  0x61,  0x73,  0x6b,  0x00,  0x00,  0x00,  0x26,  0x00,  0x00,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x01,  0x00,  0xf2,  0x69,  0x42,  0x72,  0x1d,  0x04,  0x92,  0x15,  0x0a,  0x77, 
 0x1a,  0x25,  0x09,  0x34,  0x1d,  0x00,  0x00,  0x00,  0x08,  0x00,  0x00,  0x00,  0x6f,  0x75,  0x74,  0x63, 
 0x6f,  0x6d,  0x65,  0x00,  0x00,  0x00,  0x00,  0x00,  0x16,  0x00,  0x00,  0x00,  0x0c,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x01,  0x00,  0x08,  0x00,  0x00,  0x00,  0x70,  0x61,  0x73,  0x73,  0x69,  0x76,  0x65,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x2e,  0x00,  0x00,  0x00,  0x0d,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf2, 
 0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x14,  0xf2,  0xf8,  0x9e,  0xad,  0x9d,  0x8a,  0xb5, 
 0x66,  0x46,  0xc8,  0x2a,  0x50,  0x88,  0x93,  0x7a,  0x08,  0x00,  0x00,  0x00,  0x61,  0x70,  0x70,  0x6c, 
 0x69,  0x65,  0x64,  0x00,  0x00,  0x00,  0xf2,  0x69,  0x42,  0x72,  0x1d,  0x04,  0x92,  0x15,  0x0a,  0x77, 
 0x1a,  0x25,  0x09,  0x34,  0x1d,  0x00,  0x00,  0x00,  0xd2,  0x00,  0x00,  0x00,  0xf2,  0x40,  0x01,  0x00, 
 0x22,  0x00,  0x00,  0x00,  0x20,  0x00,  0x00,  0x00,  0x1a,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61, 
 0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x4c,  0x6f,  0x77,  0x43,  0x6d,  0x64,  0x4f,  0x75,  0x74,  0x63, 
 0x6f,  0x6d,  0x65,  0x56,  0x31,  0x00,  0x00,  0x00,  0xa2,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00, 
 0x22,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x10,  0x00,  0x00,  0x00,  0x52,  0x45,  0x43,  0x45,  0x49,  0x50,  0x54,  0x5f,  0x55,  0x4e,  0x4b,  0x4e, 
 0x4f,  0x57,  0x4e,  0x00,  0x00,  0x00,  0x00,  0x00,  0x23,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x11,  0x00,  0x00,  0x00,  0x52,  0x45,  0x43,  0x45, 
 0x49,  0x50,  0x54,  0x5f,  0x52,  0x45,  0x4a,  0x45,  0x43,  0x54,  0x45,  0x44,  0x00,  0x00,  0x00,  0x00, 
 0x22,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x10,  0x00,  0x00,  0x00,  0x52,  0x45,  0x43,  0x45,  0x49,  0x50,  0x54,  0x5f,  0x41,  0x50,  0x50,  0x4c, 
 0x49,  0x45,  0x44,  0x00,  0x00,  0x00,  0x00,  0x00,  0x22,  0x00,  0x00,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x03,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x10,  0x00,  0x00,  0x00,  0x52,  0x45,  0x43,  0x45, 
 0x49,  0x50,  0x54,  0x5f,  0x50,  0x41,  0x52,  0x54,  0x49,  0x41,  0x4c,  0x00,  0x00,  0x00,  0xf2,  0xf8, 
 0x9e,  0xad,  0x9d,  0x8a,  0xb5,  0x66,  0x46,  0xc8,  0x2a,  0x50,  0x88,  0x93,  0x7a,  0x00,  0x00,  0x00, 
 0xa9,  0x00,  0x00,  0x00,  0xf2,  0x51,  0x01,  0x00,  0x21,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x19,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61,  0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x41,  0x70, 
 0x70,  0x6c,  0x69,  0x65,  0x64,  0x4a,  0x6f,  0x69,  0x6e,  0x74,  0x56,  0x31,  0x00,  0x00,  0x00,  0x00, 
 0x79,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00,  0x10,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x0a,  0x00,  0x02,  0x00,  0x00,  0x00,  0x71,  0x00,  0x00,  0x00,  0x11,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00,  0x03,  0x00,  0x00,  0x00,  0x64,  0x71,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x11,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00, 
 0x03,  0x00,  0x00,  0x00,  0x6b,  0x70,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x11,  0x00,  0x00,  0x00, 
 0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00,  0x03,  0x00,  0x00,  0x00,  0x6b,  0x64,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x15,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x0a,  0x00, 
 0x07,  0x00,  0x00,  0x00,  0x74,  0x61,  0x75,  0x5f,  0x66,  0x66,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x5e,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0xf2,  0x5d,  0x94,  0x42,  0x53,  0xe3,  0xfe,  0xe3, 
 0xb0,  0xaf,  0x25,  0xb9,  0xd7,  0x64,  0xac,  0xf1,  0x49,  0x9f,  0xf2,  0xca,  0x9f,  0xad,  0x09,  0x6f, 
 0x2a,  0x50,  0x0c,  0x1e,  0x6e,  0xe9,  0xf2,  0x69,  0x42,  0x72,  0x1d,  0x04,  0x92,  0x15,  0x0a,  0x77, 
 0x1a,  0x25,  0x09,  0x34,  0x1d,  0xf1,  0x3e,  0x02,  0xfc,  0x25,  0xea,  0x9f,  0x5b,  0xea,  0x8d,  0x10, 
 0xec,  0xcd,  0xe9,  0xf3,  0xf2,  0xf8,  0x9e,  0xad,  0x9d,  0x8a,  0xb5,  0x66,  0x46,  0xc8,  0x2a,  0x50, 
 0x88,  0x93,  0x7a,  0xf1,  0x4a,  0xdc,  0x64,  0xc0,  0xc2,  0xcc,  0xb9,  0xbc,  0xb4,  0x4e,  0x5a,  0xe1, 
 0xea,  0x4a, };
  return blob;
}
template<> inline const uint8_t * TopicTraits<::kinatric::LowCmdReceiptV1>::type_info_blob() {
  static const uint8_t blob[] = {
 0xc0,  0x00,  0x00,  0x00,  0x01,  0x10,  0x00,  0x40,  0x58,  0x00,  0x00,  0x00,  0x54,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf1,  0x49,  0x9f,  0xf2,  0xca,  0x9f,  0xad,  0x09,  0x6f,  0x2a,  0x50,  0x0c, 
 0x1e,  0x6e,  0xe9,  0x00,  0x20,  0x01,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x34,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00,  0xf1,  0x3e,  0x02,  0xfc,  0x25,  0xea,  0x9f,  0x5b, 
 0xea,  0x8d,  0x10,  0xec,  0xcd,  0xe9,  0xf3,  0x00,  0x66,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00, 
 0xf1,  0x4a,  0xdc,  0x64,  0xc0,  0xc2,  0xcc,  0xb9,  0xbc,  0xb4,  0x4e,  0x5a,  0xe1,  0xea,  0x4a,  0x00, 
 0x67,  0x00,  0x00,  0x00,  0x02,  0x10,  0x00,  0x40,  0x58,  0x00,  0x00,  0x00,  0x54,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf2,  0x5d,  0x94,  0x42,  0x53,  0xe3,  0xfe,  0xe3,  0xb0,  0xaf,  0x25,  0xb9, 
 0xd7,  0x64,  0xac,  0x00,  0x06,  0x02,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x34,  0x00,  0x00,  0x00, 
 0x02,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00,  0xf2,  0x69,  0x42,  0x72,  0x1d,  0x04,  0x92,  0x15, 
 0x0a,  0x77,  0x1a,  0x25,  0x09,  0x34,  0x1d,  0x00,  0xd6,  0x00,  0x00,  0x00,  0x14,  0x00,  0x00,  0x00, 
 0xf2,  0xf8,  0x9e,  0xad,  0x9d,  0x8a,  0xb5,  0x66,  0x46,  0xc8,  0x2a,  0x50,  0x88,  0x93,  0x7a,  0x00, 
 0xad,  0x00,  0x00,  0x00, };
  return blob;
}
#endif  

template <> constexpr const char* TopicTraits<::kinatric::ExternalLowCmdOriginV1>::getTypeName()
{
  return "kinatric::ExternalLowCmdOriginV1";
}

template <> constexpr bool TopicTraits<::kinatric::ExternalLowCmdOriginV1>::isKeyless()
{
  return true;
}

#ifdef DDSCXX_HAS_TYPE_DISCOVERY
template<> constexpr unsigned int TopicTraits<::kinatric::ExternalLowCmdOriginV1>::type_map_blob_sz() { return 638; }
template<> constexpr unsigned int TopicTraits<::kinatric::ExternalLowCmdOriginV1>::type_info_blob_sz() { return 100; }
template<> inline const uint8_t * TopicTraits<::kinatric::ExternalLowCmdOriginV1>::type_map_blob() {
  static const uint8_t blob[] = {
 0xd3,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0xf1,  0x71,  0xbc,  0x74,  0x2b,  0x5c,  0x46,  0xf4, 
 0xae,  0x46,  0xa1,  0x13,  0x34,  0xf0,  0xf1,  0x00,  0xbb,  0x00,  0x00,  0x00,  0xf1,  0x51,  0x01,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0xab,  0x00,  0x00,  0x00,  0x09,  0x00,  0x00,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x72,  0x12,  0x2c,  0xe9,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x7f,  0xc8,  0xef,  0x54,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0xe5,  0xe5,  0xc0,  0x75,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0xed,  0x90,  0x9a,  0x97,  0x00, 
 0x0b,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0xe9,  0x2a,  0xda,  0xcf,  0x00, 
 0x16,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x10,  0x02,  0xe4,  0x2d,  0xb0,  0xf9,  0x00,  0x00,  0x16,  0x00,  0x00,  0x00, 
 0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x10,  0x02,  0xa8,  0x2f,  0xee,  0xe3,  0x00,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x05,  0xd9,  0x65,  0xc3,  0xc4,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x08,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x07,  0xeb,  0x0f,  0x68,  0x65,  0x00,  0x7a,  0x01,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0xf2,  0xca,  0xec,  0x89,  0x54,  0xba,  0xf2,  0x40,  0x60,  0x0d,  0x54,  0xe7,  0x12,  0xc1,  0x3d,  0x00, 
 0x62,  0x01,  0x00,  0x00,  0xf2,  0x51,  0x01,  0x00,  0x29,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x21,  0x00,  0x00,  0x00,  0x6b,  0x69,  0x6e,  0x61,  0x74,  0x72,  0x69,  0x63,  0x3a,  0x3a,  0x45,  0x78, 
 0x74,  0x65,  0x72,  0x6e,  0x61,  0x6c,  0x4c,  0x6f,  0x77,  0x43,  0x6d,  0x64,  0x4f,  0x72,  0x69,  0x67, 
 0x69,  0x6e,  0x56,  0x31,  0x00,  0x00,  0x00,  0x00,  0x2a,  0x01,  0x00,  0x00,  0x09,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x00,  0x06,  0x00,  0x00,  0x00, 
 0x6f,  0x77,  0x6e,  0x65,  0x72,  0x00,  0x00,  0x00,  0x19,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x08,  0x00,  0x0b,  0x00,  0x00,  0x00,  0x73,  0x65,  0x73,  0x73,  0x69,  0x6f,  0x6e,  0x5f, 
 0x69,  0x64,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x13,  0x00,  0x00,  0x00,  0x02,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x08,  0x00,  0x05,  0x00,  0x00,  0x00,  0x74,  0x69,  0x63,  0x6b,  0x00,  0x00,  0x00,  0x00, 
 0x1b,  0x00,  0x00,  0x00,  0x03,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x00,  0x0d,  0x00,  0x00,  0x00, 
 0x65,  0x64,  0x67,  0x65,  0x5f,  0x73,  0x65,  0x73,  0x73,  0x69,  0x6f,  0x6e,  0x00,  0x00,  0x00,  0x00, 
 0x1a,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00,  0x01,  0x00,  0x08,  0x00,  0x0c,  0x00,  0x00,  0x00, 
 0x67,  0x72,  0x61,  0x6e,  0x74,  0x5f,  0x65,  0x70,  0x6f,  0x63,  0x68,  0x00,  0x00,  0x00,  0x00,  0x00, 
 0x26,  0x00,  0x00,  0x00,  0x05,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x00,  0x00,  0x10,  0x02,  0x00,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x70,  0x61,  0x72,  0x74, 
 0x69,  0x63,  0x69,  0x70,  0x61,  0x6e,  0x74,  0x00,  0x00,  0x00,  0x00,  0x00,  0x21,  0x00,  0x00,  0x00, 
 0x06,  0x00,  0x00,  0x00,  0x01,  0x00,  0x90,  0xf3,  0x01,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0x10,  0x02,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00,  0x77,  0x72,  0x69,  0x74,  0x65,  0x72,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x1e,  0x00,  0x00,  0x00,  0x07,  0x00,  0x00,  0x00,  0x01,  0x00,  0x05,  0x00, 
 0x10,  0x00,  0x00,  0x00,  0x72,  0x65,  0x6c,  0x61,  0x79,  0x5f,  0x73,  0x6f,  0x75,  0x72,  0x63,  0x65, 
 0x5f,  0x6e,  0x73,  0x00,  0x00,  0x00,  0x00,  0x00,  0x1a,  0x00,  0x00,  0x00,  0x08,  0x00,  0x00,  0x00, 
 0x01,  0x00,  0x07,  0x00,  0x0c,  0x00,  0x00,  0x00,  0x63,  0x6f,  0x6d,  0x6d,  0x61,  0x6e,  0x64,  0x5f, 
 0x63,  0x72,  0x63,  0x00,  0x00,  0x00,  0x00,  0x00,  0x22,  0x00,  0x00,  0x00,  0x01,  0x00,  0x00,  0x00, 
 0xf2,  0xca,  0xec,  0x89,  0x54,  0xba,  0xf2,  0x40,  0x60,  0x0d,  0x54,  0xe7,  0x12,  0xc1,  0x3d,  0xf1, 
 0x71,  0xbc,  0x74,  0x2b,  0x5c,  0x46,  0xf4,  0xae,  0x46,  0xa1,  0x13,  0x34,  0xf0,  0xf1, };
  return blob;
}
template<> inline const uint8_t * TopicTraits<::kinatric::ExternalLowCmdOriginV1>::type_info_blob() {
  static const uint8_t blob[] = {
 0x60,  0x00,  0x00,  0x00,  0x01,  0x10,  0x00,  0x40,  0x28,  0x00,  0x00,  0x00,  0x24,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf1,  0x71,  0xbc,  0x74,  0x2b,  0x5c,  0x46,  0xf4,  0xae,  0x46,  0xa1,  0x13, 
 0x34,  0xf0,  0xf1,  0x00,  0xbf,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00,  0x02,  0x10,  0x00,  0x40,  0x28,  0x00,  0x00,  0x00,  0x24,  0x00,  0x00,  0x00, 
 0x14,  0x00,  0x00,  0x00,  0xf2,  0xca,  0xec,  0x89,  0x54,  0xba,  0xf2,  0x40,  0x60,  0x0d,  0x54,  0xe7, 
 0x12,  0xc1,  0x3d,  0x00,  0x66,  0x01,  0x00,  0x00,  0x00,  0x00,  0x00,  0x00,  0x04,  0x00,  0x00,  0x00, 
 0x00,  0x00,  0x00,  0x00, };
  return blob;
}
#endif  

}  
}  
}  
}  

namespace dds {
namespace topic {

template <>
struct topic_type_name<::kinatric::ActuatorDescriptionV1>
{
    static std::string value()
    {
      return org::eclipse::cyclonedds::topic::TopicTraits<::kinatric::ActuatorDescriptionV1>::getTypeName();
    }
};

template <>
struct topic_type_name<::kinatric::RobotDescriptionV1>
{
    static std::string value()
    {
      return org::eclipse::cyclonedds::topic::TopicTraits<::kinatric::RobotDescriptionV1>::getTypeName();
    }
};

template <>
struct topic_type_name<::kinatric::AppliedJointV1>
{
    static std::string value()
    {
      return org::eclipse::cyclonedds::topic::TopicTraits<::kinatric::AppliedJointV1>::getTypeName();
    }
};

template <>
struct topic_type_name<::kinatric::LowCmdReceiptV1>
{
    static std::string value()
    {
      return org::eclipse::cyclonedds::topic::TopicTraits<::kinatric::LowCmdReceiptV1>::getTypeName();
    }
};

template <>
struct topic_type_name<::kinatric::ExternalLowCmdOriginV1>
{
    static std::string value()
    {
      return org::eclipse::cyclonedds::topic::TopicTraits<::kinatric::ExternalLowCmdOriginV1>::getTypeName();
    }
};

}
}

REGISTER_TOPIC_TYPE(::kinatric::ActuatorDescriptionV1)
REGISTER_TOPIC_TYPE(::kinatric::RobotDescriptionV1)
REGISTER_TOPIC_TYPE(::kinatric::AppliedJointV1)
REGISTER_TOPIC_TYPE(::kinatric::LowCmdReceiptV1)
REGISTER_TOPIC_TYPE(::kinatric::ExternalLowCmdOriginV1)

namespace org{
namespace eclipse{
namespace cyclonedds{
namespace core{
namespace cdr{

template<>
::kinatric::ActuatorKindV1 enum_conversion<::kinatric::ActuatorKindV1>(uint32_t in);

template<>
propvec &get_type_props<::kinatric::ActuatorDescriptionV1>();

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool write(T& streamer, const ::kinatric::ActuatorDescriptionV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!write_string(streamer, instance.name(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.kind()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!write_string(streamer, instance.motor(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.has_position_limits()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!write(streamer, instance.hard_limits()[0], instance.hard_limits().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!write(streamer, instance.soft_limits()[0], instance.soft_limits().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.max_velocity_rad_s()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool write(S& str, const ::kinatric::ActuatorDescriptionV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::ActuatorDescriptionV1>();
  str.set_mode(cdr_stream::stream_mode::write, as_key);
  return write(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool read(T& streamer, ::kinatric::ActuatorDescriptionV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!read_string(streamer, instance.name(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.kind()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!read_string(streamer, instance.motor(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.has_position_limits()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!read(streamer, instance.hard_limits()[0], instance.hard_limits().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!read(streamer, instance.soft_limits()[0], instance.soft_limits().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.max_velocity_rad_s()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool read(S& str, ::kinatric::ActuatorDescriptionV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::ActuatorDescriptionV1>();
  str.set_mode(cdr_stream::stream_mode::read, as_key);
  return read(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool move(T& streamer, const ::kinatric::ActuatorDescriptionV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!move_string(streamer, instance.name(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.kind()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!move_string(streamer, instance.motor(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.has_position_limits()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!move(streamer, instance.hard_limits()[0], instance.hard_limits().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!move(streamer, instance.soft_limits()[0], instance.soft_limits().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.max_velocity_rad_s()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool move(S& str, const ::kinatric::ActuatorDescriptionV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::ActuatorDescriptionV1>();
  str.set_mode(cdr_stream::stream_mode::move, as_key);
  return move(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool max(T& streamer, const ::kinatric::ActuatorDescriptionV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!max_string(streamer, instance.name(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.kind()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!max_string(streamer, instance.motor(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.has_position_limits()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!max(streamer, instance.hard_limits()[0], instance.hard_limits().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!max(streamer, instance.soft_limits()[0], instance.soft_limits().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.max_velocity_rad_s()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool max(S& str, const ::kinatric::ActuatorDescriptionV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::ActuatorDescriptionV1>();
  str.set_mode(cdr_stream::stream_mode::max, as_key);
  return max(str, instance, props.data()); 
}

template<>
propvec &get_type_props<::kinatric::RobotDescriptionV1>();

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool write(T& streamer, const ::kinatric::RobotDescriptionV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!write_string(streamer, instance.model(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!write_string(streamer, instance.profile_hash(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.actuator_count()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(false, false))
        return false;
      {
      uint32_t se_1 = uint32_t(instance.actuators().size());
      if (se_1 > 20 &&
          streamer.status(serialization_status::write_bound_exceeded))
        return false;
      if (!write(streamer, se_1))
        return false;
      for (uint32_t i_1 = 0; i_1 < se_1; i_1++) {
      if (!write(streamer, instance.actuators()[i_1], prop))
        return false;
      }   
      }   
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!write(streamer, instance.command_max_velocity()[0], instance.command_max_velocity().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool write(S& str, const ::kinatric::RobotDescriptionV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::RobotDescriptionV1>();
  str.set_mode(cdr_stream::stream_mode::write, as_key);
  return write(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool read(T& streamer, ::kinatric::RobotDescriptionV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!read_string(streamer, instance.model(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!read_string(streamer, instance.profile_hash(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.actuator_count()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(false, false))
        return false;
      {
      uint32_t se_1 = uint32_t(instance.actuators().size());
      if (se_1 > 20 &&
          streamer.status(serialization_status::read_bound_exceeded))
        return false;
      if (!read(streamer, se_1))
        return false;
      instance.actuators().resize(se_1);
      for (uint32_t i_1 = 0; i_1 < se_1; i_1++) {
      if (!read(streamer, instance.actuators()[i_1], prop))
        return false;
      }   
      }   
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!read(streamer, instance.command_max_velocity()[0], instance.command_max_velocity().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool read(S& str, ::kinatric::RobotDescriptionV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::RobotDescriptionV1>();
  str.set_mode(cdr_stream::stream_mode::read, as_key);
  return read(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool move(T& streamer, const ::kinatric::RobotDescriptionV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!move_string(streamer, instance.model(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!move_string(streamer, instance.profile_hash(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.actuator_count()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(false, false))
        return false;
      {
      uint32_t se_1 = uint32_t(instance.actuators().size());
      if (se_1 > 20 &&
          streamer.status(serialization_status::move_bound_exceeded))
        return false;
      if (!move(streamer, se_1))
        return false;
      for (uint32_t i_1 = 0; i_1 < se_1; i_1++) {
      if (!move(streamer, instance.actuators()[i_1], prop))
        return false;
      }   
      }   
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!move(streamer, instance.command_max_velocity()[0], instance.command_max_velocity().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool move(S& str, const ::kinatric::RobotDescriptionV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::RobotDescriptionV1>();
  str.set_mode(cdr_stream::stream_mode::move, as_key);
  return move(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool max(T& streamer, const ::kinatric::RobotDescriptionV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!max_string(streamer, instance.model(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!max_string(streamer, instance.profile_hash(), 0))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.actuator_count()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(false, false))
        return false;
      {
      uint32_t se_1 = 20;
      if (!max(streamer, se_1))
        return false;
      for (uint32_t i_1 = 0; i_1 < se_1; i_1++) {
      if (!max(streamer, instance.actuators()[i_1], prop))
        return false;
      }   
      }   
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!max(streamer, instance.command_max_velocity()[0], instance.command_max_velocity().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool max(S& str, const ::kinatric::RobotDescriptionV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::RobotDescriptionV1>();
  str.set_mode(cdr_stream::stream_mode::max, as_key);
  return max(str, instance, props.data()); 
}

template<>
propvec &get_type_props<::kinatric::AppliedJointV1>();

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool write(T& streamer, const ::kinatric::AppliedJointV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.q()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.dq()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.kp()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.kd()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.tau_ff()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool write(S& str, const ::kinatric::AppliedJointV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::AppliedJointV1>();
  str.set_mode(cdr_stream::stream_mode::write, as_key);
  return write(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool read(T& streamer, ::kinatric::AppliedJointV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.q()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.dq()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.kp()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.kd()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.tau_ff()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool read(S& str, ::kinatric::AppliedJointV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::AppliedJointV1>();
  str.set_mode(cdr_stream::stream_mode::read, as_key);
  return read(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool move(T& streamer, const ::kinatric::AppliedJointV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.q()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.dq()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.kp()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.kd()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.tau_ff()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool move(S& str, const ::kinatric::AppliedJointV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::AppliedJointV1>();
  str.set_mode(cdr_stream::stream_mode::move, as_key);
  return move(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool max(T& streamer, const ::kinatric::AppliedJointV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.q()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.dq()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.kp()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.kd()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.tau_ff()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool max(S& str, const ::kinatric::AppliedJointV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::AppliedJointV1>();
  str.set_mode(cdr_stream::stream_mode::max, as_key);
  return max(str, instance, props.data()); 
}

template<>
::kinatric::LowCmdOutcomeV1 enum_conversion<::kinatric::LowCmdOutcomeV1>(uint32_t in);

template<>
propvec &get_type_props<::kinatric::LowCmdReceiptV1>();

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool write(T& streamer, const ::kinatric::LowCmdReceiptV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.owner()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.session_id()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.owner_pid()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.tick()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.planned_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.sampled_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.completed_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 7:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.apply_before_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 8:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.deadline_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 9:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.requested_mask()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 10:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.accepted_mask()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 11:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.outcome()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 12:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.passive()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 13:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, false))
        return false;
      for (const auto & a_1:instance.applied()) {   
      if (!write(streamer, a_1, prop))
        return false;
      }   
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool write(S& str, const ::kinatric::LowCmdReceiptV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::LowCmdReceiptV1>();
  str.set_mode(cdr_stream::stream_mode::write, as_key);
  return write(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool read(T& streamer, ::kinatric::LowCmdReceiptV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.owner()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.session_id()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.owner_pid()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.tick()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.planned_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.sampled_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.completed_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 7:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.apply_before_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 8:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.deadline_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 9:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.requested_mask()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 10:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.accepted_mask()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 11:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.outcome()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 12:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.passive()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 13:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, false))
        return false;
      for (auto & a_1:instance.applied()) {   
      if (!read(streamer, a_1, prop))
        return false;
      }   
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool read(S& str, ::kinatric::LowCmdReceiptV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::LowCmdReceiptV1>();
  str.set_mode(cdr_stream::stream_mode::read, as_key);
  return read(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool move(T& streamer, const ::kinatric::LowCmdReceiptV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.owner()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.session_id()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.owner_pid()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.tick()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.planned_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.sampled_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.completed_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 7:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.apply_before_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 8:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.deadline_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 9:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.requested_mask()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 10:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.accepted_mask()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 11:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.outcome()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 12:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.passive()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 13:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, false))
        return false;
      for (const auto & a_1:instance.applied()) {   
      if (!move(streamer, a_1, prop))
        return false;
      }   
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool move(S& str, const ::kinatric::LowCmdReceiptV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::LowCmdReceiptV1>();
  str.set_mode(cdr_stream::stream_mode::move, as_key);
  return move(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool max(T& streamer, const ::kinatric::LowCmdReceiptV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.owner()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.session_id()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.owner_pid()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.tick()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.planned_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.sampled_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.completed_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 7:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.apply_before_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 8:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.deadline_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 9:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.requested_mask()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 10:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.accepted_mask()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 11:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.outcome()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 12:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.passive()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 13:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, false))
        return false;
      for (const auto & a_1:instance.applied()) {   
      if (!max(streamer, a_1, prop))
        return false;
      }   
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool max(S& str, const ::kinatric::LowCmdReceiptV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::LowCmdReceiptV1>();
  str.set_mode(cdr_stream::stream_mode::max, as_key);
  return max(str, instance, props.data()); 
}

template<>
propvec &get_type_props<::kinatric::ExternalLowCmdOriginV1>();

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool write(T& streamer, const ::kinatric::ExternalLowCmdOriginV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.owner()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.session_id()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.tick()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.edge_session()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.grant_epoch()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!write(streamer, instance.participant()[0], instance.participant().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!write(streamer, instance.writer()[0], instance.writer().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 7:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.relay_source_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 8:
      if (!streamer.start_member(*prop))
        return false;
      if (!write(streamer, instance.command_crc()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool write(S& str, const ::kinatric::ExternalLowCmdOriginV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::ExternalLowCmdOriginV1>();
  str.set_mode(cdr_stream::stream_mode::write, as_key);
  return write(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool read(T& streamer, ::kinatric::ExternalLowCmdOriginV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.owner()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.session_id()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.tick()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.edge_session()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.grant_epoch()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!read(streamer, instance.participant()[0], instance.participant().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!read(streamer, instance.writer()[0], instance.writer().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 7:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.relay_source_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 8:
      if (!streamer.start_member(*prop))
        return false;
      if (!read(streamer, instance.command_crc()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool read(S& str, ::kinatric::ExternalLowCmdOriginV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::ExternalLowCmdOriginV1>();
  str.set_mode(cdr_stream::stream_mode::read, as_key);
  return read(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool move(T& streamer, const ::kinatric::ExternalLowCmdOriginV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.owner()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.session_id()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.tick()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.edge_session()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.grant_epoch()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!move(streamer, instance.participant()[0], instance.participant().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!move(streamer, instance.writer()[0], instance.writer().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 7:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.relay_source_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 8:
      if (!streamer.start_member(*prop))
        return false;
      if (!move(streamer, instance.command_crc()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool move(S& str, const ::kinatric::ExternalLowCmdOriginV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::ExternalLowCmdOriginV1>();
  str.set_mode(cdr_stream::stream_mode::move, as_key);
  return move(str, instance, props.data()); 
}

template<typename T, std::enable_if_t<std::is_base_of<cdr_stream, T>::value, bool> = true >
bool max(T& streamer, const ::kinatric::ExternalLowCmdOriginV1& instance, entity_properties_t *props) {
  (void)instance;
  if (!streamer.start_struct(*props))
    return false;
  auto prop = streamer.first_entity(props);
  while (prop) {
    switch (prop->m_id) {
      case 0:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.owner()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 1:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.session_id()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 2:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.tick()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 3:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.edge_session()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 4:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.grant_epoch()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 5:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!max(streamer, instance.participant()[0], instance.participant().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 6:
      if (!streamer.start_member(*prop))
        return false;
      if (!streamer.start_consecutive(true, true))
        return false;
      if (!max(streamer, instance.writer()[0], instance.writer().size()))
        return false;
      if (!streamer.finish_consecutive())
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 7:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.relay_source_ns()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
      case 8:
      if (!streamer.start_member(*prop))
        return false;
      if (!max(streamer, instance.command_crc()))
        return false;
      if (!streamer.finish_member(*prop))
        return false;
      break;
    }
    prop = streamer.next_entity(prop);
  }
  return streamer.finish_struct(*props);
}

template<typename S, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool max(S& str, const ::kinatric::ExternalLowCmdOriginV1& instance, bool as_key) {
  auto &props = get_type_props<::kinatric::ExternalLowCmdOriginV1>();
  str.set_mode(cdr_stream::stream_mode::max, as_key);
  return max(str, instance, props.data()); 
}

}  
}  
}  
}  
}  

#endif  

#include <kinatric/robot/d2/state/state_subscriber.hpp>
#include <kinatric/robot/d2/low_level/low_level_client.hpp>
#include <kinatric/robot/channel/channel_factory.hpp>
#include <kinatric/robot/channel/channel_subscriber.hpp>
#include <kinatric/idl/detail/status/d2_status.hpp>
#include "../native_layout.hpp"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <deque>
#include <mutex>
namespace kinatric::robot::d2 {
namespace {
using Json = nlohmann::json;
using String = std_msgs::msg::dds_::String_;
using LowState = kinatric::d2::msg::dds_::LowState_;
using Description = ::kinatric::RobotDescriptionV1;
using Receipt = ::kinatric::LowCmdReceiptV1;
using Origin = ::kinatric::ExternalLowCmdOriginV1;
bool Fresh(int64_t received, int64_t age) {
    const auto elapsed = StateSnapshot::NowMs() - received;
    return received > 0 && age > 0 && elapsed >= 0 && elapsed < age;
}
std::string Text(const Json &j, const char *key) {
    auto it = j.find(key);
    return it == j.end() || it->is_null() ? std::string{} : it->get<std::string>();
}
std::string Guid(const std::array<uint8_t, 16> &bytes) {
    constexpr char hex[] = "0123456789abcdef";
    std::string guid;
    guid.reserve(36);
    for (size_t i = 0; i < bytes.size(); ++i) {
        if (i == 4 || i == 6 || i == 8 || i == 10)
            guid.push_back('-');
        guid.push_back(hex[bytes[i] >> 4]);
        guid.push_back(hex[bytes[i] & 0xf]);
    }
    return guid;
}
bool SameCycle(const Receipt &receipt, const Origin &origin) {
    return receipt.owner() == origin.owner() && receipt.session_id() == origin.session_id() &&
           receipt.tick() == origin.tick();
}
template <class T, class Callback>
std::unique_ptr<ChannelSubscriber<T>> Listen(const char *topic, Callback callback,
                                             int depth = 64,
                                             SubscriptionQos qos = SubscriptionQos::BestEffort) {
    auto reader = std::make_unique<ChannelSubscriber<T>>(topic);
    reader->InitChannel([callback](const void *data) { callback(*static_cast<const T *>(data)); },
                        depth, qos);
    return reader;
}
} // namespace
int64_t StateSnapshot::NowMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}
bool StateSnapshot::Online(int64_t age) const {
    return Fresh(control.received_ms, age);
}
bool StateSnapshot::Authorized(int64_t age) const {
    return Online(age) && !participant.empty() &&
           control.authorization.participant == participant &&
           control.authorization.profile_ready && !control.authorization.local_stop_pending;
}
bool StateSnapshot::CanRequestStop(int64_t age) const {
    const auto &authority = control.authorization;
    if (!authority.automatic_claim)
        return Authorized(age);
    return Online(age) && !participant.empty() && authority.profile_ready &&
           !authority.local_stop_pending && control.hardware_phase == "active";
}
bool StateSnapshot::CanRequestControl(int64_t age) const {
    const auto &authority = control.authorization;
    return CanRequestStop(age) && !control.fault && !control.hardware_fault &&
           !control.sdk_blocked && !control.gamepad_damp_lock &&
           (authority.participant.empty() || authority.participant == participant);
}
bool StateSnapshot::JointFeedbackValid(int64_t age) const {
    return description.received_ms != 0 && Fresh(low_received_ms, age) &&
           Fresh(validity.received_ms, age) && low_crc_valid &&
           validity.has_tick && validity.joints && low_state.tick() == validity.tick;
}
bool StateSnapshot::ImuValid(int64_t age) const {
    if (!JointFeedbackValid(age) || !validity.imu)
        return false;
    double norm = 0;
    for (float x : low_state.imu_state().quaternion()) {
        if (!std::isfinite(x))
            return false;
        norm += double(x) * x;
    }
    for (float x : low_state.imu_state().gyroscope())
        if (!std::isfinite(x))
            return false;
    return norm > .25 && norm < 2.25;
}
bool RobotDescription::Matches(RobotModel expected) const {
    return received_ms && joint_count == detail::ActuatorCount(expected) &&
           detail::MatchesModel(model, expected);
}
bool RobotDescription::Supports(const std::string &service, const std::string &method) const {
    const auto *values = service == "sport"             ? &sport
                         : service == "motion_switcher" ? &motion_switcher
                         : service == "robot_state"     ? &robot_state
                                                        : nullptr;
    return received_ms && values &&
           std::find(values->begin(), values->end(), method) != values->end();
}
struct StateSubscriber::Impl {
    mutable std::mutex mutex; // Protects the snapshot across DDS callbacks and Read().
    StateSnapshot snapshot;
    FieldValidity pending_validity;
    struct Sample {
        LowState data;
        int64_t received;
    };
    std::deque<Sample> low_samples; // Buffers LowState samples for tick matching across topics.
    std::deque<Receipt> receipts;
    std::deque<Origin> origins;
    std::unique_ptr<ChannelSubscriber<String>> control, validity, operation, battery;
    std::unique_ptr<ChannelSubscriber<Description>> description;
    std::unique_ptr<ChannelSubscriber<Receipt>> receipt;
    std::unique_ptr<ChannelSubscriber<Origin>> origin;
    std::unique_ptr<ChannelSubscriber<LowState>> low;
    void Pair() {
        if (!snapshot.description.received_ms || !pending_validity.has_tick ||
            !pending_validity.joints)
            return;
        for (auto it = low_samples.rbegin(); it != low_samples.rend(); ++it)
            if (it->data.tick() == pending_validity.tick) {
                snapshot.validity = pending_validity;
                for (size_t i = 0; i < snapshot.description.joint_count; ++i) {
                    const auto &axis = it->data.motor_state()[i];
                    if (!std::isfinite(axis.q()) || !std::isfinite(axis.dq()) ||
                        !std::isfinite(axis.tau_est())) {
                        snapshot.low_crc_valid = false;
                        return;
                    }
                }
                snapshot.low_state = it->data;
                snapshot.low_received_ms = it->received;
                snapshot.low_crc_valid = true;
                return;
            }
    }
    void AcceptDescription(const Description &description_value) {
        std::lock_guard<std::mutex> lock(mutex);
        RobotDescription value;
        if (!detail::ValidLayout(description_value, RobotModel::D2) &&
            !detail::ValidLayout(description_value, RobotModel::D2W)) {
            snapshot.description = {};
            ++snapshot.malformed_messages;
            return;
        }
        value.received_ms = StateSnapshot::NowMs();
        value.model = description_value.model();
        value.profile_hash = description_value.profile_hash();
        value.joint_count = description_value.actuator_count();
        value.wire_motor_slots = detail::WireSlotCount;
        value.actuators = description_value.actuators();
        value.command_max_velocity = description_value.command_max_velocity();
        for (const auto &axis : value.actuators)
            value.joint_order.push_back(axis.name());
        value.joint_units = {"rad", "rad/s", "Nm"};
        if (snapshot.control.received_ms)
            value.authorization = snapshot.control.authorization.automatic_claim
                                      ? "automatic_participant_claim" : "local_participant_grant";
        // The native description carries layout data. Both supported models use this RPC contract.
        value.sport = {"Damp", "StopMove", "StandUp", "StandDown", "Move"};
        value.motion_switcher = {"CheckMode", "SelectMode", "ReleaseMode"};
        value.robot_state = {"ServiceList"};
        if (snapshot.description.received_ms &&
            (value.profile_hash != snapshot.description.profile_hash ||
             value.model != snapshot.description.model)) {
            low_samples.clear();
            receipts.clear();
            origins.clear();
            snapshot.low_crc_valid = false;
            snapshot.validity = {};
            pending_validity = {};
            snapshot.low_command = {};
        }
        snapshot.description = std::move(value);
        Pair();
    }
    void PairReceipt(const Receipt &received, const Origin &source) {
        const auto &last = snapshot.low_command.receipt;
        if (received.owner() == last.owner() && received.session_id() == last.session_id() &&
            received.tick() < last.tick())
            return;
        snapshot.low_command = {StateSnapshot::NowMs(), source, received};
    }
    void AcceptReceipt(const Receipt &value) {
        std::lock_guard<std::mutex> lock(mutex);
        const auto match = std::find_if(origins.begin(), origins.end(),
                                        [&](const Origin &s) { return SameCycle(value, s); });
        if (match != origins.end()) {
            PairReceipt(value, *match);
            origins.erase(match);
        } else {
            receipts.push_back(value);
            if (receipts.size() > 64)
                receipts.pop_front();
        }
    }
    void AcceptOrigin(const Origin &value) {
        std::lock_guard<std::mutex> lock(mutex);
        if (Guid(value.participant()) != snapshot.participant)
            return;
        const auto match = std::find_if(receipts.begin(), receipts.end(),
                                        [&](const Receipt &r) { return SameCycle(r, value); });
        if (match != receipts.end()) {
            PairReceipt(*match, value);
            receipts.erase(match);
        } else {
            origins.push_back(value);
            if (origins.size() > 64)
                origins.pop_front();
        }
    }
    void Accept(const std::string &topic, const std::string &text) {
        std::lock_guard<std::mutex> lock(mutex);
        try {
            const auto j = Json::parse(text);
            if (!j.is_object())
                throw std::invalid_argument("D2 status must be an object");
            const auto now = StateSnapshot::NowMs();
            if (topic == "control_state") {
                ControlState value;
                const auto &a = j.at("authorization");
                if (!a.is_object())
                    throw std::invalid_argument("authorization must be an object");
                value.authorization.participant = Text(a, "participant");
                value.authorization.reason = Text(a, "grant_reason");
                value.authorization.writer_guid = Text(a, "writer");
                value.authorization.relay_writer = Text(a, "relay_writer");
                value.authorization.profile_ready = a.value("profile_ready", false);
                value.authorization.epoch = a.at("grant_epoch").get<uint64_t>();
                if (a.contains("low_writer") && !a.at("low_writer").is_null())
                    value.authorization.low_writer = a.at("low_writer").get<uint64_t>();
                value.authorization.local_stop_pending = a.value("local_stop_pending", false);
                // RPC 1.0.0.1 is shared by both gateways. The automatic gateway
                // publishes last_activity_ns even while its control slot is idle.
                const auto activity = a.find("last_activity_ns");
                value.authorization.automatic_claim = activity != a.end() && activity->is_number_integer();
                if (value.authorization.automatic_claim)
                    value.authorization.last_activity_ns = activity->get<int64_t>();
                value.state = Text(j, "state");
                value.action_phase = Text(j, "action_phase");
                value.controller = Text(j, "controller");
                value.mode = j.value("mode", -1);
                value.fault_known = j.contains("fault") && j.at("fault").is_boolean();
                value.fault = value.fault_known && j.at("fault").get<bool>();
                value.sdk_blocked = j.value("sdk_blocked", false);
                value.gamepad_damp_lock = j.value("gamepad_damp_lock", false);
                if (j.contains("first_fault") && !j.at("first_fault").is_null())
                    value.first_fault = j.at("first_fault").is_string()
                                            ? j.at("first_fault").get<std::string>()
                                            : j.at("first_fault").dump();
                if (j.contains("hardware") && j.at("hardware").is_object()) {
                    const auto &h = j.at("hardware");
                    value.hardware_phase = Text(h, "phase");
                    value.hardware_fault_known = h.contains("fault") && h.at("fault").is_boolean();
                    value.hardware_fault = value.hardware_fault_known && h.at("fault").get<bool>();
                }
                value.received_ms = now;
                if (snapshot.description.received_ms)
                    snapshot.description.authorization = value.authorization.automatic_claim
                                                             ? "automatic_participant_claim"
                                                             : "local_participant_grant";
                snapshot.control = std::move(value);
            } else if (topic == "state_validity") {
                FieldValidity value;
                value.source = Text(j, "source");
                value.environment = Text(j, "environment");
                value.has_tick = j.contains("tick") && j.at("tick").is_number_unsigned();
                if (value.has_tick)
                    value.tick = j.at("tick").get<uint32_t>();
                value.joints = j.value("joints", false);
                value.imu = j.value("imu", false);
                value.acceleration = j.value("acceleration", false);
                value.temperature = j.value("temperature", false);
                value.sport_mode = j.value("sport_mode", false);
                value.odometry = j.value("odometry", false);
                value.bms = j.value("bms", false);
                value.foot_force = j.value("foot_force", false);
                value.received_ms = now;
                pending_validity = std::move(value);
                if (!pending_validity.has_tick || !pending_validity.joints) {
                    snapshot.validity = pending_validity;
                    snapshot.low_crc_valid = false;
                } else {
                    // Keep the last complete pair while the new validity and LowState
                    // are still arriving over independent topics.
                    Pair();
                }
            } else if (topic == "battery") {
                BatteryState value;
                value.available = j.value("available", false);
                value.connected = j.value("connected", false);
                value.sequence = j.value("sequence", uint64_t{});
                value.sampled_ns = j.value("sampled_ns", int64_t{});
                value.percentage = j.value("percentage", 0.0);
                value.voltage = j.value("voltage", 0.0);
                value.current = j.value("current", 0.0);
                value.valid = value.available && value.connected && j.value("valid", false) &&
                              value.sampled_ns > 0 && std::isfinite(value.percentage) &&
                              value.percentage >= 0 && value.percentage <= 1;
                value.received_ms = now;
                snapshot.battery = value;
            } else {
                OperationState value;
                value.participant = Text(j, "participant");
                if (value.participant != snapshot.participant)
                    return;
                value.grant_epoch = j.at("grant_epoch").get<uint64_t>();
                value.code = j.at("code").get<int32_t>();
                value.writer = j.at("writer").get<uint64_t>();
                value.service = Text(j, "service");
                value.topic = Text(j, "topic");
                value.status = Text(j, "status");
                value.stage = Text(j, "stage");
                value.reason = Text(j, "reason");
                value.writer_guid = Text(j, "writer_guid");
                value.edge_session = j.value("edge_session", uint64_t{});
                value.crc = j.value("crc", uint32_t{});
                value.source_ns = j.value("source_ns", int64_t{});
                value.relay_source_ns = j.value("relay_source_ns", int64_t{});
                value.request_id = j.value("id", int64_t(0));
                value.api_id = j.value("api_id", 0);
                value.noreply = j.value("noreply", false);
                value.received_ms = now;
                snapshot.operation = std::move(value);
            }
        } catch (const std::exception &) {
            ++snapshot.malformed_messages;
        }
    }
    void Close() {
        // Join the subscriber threads before locking the mutex to clear the snapshot.
        control.reset();
        validity.reset();
        description.reset();
        operation.reset();
        battery.reset();
        receipt.reset();
        origin.reset();
        low.reset();
        std::lock_guard<std::mutex> lock(mutex);
        snapshot = StateSnapshot{};
        pending_validity = {};
        low_samples.clear();
        origins.clear();
        receipts.clear();
    }
    ~Impl() {
        Close();
    }
};
StateSubscriber::StateSubscriber() : impl_(std::make_unique<Impl>()) {}
StateSubscriber::~StateSubscriber() = default;
void StateSubscriber::Init() {
    if (impl_->control)
        return;
    {
        const auto guid = ChannelFactory::Instance()->GetParticipantGuid();
        std::lock_guard<std::mutex> lock(impl_->mutex);
        impl_->snapshot.participant = guid;
    }
    try {
        const auto add = [this](const char *name, SubscriptionQos qos = SubscriptionQos::BestEffort) {
            const auto topic = std::string("rt/kinatric/") + name;
            return Listen<String>(topic.c_str(), [this, name](const String &message) {
                impl_->Accept(name, message.data());
            }, qos == SubscriptionQos::Retained ? 1 : 64, qos);
        };
        impl_->control = add("control_state");
        impl_->validity = add("state_validity");
        impl_->operation = add("operation_state");
        impl_->battery = add("battery", SubscriptionQos::Retained);
        impl_->description = Listen<Description>(detail::DescriptionTopic,
            [this](const Description &message) { impl_->AcceptDescription(message); },
            1, SubscriptionQos::Retained);
        impl_->receipt = Listen<Receipt>("rt/kinatric/lowcmd_receipt",
            [this](const Receipt &message) { impl_->AcceptReceipt(message); },
            64, SubscriptionQos::Reliable);
        impl_->origin = Listen<Origin>("rt/kinatric/external_lowcmd_origin",
            [this](const Origin &message) { impl_->AcceptOrigin(message); },
            64, SubscriptionQos::Reliable);
        impl_->low = std::make_unique<ChannelSubscriber<LowState>>("rt/lowstate");
        impl_->low->InitChannel(
            [this](const void *ptr) {
                const auto &value = *static_cast<const LowState *>(ptr);
                const bool valid = value.head() == std::array<uint8_t, 2>{0xfe, 0xef} &&
                                   value.level_flag() == 0xff && VerifyCrc(value);
                std::lock_guard<std::mutex> lock(impl_->mutex);
                if (!valid) {
                    ++impl_->snapshot.malformed_messages;
                    return;
                }
                impl_->low_samples.push_back({value, StateSnapshot::NowMs()});
                if (impl_->low_samples.size() > 32)
                    impl_->low_samples.pop_front();
                impl_->Pair();
            },
            64);
    } catch (...) {
        impl_->Close();
        throw;
    }
}
void StateSubscriber::Close() {
    impl_->Close();
}
StateSnapshot StateSubscriber::Read() const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return impl_->snapshot;
}
} // namespace kinatric::robot::d2

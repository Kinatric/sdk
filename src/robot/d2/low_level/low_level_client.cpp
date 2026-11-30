#include <kinatric/robot/d2/low_level/low_level_client.hpp>
#include <kinatric/robot/client/client.hpp>
#include <kinatric/robot/channel/channel_publisher.hpp>
#include <kinatric/robot/channel/channel_subscriber.hpp>
#include "../native_layout.hpp"
#include <cmath>
namespace kinatric::robot::d2 {
using LowCmd = kinatric::d2::msg::dds_::LowCmd_;
struct LowLevelClient::Impl {
    explicit Impl(RobotModel expected) : model(expected) {}
    const RobotModel model;
    std::atomic<bool> model_matches{false};
    std::unique_ptr<ChannelSubscriber<::kinatric::RobotDescriptionV1>> description;
    std::unique_ptr<ChannelPublisher<LowCmd>> publisher;
};
LowLevelClient::LowLevelClient() : LowLevelClient(RobotModel::D2) {}
LowLevelClient::LowLevelClient(RobotModel model) : impl_(std::make_unique<Impl>(model)) {}
LowLevelClient::~LowLevelClient() = default;
void LowLevelClient::Init() {
    if (!impl_->publisher) {
        auto p = std::make_unique<ChannelPublisher<LowCmd>>("rt/lowcmd");
        auto description = std::make_unique<ChannelSubscriber<::kinatric::RobotDescriptionV1>>(
            detail::DescriptionTopic);
        p->InitChannel();
        description->InitChannel([state = impl_.get()](const void *message) {
            state->model_matches = detail::ValidLayout(
                *static_cast<const ::kinatric::RobotDescriptionV1 *>(message), state->model);
        }, 1, SubscriptionQos::Retained);
        impl_->description = std::move(description);
        impl_->publisher = std::move(p);
    }
}
LowCmd LowLevelClient::MakeNeutralCommand() {
    LowCmd command;
    command.head() = {0xfe, 0xef};
    command.level_flag() = 0xff;
    for (auto &motor : command.motor_cmd()) {
        motor.mode() = 1;
        motor.q() = 2.146e9f;
        motor.dq() = 16000.f;
    }
    command.crc() = CalculateCrc(command);
    return command;
}
int32_t LowLevelClient::MakeHoldCommand(const StateSnapshot &measured,
                                        const std::array<float, JointCount> &kp,
                                        const std::array<float, JointCount> &kd, LowCmd &output) {
    return MakeHoldCommand(RobotModel::D2, measured, kp, kd, output);
}
int32_t LowLevelClient::MakeHoldCommand(RobotModel model, const StateSnapshot &measured,
                                        const std::array<float, JointCount> &kp,
                                        const std::array<float, JointCount> &kd, LowCmd &output) {
    if (!measured.description.Matches(model) || !measured.JointFeedbackValid(100))
        return error::Data;
    auto command = MakeNeutralCommand();
    for (size_t i = 0; i < JointCount; ++i) {
        const auto q = measured.low_state.motor_state()[i].q();
        if (!std::isfinite(q) || !std::isfinite(kp[i]) || !std::isfinite(kd[i]) || kp[i] < 0 ||
            kd[i] < 0)
            return error::InvalidParameter;
        auto &motor = command.motor_cmd()[i];
        motor.q() = q;
        motor.dq() = 0;
        motor.kp() = kp[i];
        motor.kd() = kd[i];
    }
    command.crc() = CalculateCrc(command);
    output = std::move(command);
    return 0;
}
int32_t LowLevelClient::Write(const LowCmd &input, int64_t wait) {
    if (!impl_->publisher)
        return error::ApiNotRegistered;
    if (wait < 0 || input.head() != std::array<uint8_t, 2>{0xfe, 0xef} ||
        input.level_flag() != 0xff)
        return error::InvalidParameter;
    const auto active_slots = detail::ActuatorCount(impl_->model);
    for (size_t i = 0; i < input.motor_cmd().size(); ++i) {
        const auto &m = input.motor_cmd()[i];
        if (!std::isfinite(m.q()) || !std::isfinite(m.dq()) || !std::isfinite(m.tau()) ||
            !std::isfinite(m.kp()) || !std::isfinite(m.kd()) || m.kp() < 0 || m.kd() < 0)
            return error::InvalidParameter;
        const bool neutral = m.kp() == 0 && m.kd() == 0 && m.tau() == 0 &&
                             (m.q() == 0 || m.q() == 2.146e9f) &&
                             (m.dq() == 0 || m.dq() == 16000.f);
        if (m.mode() > 1 || ((i >= active_slots || m.mode() == 0) && !neutral) ||
            (i >= JointCount && i < active_slots && m.kp() != 0))
            return error::InvalidParameter;
    }
    if (!impl_->model_matches)
        return error::Data;
    auto command = input;
    command.crc() = CalculateCrc(command);
    return impl_->publisher->Write(command, wait) ? error::Ok : error::Send;
}
} // namespace kinatric::robot::d2

#include <kinatric/robot/d2w/low_level/low_level_client.hpp>
#include <kinatric/robot/client/client.hpp>
#include <cmath>

namespace kinatric::robot::d2w {
int32_t LowLevelClient::SetWheelTarget(LowCmd &command, size_t wheel, float velocity, float kd) {
    if (wheel >= WheelCount || !std::isfinite(velocity) || !std::isfinite(kd) || kd < 0)
        return error::InvalidParameter;
    auto &slot = command.motor_cmd()[LegJointCount + wheel];
    slot.mode() = 1;
    slot.q() = 2.146e9f;
    slot.dq() = velocity;
    slot.kp() = 0;
    slot.kd() = kd;
    slot.tau() = 0;
    command.crc() = CalculateCrc(command);
    return error::Ok;
}
} // namespace kinatric::robot::d2w

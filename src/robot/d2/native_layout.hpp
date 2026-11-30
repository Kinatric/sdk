#pragma once

#include <kinatric/robot/d2/state/state_subscriber.hpp>
#include <algorithm>

namespace kinatric::robot::d2::detail {
inline constexpr size_t WheelCount = 4;
inline constexpr size_t WireSlotCount = 20;
inline constexpr const char *DescriptionTopic = "rt/kinatric/robot_description";

inline size_t ActuatorCount(RobotModel model) {
    return model == RobotModel::D2W ? JointCount + WheelCount : JointCount;
}

inline bool MatchesModel(const std::string &name, RobotModel model) {
    return model == RobotModel::D2W ? name == "d2w" : name == "d2" || name == "Kinatric D2";
}

inline bool ValidLayout(const ::kinatric::RobotDescriptionV1 &value, RobotModel model) {
    const auto &axes = value.actuators();
    return MatchesModel(value.model(), model) && value.actuator_count() == ActuatorCount(model) &&
           axes.size() == value.actuator_count() &&
           std::all_of(axes.begin(), axes.begin() + JointCount, [](const auto &a) {
               return a.kind() == ::kinatric::ActuatorKindV1::POSITION_ACTUATOR && !a.name().empty();
           }) &&
           std::all_of(axes.begin() + JointCount, axes.end(), [](const auto &a) {
               return a.kind() == ::kinatric::ActuatorKindV1::VELOCITY_ACTUATOR && !a.name().empty();
           });
}
} // namespace kinatric::robot::d2::detail

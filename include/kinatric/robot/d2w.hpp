#pragma once

#include <kinatric/robot/d2.hpp>
#include <kinatric/robot/d2w/low_level/low_level_client.hpp>

namespace kinatric::robot::d2w {
using d2::AuthorizationState;
using d2::BatteryState;
using d2::ControlState;
using d2::FieldValidity;
using d2::LowCommandFeedback;
using d2::MotionSwitcherClient;
using d2::OperationState;
using d2::RobotDescription;
using d2::RobotModel;
using d2::RobotStateClient;
using d2::ServiceState;
using d2::SportClient;
using d2::StateSnapshot;
using d2::StateSubscriber;
} // namespace kinatric::robot::d2w

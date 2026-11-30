#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/MotorState_.hpp>
namespace kinatric::d2::msg::dds_ {
// Position, velocity, torque estimate and status for one motor slot. This alias preserves the DDS wire type.
using MotorState_ = ::unitree_go::msg::dds_::MotorState_;
}

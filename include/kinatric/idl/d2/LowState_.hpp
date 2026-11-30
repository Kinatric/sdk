#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/LowState_.hpp>
namespace kinatric::d2::msg::dds_ {
// Low-level actuator, IMU, battery and peripheral feedback. This alias preserves the DDS wire type.
using LowState_ = ::unitree_go::msg::dds_::LowState_;
}

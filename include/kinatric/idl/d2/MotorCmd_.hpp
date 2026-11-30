#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/MotorCmd_.hpp>
namespace kinatric::d2::msg::dds_ {
// Target values and gains for one motor slot. This alias preserves the DDS wire type.
using MotorCmd_ = ::unitree_go::msg::dds_::MotorCmd_;
}

#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/IMUState_.hpp>
namespace kinatric::d2::msg::dds_ {
// Orientation, inertial measurements and temperature. This alias preserves the DDS wire type.
using IMUState_ = ::unitree_go::msg::dds_::IMUState_;
}

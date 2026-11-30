#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/SportModeState_.hpp>
namespace kinatric::d2::msg::dds_ {
// High-level motion state, pose and velocity. This alias preserves the DDS wire type.
using SportModeState_ = ::unitree_go::msg::dds_::SportModeState_;
}

#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/PathPoint_.hpp>
namespace kinatric::d2::msg::dds_ {
// Time, pose and velocity at a trajectory waypoint. This alias preserves the DDS wire type.
using PathPoint_ = ::unitree_go::msg::dds_::PathPoint_;
}

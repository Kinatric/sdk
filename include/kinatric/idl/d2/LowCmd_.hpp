#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/LowCmd_.hpp>
namespace kinatric::d2::msg::dds_ {
// Low-level actuator and peripheral command frame. This alias preserves the DDS wire type.
using LowCmd_ = ::unitree_go::msg::dds_::LowCmd_;
}

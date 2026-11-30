#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/TimeSpec_.hpp>
namespace kinatric::d2::msg::dds_ {
// Timestamp split into seconds and nanoseconds. This alias preserves the DDS wire type.
using TimeSpec_ = ::unitree_go::msg::dds_::TimeSpec_;
}

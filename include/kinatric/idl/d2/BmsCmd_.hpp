#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/BmsCmd_.hpp>
namespace kinatric::d2::msg::dds_ {
// Battery management command. This alias preserves the DDS wire type.
using BmsCmd_ = ::unitree_go::msg::dds_::BmsCmd_;
}

#pragma once
#include <kinatric/common/version.hpp>
#include <kinatric/idl/d2/detail/BmsState_.hpp>
namespace kinatric::d2::msg::dds_ {
// Battery management status and cell measurements. This alias preserves the DDS wire type.
using BmsState_ = ::unitree_go::msg::dds_::BmsState_;
}

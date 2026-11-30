#ifndef OMG_DDS_CORE_T_STATUS_CONDITION_HPP_
#define OMG_DDS_CORE_T_STATUS_CONDITION_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/status/State.hpp>
#include <dds/core/cond/Condition.hpp>
#include <dds/core/cond/detail/StatusCondition.hpp>
#include <dds/core/Entity.hpp>

namespace dds
{
namespace core
{
namespace cond
{
template <typename DELEGATE>
class TStatusCondition;
}
}
}

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

template <typename DELEGATE>
class dds::core::cond::TStatusCondition : public dds::core::cond::TCondition<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_DELEGATE_C(TStatusCondition, dds::core::cond::TCondition, DELEGATE)
    OMG_DDS_EXPLICIT_REF_BASE(TStatusCondition, dds::core::cond::Condition)

     \
\
\
\
\
\
\
\

    TStatusCondition(const dds::core::Entity& e);

     \
\
\
\
\
\
\
\
\
\
\
\
\
\

    template <typename FUN>
    TStatusCondition(const dds::core::Entity& e, FUN functor);

public:
     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    void
    enabled_statuses(const ::dds::core::status::StatusMask& status) const;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    const ::dds::core::status::StatusMask enabled_statuses() const;

     \
\
\
\
\
\
\

    const dds::core::Entity& entity() const;
};

#endif   

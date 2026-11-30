#ifndef OMG_TDDS_CORE_COND_GUARD_CONDITION_HPP_
#define OMG_TDDS_CORE_COND_GUARD_CONDITION_HPP_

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


#include <dds/core/cond/Condition.hpp>


namespace dds
{
namespace core
{
namespace cond
{
template <typename DELEGATE>
class TGuardCondition;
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

template <typename DELEGATE>
class dds::core::cond::TGuardCondition : public dds::core::cond::TCondition<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_NO_DC(TGuardCondition, dds::core::cond::TCondition, DELEGATE)
    OMG_DDS_EXPLICIT_REF_BASE(TGuardCondition, dds::core::cond::Condition)

public:
     \
\
\
\
\
\
\

    TGuardCondition();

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
    TGuardCondition(FUN functor);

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

    void trigger_value(bool value);

     \
\

    bool trigger_value();
};

#endif  

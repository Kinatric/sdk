#ifndef OMG_TDDS_CORE_WAIT_SET_HPP_
#define OMG_TDDS_CORE_WAIT_SET_HPP_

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


#include <vector>

#include <dds/core/types.hpp>
#include <dds/core/Duration.hpp>
#include <dds/core/cond/Condition.hpp>

namespace dds
{
namespace core
{
namespace cond
{
template <typename DELEGATE>
class TWaitSet;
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
class dds::core::cond::TWaitSet : public dds::core::Reference<DELEGATE>
{
public:
    typedef std::vector<dds::core::cond::Condition> ConditionSeq;

public:
    OMG_DDS_REF_TYPE_NO_DC(TWaitSet, dds::core::Reference, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TWaitSet)

public:
     \
\
\
\
\
\
\
\

    TWaitSet();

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

    const ConditionSeq wait(const dds::core::Duration& timeout);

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

    const ConditionSeq wait();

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

    ConditionSeq& wait(ConditionSeq& triggered,
                       const dds::core::Duration& timeout);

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

    ConditionSeq& wait(ConditionSeq& triggered);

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

    void dispatch();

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

    void dispatch(const dds::core::Duration& timeout);

public:
     
    TWaitSet& operator +=(const dds::core::cond::Condition& cond);

     
    TWaitSet& operator -=(const dds::core::cond::Condition& cond);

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

    TWaitSet& attach_condition(const dds::core::cond::Condition& cond);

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

    bool detach_condition(const dds::core::cond::Condition& cond);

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

    const ConditionSeq conditions() const;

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

    ConditionSeq& conditions(ConditionSeq& conds) const;
};

#endif  

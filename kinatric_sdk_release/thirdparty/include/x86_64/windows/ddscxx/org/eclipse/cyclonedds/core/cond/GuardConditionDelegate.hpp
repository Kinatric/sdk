 \
\
\
\
\
\
\
\
\
\



 \
\


#ifndef CYCLONEDDS_CORE_GUARD_CONDITION_DELEGATE_HPP_
#define CYCLONEDDS_CORE_GUARD_CONDITION_DELEGATE_HPP_

#include <org/eclipse/cyclonedds/core/cond/ConditionDelegate.hpp>

namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace core
{
namespace cond
{

class OMG_DDS_API GuardConditionDelegate :
                         public org::eclipse::cyclonedds::core::cond::ConditionDelegate
{
public:
    GuardConditionDelegate();

    ~GuardConditionDelegate();

    void close();

    virtual bool trigger_value() const;

    void trigger_value(bool value);
};

}
}
}
}
}

#endif   

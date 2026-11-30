 \
\
\
\
\
\
\
\
\
\

#ifndef CYCLONEDDS_DDS_CORE_COND_TCONDITION_IMPL_HPP_
#define CYCLONEDDS_DDS_CORE_COND_TCONDITION_IMPL_HPP_

 \
\


 \
\

#include <dds/core/detail/ReferenceImpl.hpp>
#include <dds/core/cond/TCondition.hpp>
#include <org/eclipse/cyclonedds/core/ReportUtils.hpp>

 
namespace dds
{
namespace core
{
namespace cond
{

template <typename DELEGATE>
template <typename Functor>
void TCondition<DELEGATE>::handler(Functor func)
{
    this->delegate()->set_handler(func);
}

template <typename DELEGATE>
void TCondition<DELEGATE>::reset_handler()
{
    this->delegate()->reset_handler();
}

template <typename DELEGATE>
void TCondition<DELEGATE>::dispatch()
{
    this->delegate()->dispatch();
}

template <typename DELEGATE>
bool TCondition<DELEGATE>::trigger_value() const
{
    return this->delegate()->trigger_value();
}

}
}
}
 

#endif  

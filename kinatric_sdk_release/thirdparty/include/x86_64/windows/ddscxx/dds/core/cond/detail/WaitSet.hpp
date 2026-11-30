 \
\
\
\
\
\
\
\
\
\

#ifndef CYCLONEDDS_DDS_CORE_COND_DETAIL_WAITSET_HPP_
#define CYCLONEDDS_DDS_CORE_COND_DETAIL_WAITSET_HPP_

 \
\


 

#include <dds/core/cond/detail/TWaitSetImpl.hpp>
#include <org/eclipse/cyclonedds/core/cond/WaitSetDelegate.hpp>

namespace dds
{
namespace core
{
namespace cond
{
namespace detail
{
typedef dds::core::cond::TWaitSet<org::eclipse::cyclonedds::core::cond::WaitSetDelegate> WaitSet;
}
}
}
}

 

#endif  

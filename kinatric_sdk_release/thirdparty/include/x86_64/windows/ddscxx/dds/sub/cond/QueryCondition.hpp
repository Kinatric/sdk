#ifndef OMG_DDS_SUB_COND_QUERY_CONDITION_HPP_
#define OMG_DDS_SUB_COND_QUERY_CONDITION_HPP_


 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/sub/cond/detail/QueryCondition.hpp>
#include <dds/sub/Query.hpp>
#include <dds/sub/cond/detail/TQueryConditionImpl.hpp>

#ifdef OMG_DDS_CONTENT_SUBSCRIPTION_SUPPORT

namespace dds
{
namespace sub
{
namespace cond
{
typedef dds::sub::cond::detail::QueryCondition QueryCondition;
}
}
}

#endif   

#endif  

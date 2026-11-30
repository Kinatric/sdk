#ifndef OMG_DDS_CORE_POLICY_DETAIL_QOS_POLICY_COUNT_HPP_
#define OMG_DDS_CORE_POLICY_DETAIL_QOS_POLICY_COUNT_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/policy/detail/TQosPolicyCountImpl.hpp>
#include <org/eclipse/cyclonedds/core/policy/QosPolicyCountDelegate.hpp>

namespace dds { namespace core { namespace policy { namespace detail {
	typedef dds::core::policy::TQosPolicyCount<org::eclipse::cyclonedds::core::policy::QosPolicyCountDelegate> QosPolicyCount;
} } } }

#endif  

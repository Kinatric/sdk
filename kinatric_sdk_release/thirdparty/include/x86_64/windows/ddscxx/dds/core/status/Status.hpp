#ifndef OMG_DDS_CORE_STATUS_STATUS_HPP_
#define OMG_DDS_CORE_STATUS_STATUS_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/status/detail/Status.hpp>
#include <dds/core/status/State.hpp>

namespace dds
{
namespace core
{
namespace status
{

class DataAvailableStatus
{
     
};


class DataOnReadersStatus
{
     
};

 
template <typename STATUS>
StatusMask get_status();

typedef ::dds::core::status::detail::InconsistentTopicStatus
InconsistentTopicStatus;

typedef ::dds::core::status::detail::LivelinessChangedStatus
LivelinessChangedStatus;

typedef ::dds::core::status::detail::LivelinessLostStatus
LivelinessLostStatus;

typedef ::dds::core::status::detail::OfferedDeadlineMissedStatus
OfferedDeadlineMissedStatus;

typedef ::dds::core::status::detail::OfferedIncompatibleQosStatus
OfferedIncompatibleQosStatus;

typedef ::dds::core::status::detail::PublicationMatchedStatus
PublicationMatchedStatus;

class SampleRejectedState;

typedef ::dds::core::status::detail::SampleRejectedStatus
SampleRejectedStatus;

typedef ::dds::core::status::detail::RequestedDeadlineMissedStatus
RequestedDeadlineMissedStatus;

typedef ::dds::core::status::detail::RequestedIncompatibleQosStatus
RequestedIncompatibleQosStatus;

typedef ::dds::core::status::detail::SampleLostStatus
SampleLostStatus;

class StatusMask;

typedef ::dds::core::status::detail::SubscriptionMatchedStatus
SubscriptionMatchedStatus;
}
}
}

#endif  

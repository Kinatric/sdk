#ifndef OMG_DDS_SUB_DETAIL_SUBSCRIBER_HPP_
#define OMG_DDS_SUB_DETAIL_SUBSCRIBER_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/sub/detail/TSubscriberImpl.hpp>
#include <org/eclipse/cyclonedds/sub/SubscriberDelegate.hpp>

namespace dds { namespace sub { namespace detail {
  typedef dds::sub::TSubscriber<org::eclipse::cyclonedds::sub::SubscriberDelegate> Subscriber;
} } }

#endif  

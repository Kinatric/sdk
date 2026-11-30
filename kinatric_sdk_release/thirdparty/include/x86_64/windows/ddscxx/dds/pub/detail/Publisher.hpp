#ifndef OMG_DDS_PUB_DETAIL_PUBLISHER_HPP_
#define OMG_DDS_PUB_DETAIL_PUBLISHER_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/pub/detail/TPublisherImpl.hpp>
#include <org/eclipse/cyclonedds/pub/PublisherDelegate.hpp>

namespace dds { namespace pub { namespace detail {
    typedef dds::pub::TPublisher<org::eclipse::cyclonedds::pub::PublisherDelegate> Publisher;
} } }

#endif  

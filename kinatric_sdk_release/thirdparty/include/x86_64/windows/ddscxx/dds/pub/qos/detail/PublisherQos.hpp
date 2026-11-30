#ifndef OMG_DDS_PUB_QOS_DETAIL_PUBLISER_QOS_HPP_
#define OMG_DDS_PUB_QOS_DETAIL_PUBLISER_QOS_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/detail/TEntityQosImpl.hpp>
#include <org/eclipse/cyclonedds/pub/qos/PublisherQosDelegate.hpp>

#ifdef DOXYGEN_FOR_ISOCPP
 \
\
\
\

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

class dds::pub::qos::PublisherQos : public ::dds::core::EntityQos<org::eclipse::cyclonedds::pub::qos::PublisherQosDelegate>
{
public:
     \
\

    PublisherQos() {}

     \
\
\
\

    PublisherQos(const PublisherQos& qos);
};

#else  

namespace dds { namespace pub { namespace qos { namespace detail {
	typedef ::dds::core::TEntityQos< ::org::eclipse::cyclonedds::pub::qos::PublisherQosDelegate> PublisherQos;
} } } }

#endif  

#endif  

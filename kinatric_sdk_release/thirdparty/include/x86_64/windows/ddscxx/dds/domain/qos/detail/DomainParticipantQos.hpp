#ifndef OMG_DDS_DOMAIN_QOS_DETAIL_DOMAINPARTICIPANTQOS_HPP_
#define OMG_DDS_DOMAIN_QOS_DETAIL_DOMAINPARTICIPANTQOS_HPP_

 \
\
\
\
\
\
\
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
#include <org/eclipse/cyclonedds/domain/qos/DomainParticipantQosDelegate.hpp>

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

class dds::domain::qos::DomainParticipantQos : public ::dds::core::EntityQos<org::eclipse::cyclonedds::domain::qos::DomainParticipantQosDelegate>
{
public:
     \
\

    DomainParticipantQos() {}

     \
\
\
\

    DomainParticipantQos(const DomainParticipantQos& qos);
};

#else  

namespace dds {
	namespace domain {
		namespace qos {
			namespace detail {
			typedef ::dds::core::TEntityQos< ::org::eclipse::cyclonedds::domain::qos::DomainParticipantQosDelegate >
			DomainParticipantQos;
			}
		}
	}
}

#endif  

#endif  

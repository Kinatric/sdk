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


#ifndef CYCLONEDDS_DOMAIN_DOMAINPARTICIPANT_LISTENER_HPP_
#define CYCLONEDDS_DOMAIN_DOMAINPARTICIPANT_LISTENER_HPP_

#include <dds/domain/DomainParticipantListener.hpp>
#include <org/eclipse/cyclonedds/topic/AnyTopicListener.hpp>


namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace domain
{

DDSCXX_WARNING_MSVC_OFF(4250)

class OMG_DDS_API DomainParticipantListener :
    public virtual dds::domain::DomainParticipantListener,
    public virtual org::eclipse::cyclonedds::topic::AnyTopicListener
{
public:
    virtual ~DomainParticipantListener() { }
};


class OMG_DDS_API NoOpDomainParticipantListener :
    public virtual dds::domain::NoOpDomainParticipantListener,
    public virtual org::eclipse::cyclonedds::topic::NoOpAnyTopicListener
{
public:
    virtual ~NoOpDomainParticipantListener()  { }
};

DDSCXX_WARNING_MSVC_ON(4250)

}
}
}
}

#endif  

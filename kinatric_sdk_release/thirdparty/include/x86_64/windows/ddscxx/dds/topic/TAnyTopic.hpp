#ifndef OMG_DDS_TOPIC_TANYTOPIC_HPP_
#define OMG_DDS_TOPIC_TANYTOPIC_HPP_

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


#include <dds/core/conformance.hpp>
#include <dds/core/types.hpp>
#include <dds/core/ref_traits.hpp>
#include <dds/domain/DomainParticipant.hpp>
#include <dds/topic/qos/TopicQos.hpp>
#include <dds/topic/TopicDescription.hpp>


namespace dds
{
namespace topic
{
template <typename DELEGATE>
class TAnyTopic;
}
}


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

template <typename DELEGATE>
class dds::topic::TAnyTopic :
    public ::dds::core::TEntity< DELEGATE >,
    public ::dds::topic::TTopicDescription< DELEGATE >
{
    OMG_DDS_REF_TYPE_PROTECTED_DC(TAnyTopic, ::dds::topic::TTopicDescription, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TAnyTopic)

    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_DEFAULT(TAnyTopic)

public:

     
     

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

    dds::topic::qos::TopicQos qos() const;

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
\

    void qos(const dds::topic::qos::TopicQos& qos);

     
    TAnyTopic& operator << (const dds::topic::qos::TopicQos& qos);

     
    const TAnyTopic& operator >> (dds::topic::qos::TopicQos& qos) const;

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

    ::dds::core::status::InconsistentTopicStatus
    inconsistent_topic_status() const;

};


#endif  

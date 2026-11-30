#ifndef OMG_TDDS_DOMAIN_DOMAIN_PARTICIPANT_HPP_
#define OMG_TDDS_DOMAIN_DOMAIN_PARTICIPANT_HPP_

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


#include <string>

#include <dds/ddsi/ddsi_config.h>
#include <dds/core/detail/conformance.hpp>
#include <dds/core/types.hpp>
#include <dds/core/Time.hpp>
#include <dds/core/Entity.hpp>
 
#include <dds/domain/qos/DomainParticipantQos.hpp>

#include <dds/topic/qos/TopicQos.hpp>

#include <dds/pub/qos/PublisherQos.hpp>
#include <dds/sub/qos/SubscriberQos.hpp>


namespace dds
{
namespace domain
{

template <typename DELEGATE>
class TDomainParticipant;

class DomainParticipantListener;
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
\
\
\

template <typename DELEGATE>
class dds::domain::TDomainParticipant : public ::dds::core::TEntity<DELEGATE>
{
public:
     \
\

    typedef dds::domain::DomainParticipantListener Listener;

public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TDomainParticipant, dds::core::TEntity, DELEGATE)
    OMG_DDS_EXPLICIT_REF_BASE(TDomainParticipant, dds::core::Entity)
    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_DEFAULT(TDomainParticipant)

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
\
\
\
\

    TDomainParticipant(uint32_t id);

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
\
\
\
\
\
\
\
\

    TDomainParticipant(uint32_t                                        id,
                       const dds::domain::qos::DomainParticipantQos&   qos,
                       dds::domain::DomainParticipantListener*         listener = NULL,
                       const dds::core::status::StatusMask&            event_mask = dds::core::status::StatusMask::none(),
                       const std::string&                              config = std::string());

    TDomainParticipant(uint32_t                                        id,
                       const dds::domain::qos::DomainParticipantQos&   qos,
                       dds::domain::DomainParticipantListener*         listener,
                       const dds::core::status::StatusMask&            event_mask,
                       const ddsi_config&                              config);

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

    void listener(Listener* listener,
                  const ::dds::core::status::StatusMask& event_mask);

     \
\
\
\
\
\
\
\

    Listener* listener() const;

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

    const dds::domain::qos::DomainParticipantQos& qos() const;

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

    void qos(const dds::domain::qos::DomainParticipantQos& qos);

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

    uint32_t domain_id() const;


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

    void assert_liveliness();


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

    bool contains_entity(const ::dds::core::InstanceHandle& handle);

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

    dds::core::Time current_time() const;

     
    TDomainParticipant& operator << (const dds::domain::qos::DomainParticipantQos& qos);

     
    const TDomainParticipant& operator >> (dds::domain::qos::DomainParticipantQos& qos) const;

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
\
\
\
\
\
\
\
\
\

    static dds::domain::qos::DomainParticipantQos default_participant_qos();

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

    static void default_participant_qos(const ::dds::domain::qos::DomainParticipantQos& qos);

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

    dds::pub::qos::PublisherQos default_publisher_qos() const;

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

    TDomainParticipant& default_publisher_qos(const ::dds::pub::qos::PublisherQos& qos);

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

    dds::sub::qos::SubscriberQos default_subscriber_qos() const;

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

    TDomainParticipant& default_subscriber_qos(const ::dds::sub::qos::SubscriberQos& qos);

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

    dds::topic::qos::TopicQos default_topic_qos() const;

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

    TDomainParticipant& default_topic_qos(const dds::topic::qos::TopicQos& qos);

     
};


#endif  

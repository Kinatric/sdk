#ifndef OMG_TDDS_PUB_PUBLISHER_HPP_
#define OMG_TDDS_PUB_PUBLISHER_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/types.hpp>
#include <dds/core/TEntity.hpp>
#include <dds/pub/qos/DataWriterQos.hpp>
#include <dds/pub/qos/PublisherQos.hpp>
#include <dds/domain/DomainParticipant.hpp>



namespace dds
{
namespace pub
{
template <typename DELEGATE>
class TPublisher;

class PublisherListener;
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

template <typename DELEGATE>
class dds::pub::TPublisher : public dds::core::TEntity<DELEGATE>
{
public:
     \
\

    typedef dds::pub::PublisherListener                 Listener;

public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TPublisher, dds::core::TEntity, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TPublisher)
    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_DEFAULT(TPublisher)

     \
\
\
\
\
\
\
\
\
\
\
\
\
\

    TPublisher(const dds::domain::DomainParticipant& dp);

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    TPublisher(const dds::domain::DomainParticipant& dp,
               const dds::pub::qos::PublisherQos& qos,
               dds::pub::PublisherListener* listener = NULL,
               const dds::core::status::StatusMask& mask = dds::core::status::StatusMask::none());

     

     \
\
\
\
\
\
\
\
\
\
\
\
\

    const dds::pub::qos::PublisherQos& qos() const;


     \
\
\
\
\
\
\
\
\
\
\
\
\

    void qos(const dds::pub::qos::PublisherQos& qos);

     
    TPublisher& operator <<(const dds::pub::qos::PublisherQos& qos);

     
    TPublisher& operator >> (dds::pub::qos::PublisherQos& qos);

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    TPublisher& default_datawriter_qos(const dds::pub::qos::DataWriterQos& qos);

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::pub::qos::DataWriterQos default_datawriter_qos() const;

     

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    void listener(Listener* plistener,
                  const dds::core::status::StatusMask& mask);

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
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    void wait_for_acknowledgments(const dds::core::Duration& timeout);

     

     \
\
\
\
\
\
\
\
\
\

    const dds::domain::DomainParticipant& participant() const;

};


#endif  

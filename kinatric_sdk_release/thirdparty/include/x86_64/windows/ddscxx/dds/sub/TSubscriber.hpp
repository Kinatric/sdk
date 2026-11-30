#ifndef OMG_TDDS_SUB_SUBSCRIBER_HPP_
#define OMG_TDDS_SUB_SUBSCRIBER_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/TEntity.hpp>
#include <dds/domain/DomainParticipant.hpp>
#include <dds/sub/qos/DataReaderQos.hpp>

namespace dds
{
namespace sub
{
template <typename DELEGATE>
class TSubscriber;

class SubscriberListener;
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
class dds::sub::TSubscriber : public dds::core::TEntity<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TSubscriber, dds::core::TEntity, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TSubscriber)

public:
     \
\

    typedef dds::sub::SubscriberListener                 Listener;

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

    TSubscriber(const ::dds::domain::DomainParticipant& dp);

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    TSubscriber(const ::dds::domain::DomainParticipant& dp,
                const dds::sub::qos::SubscriberQos& qos,
                dds::sub::SubscriberListener* listener = NULL,
                const dds::core::status::StatusMask& mask = dds::core::status::StatusMask::none());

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
\
\
\

    void notify_datareaders();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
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
                  const dds::core::status::StatusMask& event_mask);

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

    const dds::sub::qos::SubscriberQos& qos() const;

     \
\
\
\
\
\
\
\
\
\
\
\
\

    void qos(const dds::sub::qos::SubscriberQos& sqos);

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::sub::qos::DataReaderQos default_datareader_qos() const;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    TSubscriber& default_datareader_qos(const dds::sub::qos::DataReaderQos& qos);

     \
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

     
    TSubscriber& operator << (const dds::sub::qos::SubscriberQos& qos);

     
    const TSubscriber& operator >> (dds::sub::qos::SubscriberQos& qos) const;
};


#endif  

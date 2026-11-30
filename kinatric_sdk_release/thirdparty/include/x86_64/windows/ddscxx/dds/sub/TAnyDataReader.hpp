#ifndef OMG_TDDS_SUB_ANY_DATA_READER_HPP_
#define OMG_TDDS_SUB_ANY_DATA_READER_HPP_
 \
\
\
\
\
\
\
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
#include <dds/sub/Subscriber.hpp>
#include <dds/sub/qos/DataReaderQos.hpp>
#include <dds/topic/TopicDescription.hpp>
#include <dds/core/macros.hpp>

namespace dds
{
namespace sub
{
template <typename DELEGATE>
class TAnyDataReader;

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
class dds::sub::TAnyDataReader : public dds::core::TEntity<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TAnyDataReader, dds::core::TEntity, DELEGATE)
#if 0
    OMG_DDS_IMPLICIT_REF_BASE(TAnyDataReader)
#else
public:
template <typename H__>
TAnyDataReader(const H__& h)
{
    if (h.is_nil()) {
         
         
        *this = dds::core::null;
    } else {
        this->::dds::core::Reference< DELEGATE_T >::impl_ = ::std::dynamic_pointer_cast< DELEGATE_T >(h.delegate());
        if (h.delegate() != this->::dds::core::Reference< DELEGATE_T >::impl_) {
            throw dds::core::IllegalOperationError(std::string("Attempted invalid cast: ") + typeid(h).name() + " to " + typeid(*this).name());
        }
    }
}

template <typename T__>
TAnyDataReader&
operator=(const T__& rhs) {
    const TAnyDataReader &t = rhs;
    if (this != &t) {
        if (rhs.is_nil()) {
             
             
            *this = dds::core::null;
        } else {
            TAnyDataReader other(rhs);
             
            if (other.delegate() != this->::dds::core::Reference< DELEGATE_T >::impl_) {
                *this = other;
            }
        }
    }
    return *this;
}
#endif
    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_DEFAULT(TAnyDataReader)

     
     

     \
\
\
\
\
\
\
\
\
\

    const dds::sub::Subscriber& subscriber() const;

     \
\
\
\
\
\
\
\
\
\

    const dds::topic::TopicDescription& topic_description() const;



     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    void wait_for_historical_data(const dds::core::Duration& timeout);


     
     

     \
\
\
\
\
\
\
\
\
\
\
\
\

    dds::sub::qos::DataReaderQos
    qos() const;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    void qos(const dds::sub::qos::DataReaderQos& qos);

     
    TAnyDataReader& operator << (const dds::sub::qos::DataReaderQos& qos);

     
    const TAnyDataReader& operator >> (dds::sub::qos::DataReaderQos& qos) const;


     
     
     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::core::status::LivelinessChangedStatus
    liveliness_changed_status();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::core::status::SampleRejectedStatus
    sample_rejected_status();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::core::status::SampleLostStatus
    sample_lost_status();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::core::status::RequestedDeadlineMissedStatus
    requested_deadline_missed_status();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::core::status::RequestedIncompatibleQosStatus
    requested_incompatible_qos_status();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::core::status::SubscriptionMatchedStatus
    subscription_matched_status();

};


#endif  

#ifndef OMG_DDS_SUB_ANY_DATA_READER_LISTENER_HPP_
#define OMG_DDS_SUB_ANY_DATA_READER_LISTENER_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/refmacros.hpp>
#include <dds/core/status/Status.hpp>
#include <dds/sub/AnyDataReader.hpp>

namespace dds
{
namespace sub
{


 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

class OMG_DDS_API AnyDataReaderListener
{
public:
     
    typedef ::dds::core::smart_ptr_traits<AnyDataReaderListener>::ref_type ref_type;
     

public:
     
    virtual ~AnyDataReaderListener() { }
     

public:
     
    virtual void on_requested_deadline_missed(
        AnyDataReader& reader,
        const dds::core::status::RequestedDeadlineMissedStatus& status) = 0;

     
    virtual void on_requested_incompatible_qos(
        AnyDataReader& reader,
        const dds::core::status::RequestedIncompatibleQosStatus& status) = 0;

     
    virtual void on_sample_rejected(
        AnyDataReader& reader,
        const dds::core::status::SampleRejectedStatus& status) = 0;

     
    virtual void on_liveliness_changed(
        AnyDataReader& reader,
        const dds::core::status::LivelinessChangedStatus& status)  = 0;

     
    virtual void on_data_available(AnyDataReader& reader) = 0;

     
    virtual void on_subscription_matched(
        AnyDataReader& reader,
        const dds::core::status::SubscriptionMatchedStatus& status) = 0;

     
    virtual void on_sample_lost(
        AnyDataReader& reader,
        const dds::core::status::SampleLostStatus& status) = 0;
};


 \
\
\
\
\
\
\
\
\
\
\
\

class OMG_DDS_API NoOpAnyDataReaderListener : public virtual AnyDataReaderListener
{
 \
\
\

public:
    virtual ~NoOpAnyDataReaderListener() { }

public:
    virtual void on_requested_deadline_missed(
        AnyDataReader&,
        const dds::core::status::RequestedDeadlineMissedStatus&) { }

    virtual void on_requested_incompatible_qos(
        AnyDataReader&,
        const dds::core::status::RequestedIncompatibleQosStatus&) { }

    virtual void on_sample_rejected(
        AnyDataReader&,
        const dds::core::status::SampleRejectedStatus&) { }

    virtual void on_liveliness_changed(
        AnyDataReader&,
        const dds::core::status::LivelinessChangedStatus&) { }

    virtual void on_data_available(AnyDataReader&) { }

    virtual void on_subscription_matched(
        AnyDataReader&,
        const dds::core::status::SubscriptionMatchedStatus&) { }

    virtual void on_sample_lost(
        AnyDataReader&,
        const dds::core::status::SampleLostStatus&) { }
 
};
}
}

#endif  

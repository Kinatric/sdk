#ifndef OMG_DDS_SUB_DATA_READER_LISTENER_HPP_
#define OMG_DDS_SUB_DATA_READER_LISTENER_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/status/Status.hpp>

namespace dds
{
namespace sub
{
template <typename T>
class DataReaderListener;

template <typename T>
class NoOpDataReaderListener;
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
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

template <typename T>
class dds::sub::DataReaderListener
{
public:
     
    typedef typename ::dds::core::smart_ptr_traits<DataReaderListener>::ref_type ref_type;
     

public:
     
    virtual ~DataReaderListener() { }
     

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

    virtual void on_requested_deadline_missed(
        DataReader<T>& reader,
        const dds::core::status::RequestedDeadlineMissedStatus& status) = 0;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    virtual void on_requested_incompatible_qos(
        DataReader<T>& reader,
        const dds::core::status::RequestedIncompatibleQosStatus& status) = 0;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    virtual void on_sample_rejected(
        DataReader<T>& reader,
        const dds::core::status::SampleRejectedStatus& status) = 0;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    virtual void on_liveliness_changed(
        DataReader<T>& reader,
        const dds::core::status::LivelinessChangedStatus& status) = 0;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    virtual void on_data_available(DataReader<T>& reader) = 0;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    virtual void on_subscription_matched(
        DataReader<T>& reader,
        const dds::core::status::SubscriptionMatchedStatus& status) = 0;

     \
\
\
\
\
\
\

    virtual void on_sample_lost(
        DataReader<T>& reader,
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
\
\
\

template <typename T>
class dds::sub::NoOpDataReaderListener : public virtual DataReaderListener<T>
{
 \
\
\

public:
    typedef typename ::dds::core::smart_ptr_traits<NoOpDataReaderListener>::ref_type ref_type;

public:
    virtual ~NoOpDataReaderListener() { }

public:
    virtual void on_requested_deadline_missed(
        DataReader<T>&,
        const dds::core::status::RequestedDeadlineMissedStatus&) { }

    virtual void on_requested_incompatible_qos(
        DataReader<T>&,
        const dds::core::status::RequestedIncompatibleQosStatus&) { }

    virtual void on_sample_rejected(
        DataReader<T>&,
        const dds::core::status::SampleRejectedStatus&) { }

    virtual void on_liveliness_changed(
        DataReader<T>&,
        const dds::core::status::LivelinessChangedStatus&) { }

    virtual void on_data_available(
        DataReader<T>&) { }

    virtual void on_subscription_matched(
        DataReader<T>&,
        const dds::core::status::SubscriptionMatchedStatus&) { }

    virtual void on_sample_lost(
        DataReader<T>&,
        const dds::core::status::SampleLostStatus&) { }
 
};

#endif  

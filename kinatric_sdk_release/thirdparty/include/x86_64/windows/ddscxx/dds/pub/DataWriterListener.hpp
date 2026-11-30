#ifndef OMG_DDS_PUB_DATA_WRITER_LISTENER_HPP_
#define OMG_DDS_PUB_DATA_WRITER_LISTENER_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\



#include <dds/pub/DataWriter.hpp>

namespace dds
{
namespace pub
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
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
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
class DataWriterListener
{
public:
     
    virtual ~DataWriterListener() { }
     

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

    virtual void on_offered_deadline_missed(
        dds::pub::DataWriter<T>& writer,
        const dds::core::status::OfferedDeadlineMissedStatus& status) = 0;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    virtual void on_offered_incompatible_qos(
        dds::pub::DataWriter<T>& writer,
        const dds::core::status::OfferedIncompatibleQosStatus&  status) = 0;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    virtual void on_liveliness_lost(
        dds::pub::DataWriter<T>& writer,
        const dds::core::status::LivelinessLostStatus& status) = 0;

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    virtual void on_publication_matched(
        dds::pub::DataWriter<T>& writer,
        const dds::core::status::PublicationMatchedStatus& status) = 0;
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
class NoOpDataWriterListener : public virtual DataWriterListener<T>
{
 \
\
\

public:
    virtual ~NoOpDataWriterListener() { }

public:
    virtual void
    on_offered_deadline_missed(
        dds::pub::DataWriter<T>&,
        const dds::core::status::OfferedDeadlineMissedStatus&) { }

    virtual void
    on_offered_incompatible_qos(
        dds::pub::DataWriter<T>&,
        const dds::core::status::OfferedIncompatibleQosStatus&) { }

    virtual void
    on_liveliness_lost(
        dds::pub::DataWriter<T>&,
        const dds::core::status::LivelinessLostStatus&) { }

    virtual void
    on_publication_matched(
        dds::pub::DataWriter<T>&,
        const dds::core::status::PublicationMatchedStatus&) { }
 
};

}
}

#endif  

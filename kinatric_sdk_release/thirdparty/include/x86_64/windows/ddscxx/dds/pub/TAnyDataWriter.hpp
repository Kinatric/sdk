#ifndef OMG_TDDS_PUB_ANY_DATA_WRITER_HPP_
#define OMG_TDDS_PUB_ANY_DATA_WRITER_HPP_
 \
\
\
\
\
\
\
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
#include <dds/pub/Publisher.hpp>
#include <dds/pub/qos/DataWriterQos.hpp>
#include <dds/topic/TopicDescription.hpp>

namespace dds
{
namespace pub
{
template <typename DELEGATE>
class TAnyDataWriter;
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
class dds::pub::TAnyDataWriter : public dds::core::TEntity<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TAnyDataWriter, dds::core::TEntity, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TAnyDataWriter)
    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_DEFAULT(TAnyDataWriter)

     
     

     \
\
\
\
\
\
\
\
\
\

    const dds::pub::Publisher& publisher() const;

     \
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

    dds::pub::qos::DataWriterQos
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

    void qos(const dds::pub::qos::DataWriterQos& qos);

     
    TAnyDataWriter& operator << (const dds::pub::qos::DataWriterQos& qos);

     
    const TAnyDataWriter& operator >> (dds::pub::qos::DataWriterQos& qos) const;


     
     

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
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
\
\
\
\
\
\
\
\
\
\
\
\

    const dds::core::status::LivelinessLostStatus liveliness_lost_status();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    const dds::core::status::OfferedDeadlineMissedStatus offered_deadline_missed_status();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    const dds::core::status::OfferedIncompatibleQosStatus offered_incompatible_qos_status();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    const dds::core::status::PublicationMatchedStatus publication_matched_status();


     
     

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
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

};


#endif  

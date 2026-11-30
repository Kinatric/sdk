#ifndef OMG_DDS_CORE_QOS_TPROVIDER_HPP_
#define OMG_DDS_CORE_QOS_TPROVIDER_HPP_


 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/Reference.hpp>

#include <dds/domain/qos/DomainParticipantQos.hpp>

#include <dds/topic/qos/TopicQos.hpp>

#include <dds/sub/qos/SubscriberQos.hpp>
#include <dds/sub/qos/DataReaderQos.hpp>

#include <dds/pub/qos/PublisherQos.hpp>
#include <dds/pub/qos/DataWriterQos.hpp>

namespace dds
{
namespace core
{
template <typename DELEGATE>
class TQosProvider;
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

template <typename DELEGATE>
class dds::core::TQosProvider : public dds::core::Reference<DELEGATE>
{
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

    explicit TQosProvider(const std::string& uri, const std::string& profile);

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    explicit TQosProvider(const std::string& uri);

     \
\
\
\
\
\
\
\
\
\
\
\

    dds::domain::qos::DomainParticipantQos participant_qos();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::domain::qos::DomainParticipantQos participant_qos(const std::string& id);

     \
\
\
\
\
\
\
\
\
\
\
\

    dds::topic::qos::TopicQos topic_qos();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::topic::qos::TopicQos topic_qos(const std::string& id);

     \
\
\
\
\
\
\
\
\
\
\
\

    dds::sub::qos::SubscriberQos subscriber_qos();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::sub::qos::SubscriberQos subscriber_qos(const std::string& id);

     \
\
\
\
\
\
\
\
\
\
\
\

    dds::sub::qos::DataReaderQos datareader_qos();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::sub::qos::DataReaderQos datareader_qos(const std::string& id);

     \
\
\
\
\
\
\
\
\
\
\
\

    dds::pub::qos::PublisherQos publisher_qos();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::pub::qos::PublisherQos publisher_qos(const std::string& id);

     \
\
\
\
\
\
\
\
\
\
\
\

    dds::pub::qos::DataWriterQos datawriter_qos();

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    dds::pub::qos::DataWriterQos datawriter_qos(const std::string& id);
};

#endif  

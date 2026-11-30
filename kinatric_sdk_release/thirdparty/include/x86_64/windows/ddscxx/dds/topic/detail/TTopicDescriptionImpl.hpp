 \
\
\
\
\
\
\
\
\
\

#ifndef CYCLONEDDS_DDS_TOPIC_TTOPICDESCRIPTION_HPP_
#define CYCLONEDDS_DDS_TOPIC_TTOPICDESCRIPTION_HPP_

 \
\


 \
\

#include <dds/topic/TTopicDescription.hpp>

 

namespace dds
{
namespace topic
{

template <typename DELEGATE>
const std::string& TTopicDescription<DELEGATE>::name() const
{
    return this->delegate()->name();
}

template <typename DELEGATE>
const std::string& TTopicDescription<DELEGATE>::type_name() const
{
    return this->delegate()->type_name();
}

template <typename DELEGATE>
const dds::domain::DomainParticipant& TTopicDescription<DELEGATE>::domain_participant() const
{
    return this->delegate()->domain_participant();
}

}
}

 

#endif  

#ifndef OMG_DDS_T_TOPIC_TOPIC_DESCRIPTION_HPP_
#define OMG_DDS_T_TOPIC_TOPIC_DESCRIPTION_HPP_

 \
\
\
\
\
\
\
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
#include <dds/topic/TopicTraits.hpp>
#include <dds/domain/DomainParticipant.hpp>

namespace dds
{
namespace topic
{
template <typename DELEGATE>
class TTopicDescription;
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

template <typename DELEGATE>
class dds::topic::TTopicDescription : public virtual dds::core::Reference<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TTopicDescription, dds::core::Reference, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TTopicDescription)
    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_EXPLICIT(TTopicDescription)

public:
     \
\
\
\

    const std::string& name() const;

     \
\
\
\
\

    const std::string& type_name() const;

     \
\
\
\
\
\
\
\

    const dds::domain::DomainParticipant& domain_participant() const;

};


#endif  

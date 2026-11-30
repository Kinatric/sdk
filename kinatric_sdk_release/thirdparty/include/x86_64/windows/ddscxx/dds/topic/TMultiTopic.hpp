#ifndef OMG_DDS_T_TOPIC_MULTI_TOPIC_HPP_
#define OMG_DDS_T_TOPIC_MULTI_TOPIC_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <vector>

#include <dds/core/detail/conformance.hpp>
#include <dds/core/types.hpp>
#include <dds/topic/TopicDescription.hpp>

namespace dds
{
namespace topic
{

#ifdef OMG_DDS_MULTI_TOPIC_SUPPORT

 \
\
\
\

template <typename T, template <typename Q> class DELEGATE>
class MultiTopic : public TTopicDescription< DELEGATE<T> >
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC_T(MultiTopic, dds::topic::TTopicDescription, T, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(MultiTopic)

public:
    template <typename FWDIterator>
    MultiTopic(const dds::domain::DomainParticipant& dp,
               const std::string& name,
               const std::string expression,
               const FWDIterator& params_begin,
               const FWDIterator& params_end);

    virtual ~MultiTopic();

public:
    const std::string expression() const;

    template <typename FWDIterator>
    void expression_parameters(const FWDIterator& params_begin,
                               const FWDIterator& params_end);

    dds::core::StringSeq void expression_parameters() const;

};

#endif   

}
}


#endif  

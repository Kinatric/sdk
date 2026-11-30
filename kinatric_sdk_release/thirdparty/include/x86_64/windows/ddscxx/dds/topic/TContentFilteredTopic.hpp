#ifndef OMG_DDS_T_TOPIC_CONTENT_FILTERED_TOPIC_HPP_
#define OMG_DDS_T_TOPIC_CONTENT_FILTERED_TOPIC_HPP_

 \
\
\
\
\
\
\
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
#include <dds/topic/Topic.hpp>
#include <dds/topic/Filter.hpp>

#ifdef OMG_DDS_CONTENT_SUBSCRIPTION_SUPPORT

namespace dds
{
namespace topic
{
template <typename T, template <typename Q> class DELEGATE>
class ContentFilteredTopic;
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

template <typename T, template <typename Q> class DELEGATE>
class dds::topic::ContentFilteredTopic : public dds::topic::TTopicDescription< DELEGATE<T> >
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC_T(ContentFilteredTopic, dds::topic::TTopicDescription, T, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(ContentFilteredTopic)

     \
\

    typedef T                               DataType;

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

    ContentFilteredTopic(const Topic<T>& topic, const std::string& name, const dds::topic::Filter& filter);

     
    virtual ~ContentFilteredTopic();
     

public:
     \
\
\
\
\
\

    const std::string& filter_expression() const;

     \
\
\
\
\
\

    const dds::core::StringSeq filter_parameters() const;

     \
\
\
\
\
\
\
\
\
\
\

    template <typename FWDIterator>
    void filter_parameters(const FWDIterator& begin, const FWDIterator& end);

     \
\
\
\
\
\
\
\

    const dds::topic::Topic<T>& topic() const;
};

#endif   


#endif  

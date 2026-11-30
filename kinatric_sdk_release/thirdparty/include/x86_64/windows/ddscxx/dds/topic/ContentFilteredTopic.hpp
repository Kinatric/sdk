#ifndef OMG_DDS_TOPIC_CONTENT_FILTERED_TOPIC_HPP_
#define OMG_DDS_TOPIC_CONTENT_FILTERED_TOPIC_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/topic/detail/ContentFilteredTopic.hpp>

namespace dds
{
namespace topic
{
template <typename T, template <typename Q> class DELEGATE = dds::topic::detail::ContentFilteredTopic>
class ContentFilteredTopic;
}
}

#include <dds/topic/TContentFilteredTopic.hpp>

#endif  

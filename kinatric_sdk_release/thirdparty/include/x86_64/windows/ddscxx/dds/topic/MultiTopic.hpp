#ifndef OMG_DDS_TOPIC_MULTI_TOPIC_HPP_
#define OMG_DDS_TOPIC_MULTI_TOPIC_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/detail/conformance.hpp>
#include <dds/topic/detail/MultiTopic.hpp>
#include <dds/topic/TMultiTopic.hpp>


namespace dds
{
namespace topic
{

#ifdef OMG_DDS_MULTI_TOPIC_SUPPORT
template <typename T, template <typename Q> class DELEGATE = dds::topic::detail::MultiTopic>
class MultiTopic;
#endif   

}
}


#endif  

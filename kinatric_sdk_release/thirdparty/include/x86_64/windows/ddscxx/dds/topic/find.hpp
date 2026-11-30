#ifndef OMG_DDS_TOPIC_FIND_HPP_
#define OMG_DDS_TOPIC_FIND_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <string>

#include <dds/topic/detail/find.hpp>

namespace dds
{
namespace topic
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

template <typename TOPIC>
TOPIC
find(const dds::domain::DomainParticipant& dp, const std::string& topic_name);

}
}

#endif  

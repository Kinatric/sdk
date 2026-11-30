#ifndef OMG_DDS_PUB_FIND_HPP_
#define OMG_DDS_PUB_FIND_HPP_

 \
\
\
\
\
\
\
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

#include <dds/pub/detail/find.hpp>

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

template <typename WRITER, typename FwdIterator>
uint32_t
find(const dds::pub::Publisher& pub, const std::string& topic_name,
     FwdIterator begin, uint32_t max_size);

 \
\
\
\
\
\
\
\
\
\
\
\
\

template <typename WRITER, typename BinIterator>
uint32_t
find(const dds::pub::Publisher& pub, const std::string& topic_name,
     BinIterator begin);


}
}

#endif  

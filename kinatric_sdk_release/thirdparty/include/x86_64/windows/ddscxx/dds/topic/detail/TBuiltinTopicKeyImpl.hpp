 \
\
\
\
\
\
\
\
\
\

#ifndef CYCLONEDDS_DDS_TOPIC_DETAIL_TBUILTINTOPICKEY_IMPL_HPP_
#define CYCLONEDDS_DDS_TOPIC_DETAIL_TBUILTINTOPICKEY_IMPL_HPP_

 \
\


 \
\

#include <dds/topic/TBuiltinTopicKey.hpp>

 

namespace dds
{
namespace topic
{

template <typename D>
const int32_t* TBuiltinTopicKey<D>::value() const
{
    return this->delegate().value();
}

template <typename D>
void TBuiltinTopicKey<D>::value(int32_t v[])
{
    return this->delegate().value(v);
}

}
}

 

#endif  

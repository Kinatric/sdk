#ifndef OMG_DDS_TOPIC_TBUILTIN_TOPIC_KEY_HPP_
#define OMG_DDS_TOPIC_TBUILTIN_TOPIC_KEY_HPP_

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



#include <dds/core/Value.hpp>

namespace dds
{
namespace topic
{
template <typename D>
class TBuiltinTopicKey;
}
}

 \
\
\

template <typename D>
class dds::topic::TBuiltinTopicKey : public ::dds::core::Value<D>
{
public:
     \
\
\
\

    const int32_t* value() const;

     \
\
\
\

    void value(int32_t v[]);
};

#endif  

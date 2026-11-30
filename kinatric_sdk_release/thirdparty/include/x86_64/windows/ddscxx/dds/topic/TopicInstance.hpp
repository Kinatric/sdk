#ifndef OMG_DDS_TOPIC_TOPIC_INSTANCE_HPP_
#define OMG_DDS_TOPIC_TOPIC_INSTANCE_HPP_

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


#include <dds/core/Time.hpp>
#include <dds/core/InstanceHandle.hpp>

namespace dds
{
namespace topic
{
template <typename T>
class TopicInstance;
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

template <typename T>
class dds::topic::TopicInstance
{
public:
     \
\

    TopicInstance();

     \
\
\
\

    explicit TopicInstance(const ::dds::core::InstanceHandle& h);

     \
\
\
\
\

    TopicInstance(const ::dds::core::InstanceHandle& h, const T& sample);

public:
     \
\
\
\

    operator const ::dds::core::InstanceHandle() const;

     \
\
\
\

    const ::dds::core::InstanceHandle handle() const;

     \
\
\
\

    void handle(const ::dds::core::InstanceHandle& h);

     \
\
\
\

    const T& sample() const;

     \
\
\
\

    T& sample();

     \
\
\
\

    void sample(const T& sample);

private:
    ::dds::core::InstanceHandle h_;
    T sample_;
};


#endif  

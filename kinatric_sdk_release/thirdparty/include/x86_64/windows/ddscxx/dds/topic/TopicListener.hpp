#ifndef OMG_DDS_TOPIC_TOPIC_LISTENER_HPP_
#define OMG_DDS_TOPIC_TOPIC_LISTENER_HPP_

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


#include "dds/topic/Topic.hpp"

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

template <typename T>
class TopicListener
{
public:
     
    virtual ~TopicListener() { }
     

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

    virtual void on_inconsistent_topic(
        Topic<T>& topic,
        const dds::core::status::InconsistentTopicStatus& status) = 0;
};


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

template <typename T>
class NoOpTopicListener : public virtual TopicListener<T>
{
 \
\
\

public:
    virtual ~NoOpTopicListener() { }

public:
    virtual void on_inconsistent_topic(
        Topic<T>&,
        const dds::core::status::InconsistentTopicStatus&) { }
 
};

}
}

#endif  

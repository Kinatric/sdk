#ifndef OMG_DDS_TOPIC_ANY_TOPIC_LISTENER_HPP_
#define OMG_DDS_TOPIC_ANY_TOPIC_LISTENER_HPP_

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


#include <dds/topic/AnyTopic.hpp>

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

class OMG_DDS_API AnyTopicListener
{
public:
     
    virtual ~AnyTopicListener() { }
     

public:
     
    virtual void on_inconsistent_topic(
        AnyTopic& topic,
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

class OMG_DDS_API NoOpAnyTopicListener : public virtual AnyTopicListener
{
 \
\
\

public:
    virtual ~NoOpAnyTopicListener() { }

public:
    virtual void on_inconsistent_topic(
        AnyTopic&,
        const dds::core::status::InconsistentTopicStatus&) { }
 
};

}
}

#endif  

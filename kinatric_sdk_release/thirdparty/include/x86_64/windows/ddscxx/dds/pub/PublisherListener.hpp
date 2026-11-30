#ifndef OMG_DDS_PUB_PUBLISHER_LISTENER_HPP_
#define OMG_DDS_PUB_PUBLISHER_LISTENER_HPP_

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


#include <dds/pub/AnyDataWriterListener.hpp>


namespace dds
{
namespace pub
{
class PublisherListener;
class NoOpPublisherListener;
}
}

DDSCXX_WARNING_MSVC_OFF(4250)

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

class OMG_DDS_API dds::pub::PublisherListener : public virtual dds::pub::AnyDataWriterListener
{
public:
     
    virtual ~PublisherListener()  { }
     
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

class OMG_DDS_API dds::pub::NoOpPublisherListener :
    public virtual dds::pub::PublisherListener,
    public virtual dds::pub::NoOpAnyDataWriterListener
{
public:
     
    virtual ~NoOpPublisherListener() { }
     
};

DDSCXX_WARNING_MSVC_ON(4250)

#endif  

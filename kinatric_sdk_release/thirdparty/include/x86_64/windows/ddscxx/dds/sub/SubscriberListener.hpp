#ifndef OMG_DDS_SUB_SUBSCRIBER_LISTENER_HPP_
#define OMG_DDS_SUB_SUBSCRIBER_LISTENER_HPP_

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


#include <dds/sub/AnyDataReaderListener.hpp>
#include <dds/sub/Subscriber.hpp>

namespace dds
{
namespace sub
{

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

class OMG_DDS_API SubscriberListener : public virtual AnyDataReaderListener
{
public:
     
    typedef ::dds::core::smart_ptr_traits<SubscriberListener>::ref_type ref_type;
     

public:
     
    virtual ~SubscriberListener() { }
     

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

    virtual void on_data_on_readers(Subscriber& sub) = 0;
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

class OMG_DDS_API NoOpSubscriberListener :
    public virtual SubscriberListener,
    public virtual NoOpAnyDataReaderListener
{
 \
\
\

public:
    virtual ~NoOpSubscriberListener() { }

public:
    virtual void on_data_on_readers(Subscriber&) { }
 
};

DDSCXX_WARNING_MSVC_ON(4250)

}
}

#endif  

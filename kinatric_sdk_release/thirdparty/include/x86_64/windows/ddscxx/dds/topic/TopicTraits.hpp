#ifndef OMG_DDS_TOPIC_TOPIC_TRAITS_HPP_
#define OMG_DDS_TOPIC_TOPIC_TRAITS_HPP_

 \
\
\
\
\
\
\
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

 
namespace dds
{
namespace topic
{
template <typename T>
struct is_topic_type;

 
template <typename T>
struct topic_type_support;
 

 \
\
\
\
\
\
\

template <typename T>
struct topic_type_name
{
    static std::string value()
    {
        return "Undefined";
    }
};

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
\
\
\

template <typename T>
struct dds::topic::is_topic_type
{
    enum {value = 0 };
};


 \
\
\

template <typename T>
struct dds::topic::topic_type_support { };
 


#define REGISTER_TOPIC_TYPE(TOPIC_TYPE) \
    namespace dds { namespace topic { \
    template<> struct is_topic_type<TOPIC_TYPE> { \
        enum { value = 1 }; \
    }; } }

#endif  

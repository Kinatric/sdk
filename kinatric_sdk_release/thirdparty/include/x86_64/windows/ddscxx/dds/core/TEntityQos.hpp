#ifndef OMG_TDDS_CORE_QOS_ENTITY_QOS_HPP_
#define OMG_TDDS_CORE_QOS_ENTITY_QOS_HPP_

 \
\
\
\
\
\
\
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
namespace core
{
template <typename DELEGATE>
class TEntityQos;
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

template <typename DELEGATE>
class dds::core::TEntityQos : public dds::core::Value<DELEGATE>
{
public:
     \
\

    TEntityQos();

     \
\
\
\

    TEntityQos(const TEntityQos& other);

     \
\
\
\

    TEntityQos(TEntityQos&& other);

     \
\
\
\
\
\

    TEntityQos<DELEGATE>& operator=(const TEntityQos<DELEGATE>& other) = default;

     \
\
\
\
\
\

    TEntityQos<DELEGATE>& operator=(TEntityQos<DELEGATE>&& other) = default;

     \
\
\
\

    template <typename T>
    TEntityQos(const TEntityQos<T>& qos);

public:
     
    ~TEntityQos() = default;
     

public:
     \
\
\
\
\
\

    template <typename POLICY>
    TEntityQos& policy(const POLICY& p);

     \
\
\
\
\

    template <typename POLICY>
    const POLICY& policy() const;

     \
\
\
\
\

    template <typename POLICY>
    POLICY& policy();

     \
\
\
\
\
\

    template <typename POLICY>
    TEntityQos& operator << (const POLICY& p);

     \
\
\
\
\

    template <typename POLICY>
    const TEntityQos& operator >> (POLICY& p) const;

     \
\
\
\
\
\

    template <typename T>
    TEntityQos<DELEGATE>& operator = (const TEntityQos<T>& other);

};
 

#endif  

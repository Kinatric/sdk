#ifndef OMG_TDDS_CORE_POLICY_QOS_POLICY_COUNT_HPP_
#define OMG_TDDS_CORE_POLICY_QOS_POLICY_COUNT_HPP_

 \
\
\
\
\
\
\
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
namespace policy
{

#if defined(__GNUC__) && (__GNUC__ >= 10)
_Pragma("GCC diagnostic push")
_Pragma("GCC diagnostic ignored \"-Wanalyzer-null-dereference\"")
#endif

 \
\
\
\
\

template <typename D>
class TQosPolicyCount : public dds::core::Value<D>
{
public:
     \
\
\
\
\

    TQosPolicyCount(QosPolicyId policy_id, int32_t count);

     \
\
\
\

    TQosPolicyCount(const TQosPolicyCount& other);

     \
\
\
\
\
\

    TQosPolicyCount& operator=(const TQosPolicyCount& other) = default;

public:
     \
\
\
\

    QosPolicyId policy_id() const;

     \
\
\
\

    int32_t count() const;
};

}
}
}

#if defined(__GNUC__) && (__GNUC__ >= 10)
_Pragma("GCC diagnostic pop")
#endif

#endif  

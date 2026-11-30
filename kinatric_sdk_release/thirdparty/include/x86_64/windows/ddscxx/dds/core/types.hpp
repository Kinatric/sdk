#ifndef OMG_DDS_CORE_TYPES_HPP_
#define OMG_DDS_CORE_TYPES_HPP_

 \
\
\
\
\
\
\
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
#include <vector>

 
#include <dds/core/detail/inttypes.hpp>
#include <dds/core/macros.hpp>
#include <dds/core/detail/conformance.hpp>

namespace dds
{
namespace core
{
 \
\

typedef std::vector<uint8_t> ByteSeq;

 \
\

typedef std::vector<std::string> StringSeq;

 
 \
\

class OMG_DDS_API null_type { };
 \
\
\
\
\
\
\
\
\
\
\

extern const null_type OMG_DDS_API null;

 \
\

namespace policy
{
typedef uint32_t QosPolicyId;
}
 
}
}

#endif  

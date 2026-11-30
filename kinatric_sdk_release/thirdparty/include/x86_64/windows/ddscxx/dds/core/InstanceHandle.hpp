#ifndef OMG_DDS_CORE_INSTANCE_HANDLE_HPP_
#define OMG_DDS_CORE_INSTANCE_HANDLE_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <vector>
#include <dds/core/detail/InstanceHandle.hpp>


namespace dds
{
namespace core
{
typedef dds::core::detail::InstanceHandle InstanceHandle;
typedef std::vector<InstanceHandle> InstanceHandleSeq;
}
}

inline std::ostream& operator << (std::ostream& os, const dds::core::InstanceHandle& h);


#endif  

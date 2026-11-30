#ifndef OMG_DDS_CORE_DETAIL_INSTANCE_HANDLE_HPP_
#define OMG_DDS_CORE_DETAIL_INSTANCE_HANDLE_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/detail/TInstanceHandleImpl.hpp>
#include <org/eclipse/cyclonedds/core/InstanceHandleDelegate.hpp>

namespace dds { namespace core { namespace detail {
      typedef dds::core::TInstanceHandle<org::eclipse::cyclonedds::core::InstanceHandleDelegate> InstanceHandle;
} } }

#endif  

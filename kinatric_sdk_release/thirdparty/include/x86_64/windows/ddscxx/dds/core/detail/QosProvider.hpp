#ifndef OMG_DDS_CORE_DETAIL_QOS_PROVIDER_HPP_
#define OMG_DDS_CORE_DETAIL_QOS_PROVIDER_HPP_


 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <dds/core/detail/TQosProviderImpl.hpp>
#include <org/eclipse/cyclonedds/core/QosProviderDelegate.hpp>

namespace dds {
   namespace core {
      namespace detail {
         typedef dds::core::TQosProvider<org::eclipse::cyclonedds::core::QosProviderDelegate> QosProvider;
      }
   }
}

#endif  

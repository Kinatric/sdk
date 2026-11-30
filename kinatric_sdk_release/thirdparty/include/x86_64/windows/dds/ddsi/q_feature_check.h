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

#include "dds/features.h"

#ifdef DDS_HAS_SSM
  #ifndef DDS_HAS_NETWORK_PARTITIONS
    #error "SSM requires NETWORK_PARTITIONS"
  #endif

  #include "dds/ddsrt/sockets.h"
  #ifndef DDSRT_HAVE_SSM
    #error "DDSRT_HAVE_SSM should be defined"
  #elif ! DDSRT_HAVE_SSM
    #undef DDS_HAS_SSM
  #endif
#endif

#ifdef DDS_HAS_BANDWIDTH_LIMITING
  #ifndef DDS_HAS_NETWORK_CHANNELS
    #error "BANDWIDTH_LIMITING requires NETWORK_CHANNELS"
  #endif
#endif

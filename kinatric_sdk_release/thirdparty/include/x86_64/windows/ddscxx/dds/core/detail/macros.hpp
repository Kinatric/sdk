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

#ifndef CYCLONEDDS_DDS_CORE_DETAIL_MACROS_HPP_
#define CYCLONEDDS_DDS_CORE_DETAIL_MACROS_HPP_

 \
\


 

#include <iostream>
#include <string.h>

 
#define OMG_DDS_DEFAULT_STATE_BIT_COUNT_DETAIL static_cast<size_t>(32)
#define OMG_DDS_DEFAULT_STATUS_COUNT_DETAIL    static_cast<size_t>(32)
 

#define OSPL_DEFAULT_TO_CXX11
#define OSPL_USE_CXX11

 
#define OMG_DDS_STATIC_ASSERT_DETAIL(condition) static_assert(condition, #condition)
 

 
#include "dds/core/detail/export.hpp"

 

 
#if 0
#include <dds/core/detail/maplog.hpp>
#define OMG_DDS_LOG_DETAIL(kind, msg) \
    if (dds::core::detail::maplog(kind) >= os_reportVerbosity) os_report(dds::core::detail::maplog(kind),"isocpp-OMG_DDS_LOG",__FILE__,__LINE__,0,msg)
 
 
#endif

 
 
 
 
#define OSPL_DDS_CXX11
#include <cstring>

#if defined (_MSC_VER) && ( _MSC_VER < 1700)
 
 
 
 
#  define OSPL_DDS_FINAL sealed
#else
#  define OSPL_DDS_FINAL final
#endif

#if defined (_MSC_VER) && (_MSC_VER <= 1800)
 
 
 
 
 
#  define OSPL_CXX11_NO_FUNCTION_DEFAULTS
#endif

#define OSPL_ENUM enum class
#define OSPL_ENUM_LABEL(_escope,_etype,_elabel) _escope::_etype::_elabel

 \
\

#define DDSCXX_UNUSED_ARG(a) (void)(a)

 \
\

#if defined(_MSC_VER)
#define DDSCXX_WARNING_MSVC_OFF(x) \
  __pragma(warning(push)) \
  __pragma(warning(disable: ## x))
#define DDSCXX_WARNING_MSVC_ON(x) \
  __pragma(warning(pop))
#else
#define DDSCXX_WARNING_MSVC_OFF(x)
#define DDSCXX_WARNING_MSVC_ON(x)
#endif

 

#endif  

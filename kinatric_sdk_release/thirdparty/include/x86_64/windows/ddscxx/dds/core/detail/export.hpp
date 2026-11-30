
#ifndef OMG_DDS_API_DETAIL_H
#define OMG_DDS_API_DETAIL_H

#ifdef OMG_DDS_API_DETAIL_STATIC_DEFINE
#  define OMG_DDS_API_DETAIL
#  define OMG_DDS_API_DETAIL_NO_EXPORT
#else
#  ifndef OMG_DDS_API_DETAIL
#    ifdef ddscxx_EXPORTS
         
#      define OMG_DDS_API_DETAIL __declspec(dllexport)
#    else
         
#      define OMG_DDS_API_DETAIL __declspec(dllimport)
#    endif
#  endif

#  ifndef OMG_DDS_API_DETAIL_NO_EXPORT
#    define OMG_DDS_API_DETAIL_NO_EXPORT 
#  endif
#endif

#ifndef OMG_DDS_API_DETAIL_DEPRECATED
#  define OMG_DDS_API_DETAIL_DEPRECATED __declspec(deprecated)
#endif

#ifndef OMG_DDS_API_DETAIL_DEPRECATED_EXPORT
#  define OMG_DDS_API_DETAIL_DEPRECATED_EXPORT OMG_DDS_API_DETAIL OMG_DDS_API_DETAIL_DEPRECATED
#endif

#ifndef OMG_DDS_API_DETAIL_DEPRECATED_NO_EXPORT
#  define OMG_DDS_API_DETAIL_DEPRECATED_NO_EXPORT OMG_DDS_API_DETAIL_NO_EXPORT OMG_DDS_API_DETAIL_DEPRECATED
#endif

 
#if 0  
#  ifndef OMG_DDS_API_DETAIL_NO_DEPRECATED
#    define OMG_DDS_API_DETAIL_NO_DEPRECATED
#  endif
#endif

#endif  

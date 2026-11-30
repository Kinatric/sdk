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

#ifndef DDS_LOG_H
#define DDS_LOG_H

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

#include "dds/export.h"
#include "dds/ddsrt/attributes.h"

#if defined (__cplusplus)
extern "C" {
#endif

 \
\
\
\
\
\
\
\
\

 
#define DDS_LC_FATAL (1u)
 
#define DDS_LC_ERROR (2u)
 
#define DDS_LC_WARNING (4u)
 
#define DDS_LC_INFO (8u)
 
#define DDS_LC_CONFIG (16u)
 
#define DDS_LC_DISCOVERY (32u)
 
#define DDS_LC_DATA (64u)
 
#define DDS_LC_TRACE (128u)
 
#define DDS_LC_RADMIN (256u)
 
#define DDS_LC_TIMING (512u)
 
#define DDS_LC_TRAFFIC (1024u)
 
#define DDS_LC_TOPIC (2048u)
 
#define DDS_LC_TCP (4096u)
 
#define DDS_LC_PLIST (8192u)
 
#define DDS_LC_WHC (16384u)
 
#define DDS_LC_THROTTLE (32768u)
 
#define DDS_LC_RHC (65536u)
 
#define DDS_LC_CONTENT (131072u)
 
#define DDS_LC_SHM (262144u)
 
#define DDS_LC_MALFORMED (524288u)
 
#define DDS_LC_ALL \
    (DDS_LC_FATAL | DDS_LC_ERROR | DDS_LC_WARNING | DDS_LC_INFO | \
     DDS_LC_CONFIG | DDS_LC_DISCOVERY | DDS_LC_DATA | DDS_LC_TRACE | \
     DDS_LC_TIMING | DDS_LC_TRAFFIC | DDS_LC_TCP | DDS_LC_THROTTLE | \
     DDS_LC_CONTENT | DDS_LC_SHM)
 

#define DDS_LOG_MASK \
    (DDS_LC_FATAL | DDS_LC_ERROR | DDS_LC_WARNING | DDS_LC_INFO)

#define DDS_TRACE_MASK \
    (~DDS_LOG_MASK)

 
typedef struct {
   
  uint32_t priority;
   
  uint32_t domid;
   
  const char *file;
   
  uint32_t line;
   
  const char *function;
   
  const char *message;
   
  size_t size;
   
  size_t hdrsize;
} dds_log_data_t;

 
typedef void (*dds_log_write_fn_t) (void *, const dds_log_data_t *);

 
struct ddsrt_log_cfg_common {
   \
\
\
\

  uint32_t mask;

   
  uint32_t tracemask;

   
  uint32_t domid;
};

typedef struct ddsrt_log_cfg {
  struct ddsrt_log_cfg_common c;
  union {
    dds_log_write_fn_t fnptr;
    void *ptr;
    uint32_t u32;
    unsigned char pad[72];
  } u;
} ddsrt_log_cfg_t;

DDS_EXPORT extern uint32_t *const dds_log_mask;

 \
\
\
\

DDS_INLINE_EXPORT inline uint32_t
dds_get_log_mask(void)
{
    return *dds_log_mask;
}

 \
\
\
\

DDS_EXPORT void
dds_set_log_mask(
    uint32_t cats);

 \
\

DDS_EXPORT void
dds_set_log_file(
    FILE *file);

 \
\

DDS_EXPORT void
dds_set_trace_file(
    FILE *file);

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

DDS_EXPORT void
dds_set_log_sink(
    dds_log_write_fn_t callback,
    void *userdata);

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

DDS_EXPORT void
dds_set_trace_sink(
    dds_log_write_fn_t callback,
    void *userdata);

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

DDS_EXPORT void
dds_log_cfg_init(
    struct ddsrt_log_cfg *cfg,
    uint32_t domid,
    uint32_t tracemask,
    FILE *log_fp,
    FILE *trace_fp);

 \
\
\
\
\
\

DDS_EXPORT void
dds_log_cfg(
    const struct ddsrt_log_cfg *cfg,
    uint32_t prio,
    const char *file,
    uint32_t line,
    const char *func,
    const char *fmt,
    ...)
  ddsrt_attribute_format_printf(6, 7);

 \
\
\
\
\
\
\
\

DDS_EXPORT void
dds_log_id(
    uint32_t prio,
    uint32_t domid,
    const char *file,
    uint32_t line,
    const char *func,
    const char *fmt,
    ...)
  ddsrt_attribute_format_printf(6, 7);

 \
\
\
\
\
\
\

DDS_EXPORT void
dds_log(
    uint32_t prio,
    const char *file,
    uint32_t line,
    const char *func,
    const char *fmt,
    ...)
  ddsrt_attribute_format_printf(5, 6);

 \
\
\
\
\
\

#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901)
#   define DDS_FUNCTION __func__
#elif defined(__cplusplus) && (__cplusplus >= 201103)
#   define DDS_FUNCTION __func__
#elif defined(__GNUC__)
#   define DDS_FUNCTION __FUNCTION__
#elif defined(__clang__)
#   define DDS_FUNCTION __FUNCTION__
#elif defined(__ghs__)
#   define DDS_FUNCTION __FUNCTION__
#elif (defined(__SUNPRO_C) || defined(__SUNPRO_CC))
 \

#   define DDS_FUNCTION __func__
#elif defined(__FUNCTION__)
 
#   define DDS_FUNCTION __FUNCTION__
#elif defined(__vxworks)
 \
\

#   define DDS_FUNCTION __FUNCTION__
#else
#   warning "DDS_FUNCTION is not supported"
#   define DDS_FUNCTION ""
#endif

 \
\
\
\

#if defined(__GNUC__)
#   define DDS_PRETTY_FUNCTION __PRETTY_FUNCTION__
#elif defined(__clang__)
#   define DDS_PRETTY_FUNCTION __PRETTY_FUNCTION__
#elif defined(__ghs__)
#   define DDS_PRETTY_FUNCTION __PRETTY_FUNCTION__
#elif (defined(__SUNPRO_C) && __SUNPRO_C >= 0x5100)
 
#   define DDS_PRETTY_FUNCTION __PRETTY_FUNCTION__
#elif (defined(__SUNPRO_CC) && __SUNPRO_CC >= 0x5120)
 
#   define DDS_PRETTY_FUNCTION __PRETTY_FUNCTION__
#elif defined(__FUNCSIG__)
 
#   define DDS_PRETTY_FUNCTION __FUNCSIG__
#elif defined(__vxworks)
 
#   define DDS_PRETTY_FUNCTION __PRETTY_FUNCTION__
#else
 
#   define DDS_PRETTY_FUNCTION DDS_FUNCTION
#endif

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

#define DDS_LOG(cat, ...) \
    ((dds_get_log_mask() & (cat)) ? \
      dds_log((cat), __FILE__, __LINE__, DDS_FUNCTION, __VA_ARGS__) : 0)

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

#define DDS_ILOG(cat, domid, ...) \
    ((dds_get_log_mask() & (cat)) ? \
      dds_log_id((cat), (domid), __FILE__, __LINE__, DDS_FUNCTION, __VA_ARGS__) : 0)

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

#define DDS_CLOG(cat, cfg, ...) \
    (((cfg)->c.mask & (cat)) ? \
      dds_log_cfg((cfg), (cat), __FILE__, __LINE__, DDS_FUNCTION, __VA_ARGS__) : 0)

 
#define DDS_INFO(...) \
  DDS_LOG(DDS_LC_INFO, __VA_ARGS__)
 
#define DDS_WARNING(...) \
  DDS_LOG(DDS_LC_WARNING, __VA_ARGS__)
 
#define DDS_ERROR(...) \
  DDS_LOG(DDS_LC_ERROR, __VA_ARGS__)
 
#define DDS_FATAL(...) \
  dds_log(DDS_LC_FATAL, __FILE__, __LINE__, DDS_FUNCTION, __VA_ARGS__)

 \
\

#define DDS_CLOG_MSVC_WORKAROUND(x) x

 
#define DDS_CINFO(...) \
  DDS_CLOG_MSVC_WORKAROUND(DDS_CLOG(DDS_LC_INFO, __VA_ARGS__))
 
#define DDS_CWARNING(...) \
  DDS_CLOG_MSVC_WORKAROUND(DDS_CLOG(DDS_LC_WARNING, __VA_ARGS__))
 
#define DDS_CERROR(...) \
  DDS_CLOG_MSVC_WORKAROUND(DDS_CLOG(DDS_LC_ERROR, __VA_ARGS__))
 
#define DDS_CTRACE(...) \
  DDS_CLOG_MSVC_WORKAROUND(DDS_CLOG(DDS_LC_TRACE, __VA_ARGS__))

#if defined (__cplusplus)
}
#endif

#endif  

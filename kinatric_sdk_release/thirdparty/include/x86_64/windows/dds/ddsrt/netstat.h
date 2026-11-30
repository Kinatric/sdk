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

#ifndef DDSRT_NETSTAT_H
#define DDSRT_NETSTAT_H

#include <stdint.h>

#include "dds/export.h"
#include "dds/config.h"
#include "dds/ddsrt/retcode.h"

#if DDSRT_HAVE_NETSTAT

#if defined(__cplusplus)
extern "C" {
#endif

struct ddsrt_netstat {
  uint64_t ipkt;
  uint64_t opkt;
  uint64_t ibytes;
  uint64_t obytes;
};

 \
\

struct ddsrt_netstat_control;

 \
\

DDS_EXPORT dds_return_t
ddsrt_netstat_new (
  struct ddsrt_netstat_control **control,
  const char *device);

 \
\

DDS_EXPORT dds_return_t
ddsrt_netstat_free (
  struct ddsrt_netstat_control *control);

 \
\

DDS_EXPORT dds_return_t
ddsrt_netstat_get (
  struct ddsrt_netstat_control *control,
  struct ddsrt_netstat *stats);

#if defined(__cplusplus)
}
#endif

#endif  

#endif  

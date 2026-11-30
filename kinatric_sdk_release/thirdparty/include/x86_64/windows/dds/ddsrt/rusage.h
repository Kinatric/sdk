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

#ifndef DDSRT_RUSAGE_H
#define DDSRT_RUSAGE_H


#include <stddef.h>

#include "dds/config.h"
#include "dds/ddsrt/time.h"
#include "dds/ddsrt/retcode.h"
#include "dds/ddsrt/threads.h"

#if DDSRT_HAVE_RUSAGE

#if defined (__cplusplus)
extern "C" {
#endif

typedef struct {
  dds_time_t utime;  
  dds_time_t stime;  
  size_t maxrss;  
  size_t idrss;  \

  size_t nvcsw;  
  size_t nivcsw;  
} ddsrt_rusage_t;

enum ddsrt_getrusage_who {
  DDSRT_RUSAGE_SELF,
  DDSRT_RUSAGE_THREAD
};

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

DDS_EXPORT dds_return_t ddsrt_getrusage(enum ddsrt_getrusage_who who, ddsrt_rusage_t *usage);

#if DDSRT_HAVE_THREAD_LIST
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

DDS_EXPORT dds_return_t ddsrt_getrusage_anythread (ddsrt_thread_list_id_t tid, ddsrt_rusage_t * __restrict usage);
#endif

#if defined (__cplusplus)
}
#endif

#endif  

#endif  

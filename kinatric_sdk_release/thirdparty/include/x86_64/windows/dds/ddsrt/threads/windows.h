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

#ifndef DDSRT_WINDOWS_THREADS_H
#define DDSRT_WINDOWS_THREADS_H

#include "dds/ddsrt/types.h"

#define DDSRT_HAVE_THREAD_SETNAME (1)
#define DDSRT_HAVE_THREAD_LIST (1)

#if defined (__cplusplus)
extern "C" {
#endif

typedef struct {
  DWORD tid;
  HANDLE handle;
} ddsrt_thread_t;

typedef uint32_t ddsrt_tid_t;
#define PRIdTID PRIu32

typedef HANDLE ddsrt_thread_list_id_t;

#if defined (__cplusplus)
}
#endif

#endif  

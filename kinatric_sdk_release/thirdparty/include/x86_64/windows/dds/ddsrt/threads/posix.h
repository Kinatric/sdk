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

#ifndef DDSRT_POSIX_THREAD_H
#define DDSRT_POSIX_THREAD_H

#include <pthread.h>

#if defined(__VXWORKS__)
#define DDSRT_HAVE_THREAD_SETNAME (0)
#else
#define DDSRT_HAVE_THREAD_SETNAME (1)
#endif
#if defined (__linux) || defined (__APPLE__)
#define DDSRT_HAVE_THREAD_LIST (1)
#else
#define DDSRT_HAVE_THREAD_LIST (0)
#endif

#if defined (__cplusplus)
extern "C" {
#endif

#if defined(__linux)
typedef long int ddsrt_tid_t;
#define PRIdTID "ld"
typedef long int ddsrt_thread_list_id_t;
 
#elif defined(__FreeBSD__) && (__FreeBSD__ >= 9)
 
typedef int ddsrt_tid_t;
#define PRIdTID "d"
 
#elif defined(__APPLE__) && !(defined(__MAC_OS_X_VERSION_MIN_REQUIRED) && \
                                      __MAC_OS_X_VERSION_MIN_REQUIRED < 1060)
 
typedef uint64_t ddsrt_tid_t;
#define PRIdTID PRIu64
 
typedef uint32_t ddsrt_thread_list_id_t;
 
#elif defined(__VXWORKS__)
 
typedef TASK_ID ddsrt_tid_t;
# if defined(_WRS_CONFIG_LP64)
#   define PRIdPID PRIuPTR  
# else
#   define PRIdPID "d"  
# endif
 
#else
typedef uintptr_t ddsrt_tid_t;
#define PRIdTID PRIuPTR
#endif

 
typedef struct {
    pthread_t v;
} ddsrt_thread_t;

#if defined (__cplusplus)
}
#endif

#endif  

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

#ifndef DDSRT_THREADS_H
#define DDSRT_THREADS_H

#include <stdbool.h>
#include <stdint.h>

#include "dds/config.h"
#include "dds/export.h"
#include "dds/ddsrt/attributes.h"
#include "dds/ddsrt/retcode.h"
#include "dds/ddsrt/sched.h"

#if DDSRT_WITH_FREERTOS
#include "dds/ddsrt/threads/freertos.h"
#elif _WIN32
#include "dds/ddsrt/threads/windows.h"
#else
#include "dds/ddsrt/threads/posix.h"
#endif

#if defined (__cplusplus)
extern "C" {
#endif

#if defined(_MSC_VER) || __MINGW__
   \
\

#define ddsrt_thread_local __declspec(thread)
#elif defined(__GNUC__) || (defined(__clang__) && __clang_major__ >= 2)
   \

   \

#define ddsrt_thread_local __thread
#elif defined(__SUNPRO_C) || defined(__SUNPRO_CC)
#define ddsrt_thread_local __thread
#else
#error "Thread-local storage is not supported"
#endif

 \
\

typedef uint32_t (*ddsrt_thread_routine_t)(void*);

 \
\

typedef struct {
   
  ddsrt_sched_t schedClass;
   
  int32_t schedPriority;
   
  uint32_t stackSize;
} ddsrt_threadattr_t;

 \
\

DDS_EXPORT void
ddsrt_threadattr_init(
   ddsrt_threadattr_t *attr)
ddsrt_nonnull_all;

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

DDS_EXPORT dds_return_t
ddsrt_thread_create(
  ddsrt_thread_t *thread,
  const char *name,
  const ddsrt_threadattr_t *attr,
  ddsrt_thread_routine_t start_routine,
  void *arg)
ddsrt_nonnull((1,2,3,4));

 \
\
\
\

DDS_EXPORT ddsrt_tid_t
ddsrt_gettid(void);

 \
\
\
\

DDS_EXPORT ddsrt_tid_t
ddsrt_gettid_for_thread( ddsrt_thread_t thread);


 \
\
\
\

DDS_EXPORT ddsrt_thread_t
ddsrt_thread_self(void);

 \
\
\
\

DDS_EXPORT bool
ddsrt_thread_equal(ddsrt_thread_t t1, ddsrt_thread_t t2);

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

DDS_EXPORT dds_return_t
ddsrt_thread_join(
  ddsrt_thread_t thread,
  uint32_t *thread_result);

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

DDS_EXPORT size_t
ddsrt_thread_getname(
  char *__restrict name,
  size_t size);

 \
\
\
\
\
\
\

#if DDSRT_HAVE_THREAD_SETNAME
DDS_EXPORT void
ddsrt_thread_setname(
  const char *__restrict name);
#endif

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
\
\
\

DDS_EXPORT dds_return_t ddsrt_thread_list (ddsrt_thread_list_id_t * __restrict tids, size_t size);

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

DDS_EXPORT dds_return_t ddsrt_thread_getname_anythread (ddsrt_thread_list_id_t tid, char *__restrict name, size_t size);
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

DDS_EXPORT dds_return_t
ddsrt_thread_cleanup_push(
  void (*routine)(void*),
  void *arg);

 \
\
\
\
\

DDS_EXPORT dds_return_t
ddsrt_thread_cleanup_pop(
  int execute);

 \
\
\
\
\

DDS_EXPORT void
ddsrt_thread_init(uint32_t reason);

 \
\
\
\
\
\
\

DDS_EXPORT void
ddsrt_thread_fini(uint32_t reason);

#if defined (__cplusplus)
}
#endif

#endif  

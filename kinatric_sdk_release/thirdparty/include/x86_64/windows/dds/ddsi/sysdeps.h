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

#ifndef SYSDEPS_H
#define SYSDEPS_H

#include "dds/export.h"
#include "dds/ddsrt/threads.h"

#if defined (__cplusplus)
extern "C" {
#endif

#define ASSERT_RDLOCK_HELD(x) ((void) 0)
#define ASSERT_WRLOCK_HELD(x) ((void) 0)
#define ASSERT_MUTEX_HELD(x) ((void) 0)

struct ddsrt_log_cfg;
DDS_EXPORT void log_stacktrace (const struct ddsrt_log_cfg *logcfg, const char *name, ddsrt_thread_t tid);

#if defined (__cplusplus)
}
#endif

#endif  

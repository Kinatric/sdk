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

#ifndef DDSRT_FILESYSTEM_WINDOWS_H
#define DDSRT_FILESYSTEM_WINDOWS_H

#include <sys/types.h>
#include <sys/stat.h>

#include "dds/ddsrt/types.h"

typedef HANDLE ddsrt_dir_handle_t;
typedef unsigned short ddsrt_mode_t;

#define DDSRT_PATH_MAX MAX_PATH
#define DDSRT_FILESEPCHAR '\\'

#if defined(__cplusplus)
extern "C" {
#endif

#if defined(__cplusplus)
}
#endif

#endif  

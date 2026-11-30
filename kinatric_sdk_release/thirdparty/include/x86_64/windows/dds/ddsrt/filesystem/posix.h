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

#ifndef DDSRT_FILESYSTEM_POSIX_H
#define DDSRT_FILESYSTEM_POSIX_H

#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <limits.h>

typedef DIR *ddsrt_dir_handle_t;
typedef mode_t ddsrt_mode_t;

#define DDSRT_PATH_MAX PATH_MAX
#define DDSRT_FILESEPCHAR '/'

#if defined(__cplusplus)
extern "C" {
#endif

#if defined(__cplusplus)
}
#endif

#endif  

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

#ifndef DDSRT_FILESYSTEM_H
#define DDSRT_FILESYSTEM_H

#include <stddef.h>

#include "dds/export.h"
#include "dds/config.h"
#include "dds/ddsrt/retcode.h"
#include "dds/ddsrt/time.h"

#if DDSRT_HAVE_FILESYSTEM

#if _WIN32
#include "dds/ddsrt/filesystem/windows.h"
#else
#include "dds/ddsrt/filesystem/posix.h"
#endif

#if defined (__cplusplus)
extern "C" {
#endif

struct ddsrt_stat {
  ddsrt_mode_t stat_mode;
  size_t stat_size;
  dds_time_t  stat_mtime;
};


struct ddsrt_dirent {
    char d_name[DDSRT_PATH_MAX + 1];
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

DDS_EXPORT dds_return_t ddsrt_opendir(const char *name, ddsrt_dir_handle_t *dir);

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

DDS_EXPORT dds_return_t ddsrt_closedir(ddsrt_dir_handle_t d);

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

DDS_EXPORT dds_return_t ddsrt_readdir(ddsrt_dir_handle_t d, struct ddsrt_dirent *direntp);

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

DDS_EXPORT dds_return_t ddsrt_stat(const char *path, struct ddsrt_stat *buf);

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

DDS_EXPORT char* ddsrt_file_normalize(const char *filepath);

 \
\
\
\

DDS_EXPORT const char* ddsrt_file_sep(void);

#if defined (__cplusplus)
}
#endif

#endif  

#endif  

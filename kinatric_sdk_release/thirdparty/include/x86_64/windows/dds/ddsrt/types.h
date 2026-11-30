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

#ifndef DDSRT_TYPES_H
#define DDSRT_TYPES_H

#include <stdbool.h>
#include <stdint.h>

#if _WIN32
# include "dds/ddsrt/types/windows.h"
#elif __VXWORKS__
# include "dds/ddsrt/types/vxworks.h"
#else
# include "dds/ddsrt/types/posix.h"
#endif

#define PRIdSIZE "zd"
#define PRIuSIZE "zu"
#define PRIxSIZE "zx"

#endif  

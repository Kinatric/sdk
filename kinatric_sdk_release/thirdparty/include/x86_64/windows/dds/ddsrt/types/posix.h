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

#ifndef DDSRT_TYPES_POSIX_H
#define DDSRT_TYPES_POSIX_H

#include <stdint.h>
#include <inttypes.h>
#if defined(__IAR_SYSTEMS_ICC__)
typedef long int ssize_t;
#else
#include <unistd.h>
#endif

#endif  

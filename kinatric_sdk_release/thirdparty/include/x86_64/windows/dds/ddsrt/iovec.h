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

#ifndef DDSRT_IOVEC_H
#define DDSRT_IOVEC_H

#if _WIN32
typedef unsigned ddsrt_iov_len_t;
typedef struct ddsrt_iovec {
  ddsrt_iov_len_t iov_len;
  void *iov_base;
} ddsrt_iovec_t;

 
typedef unsigned long ddsrt_msg_iovlen_t;

#else  

#if DDSRT_WITH_LWIP
#include <lwip/sockets.h>
#else
#include <stddef.h>
#include <sys/socket.h>
#endif

typedef struct iovec ddsrt_iovec_t;
typedef size_t ddsrt_iov_len_t;

#if defined(__linux) && !LWIP_SOCKET
typedef size_t ddsrt_msg_iovlen_t;
#else  
typedef int ddsrt_msg_iovlen_t;
#endif

#endif  

#endif

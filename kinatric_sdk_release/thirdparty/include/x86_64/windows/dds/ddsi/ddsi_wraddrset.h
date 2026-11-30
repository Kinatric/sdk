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

#ifndef DDSI_WRADDRSET_H
#define DDSI_WRADDRSET_H

#include <stddef.h>
#include <stdbool.h>

#if defined (__cplusplus)
extern "C" {
#endif

struct addrset;
struct ddsi_writer;

struct addrset *compute_writer_addrset (const struct ddsi_writer *wr);

#if defined (__cplusplus)
}
#endif

#endif  

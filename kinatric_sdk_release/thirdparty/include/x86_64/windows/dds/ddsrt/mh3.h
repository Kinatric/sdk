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

#ifndef DDSRT_MH3_H
#define DDSRT_MH3_H

#include <stdint.h>
#include <stddef.h>

#include "dds/export.h"

#if defined(__cplusplus)
extern "C" {
#endif

DDS_EXPORT uint32_t
ddsrt_mh3(
  const void *key,
  size_t len,
  uint32_t seed);

#if defined(__cplusplus)
}
#endif

#endif  

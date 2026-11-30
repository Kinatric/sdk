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

#ifndef DDSI_GUID_H
#define DDSI_GUID_H

#include <stdint.h>

#if defined (__cplusplus)
extern "C" {
#endif

typedef union ddsi_guid_prefix {
  unsigned char s[12];
  uint32_t u[3];
} ddsi_guid_prefix_t;
typedef union ddsi_entityid {
  uint32_t u;
} ddsi_entityid_t;
typedef struct ddsi_guid {
  ddsi_guid_prefix_t prefix;
  ddsi_entityid_t entityid;
} ddsi_guid_t;

#if defined (__cplusplus)
}
#endif

#endif

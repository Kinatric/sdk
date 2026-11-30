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

#ifndef DDSI_OWNIP_H
#define DDSI_OWNIP_H

#include <stdbool.h>

#include "dds/ddsrt/ifaddrs.h"
#include "dds/ddsrt/sockets.h"
#include "dds/ddsi/ddsi_locator.h"

#if defined (__cplusplus)
extern "C" {
#endif

struct ddsi_domaingv;

struct nn_interface {
  ddsi_locator_t loc;  
  ddsi_locator_t extloc;  
  ddsi_locator_t netmask;
  uint32_t if_index;
  unsigned mc_capable: 1;
  unsigned mc_flaky: 1;
  unsigned point_to_point: 1;
  unsigned loopback: 1;
  unsigned link_local: 1;
  unsigned prefer_multicast: 1;
  int32_t priority;
  char *name;
};

int find_own_ip (struct ddsi_domaingv *gv);

#if defined (__cplusplus)
}
#endif

#endif  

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

#ifndef DDSI_ACKNACK_H
#define DDSI_ACKNACK_H

#include <stddef.h>
#include <stdbool.h>

#include "dds/ddsrt/time.h"
#include "dds/ddsi/q_xevent.h"
#include "dds/ddsi/ddsi_entity.h"
#include "dds/ddsi/q_protocol.h"

#if defined (__cplusplus)
extern "C" {
#endif

enum add_AckNack_result {
  AANR_SUPPRESSED_ACK,   
  AANR_ACK,              
  AANR_SUPPRESSED_NACK,  
  AANR_NACK,             
  AANR_NACKFRAG_ONLY     
};

void sched_acknack_if_needed (struct xevent *ev, struct ddsi_proxy_writer *pwr, struct ddsi_pwr_rd_match *rwn, ddsrt_mtime_t tnow, bool avoid_suppressed_nack);

struct nn_xmsg *make_and_resched_acknack (struct xevent *ev, struct ddsi_proxy_writer *pwr, struct ddsi_pwr_rd_match *rwn, ddsrt_mtime_t tnow, bool avoid_suppressed_nack);

#if defined (__cplusplus)
}
#endif

#endif  

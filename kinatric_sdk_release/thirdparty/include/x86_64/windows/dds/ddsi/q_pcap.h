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

#ifndef Q_PCAP_H
#define Q_PCAP_H

#include <stdio.h>
#include "dds/ddsrt/time.h"

#if defined (__cplusplus)
extern "C" {
#endif

struct msghdr;

FILE * new_pcap_file (struct ddsi_domaingv *gv, const char *name);

void write_pcap_received (struct ddsi_domaingv *gv, ddsrt_wctime_t tstamp, const struct sockaddr_storage *src, const struct sockaddr_storage *dst, unsigned char *buf, size_t sz);
void write_pcap_sent (struct ddsi_domaingv *gv, ddsrt_wctime_t tstamp, const struct sockaddr_storage *src,
  const ddsrt_msghdr_t *hdr, size_t sz);

#if defined (__cplusplus)
}
#endif

#endif  

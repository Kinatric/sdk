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

#ifndef _DDSI_UDP_H_
#define _DDSI_UDP_H_

#if defined (__cplusplus)
extern "C" {
#endif

typedef struct nn_udpv4mcgen_address {
   
  struct in_addr ipv4;
  uint8_t base;
  uint8_t count;
  uint8_t idx;  
} nn_udpv4mcgen_address_t;

DDS_EXPORT int ddsi_udp_init (struct ddsi_domaingv *gv);

#if defined (__cplusplus)
}
#endif

#endif

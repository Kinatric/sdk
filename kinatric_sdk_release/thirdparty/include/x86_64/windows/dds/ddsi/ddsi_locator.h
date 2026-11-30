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

#ifndef DDSI_LOCATOR_H
#define DDSI_LOCATOR_H

#include <stdint.h>

#if defined (__cplusplus)
extern "C" {
#endif

struct ddsi_tran_factory;
struct ddsi_tran_conn;

 
typedef struct {
  int32_t kind;
  uint32_t port;
  unsigned char address[16];
} ddsi_locator_t;
typedef struct {
  ddsi_locator_t c;
  struct ddsi_tran_conn *conn;
} ddsi_xlocator_t;

#if defined (__cplusplus)
}
#endif

#endif  

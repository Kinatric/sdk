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

#ifndef Q_INIT_H
#define Q_INIT_H

#if defined (__cplusplus)
extern "C" {
#endif

int create_multicast_sockets (struct ddsi_domaingv *gv);
int joinleave_spdp_defmcip (struct ddsi_domaingv *gv, int dojoin);

#if defined (__cplusplus)
}
#endif

#endif

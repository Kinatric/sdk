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

#ifndef DDSI_HANDSHAKE_H
#define DDSI_HANDSHAKE_H

#include "dds/ddsi/ddsi_entity.h"

#if defined (__cplusplus)
extern "C" {
#endif

struct ddsi_participant;
struct ddsi_proxy_participant;
struct ddsi_handshake;
struct dssi_hsadmin;

enum ddsi_handshake_state {
    STATE_HANDSHAKE_IN_PROGRESS,
    STATE_HANDSHAKE_TIMED_OUT,
    STATE_HANDSHAKE_FAILED,
    STATE_HANDSHAKE_PROCESSED,
    STATE_HANDSHAKE_SEND_TOKENS,
    STATE_HANDSHAKE_OK
};

 \

typedef void (*ddsi_handshake_end_cb_t)(
    struct ddsi_handshake *handshake,
    struct ddsi_participant *pp,
    struct ddsi_proxy_participant *proxypp,
    enum ddsi_handshake_state result);

#ifdef DDS_HAS_SECURITY

#include "dds/ddsi/ddsi_security_msg.h"

 \
\
\
\
\
\
\

void ddsi_handshake_release(struct ddsi_handshake *handshake);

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
\

void ddsi_handshake_handle_message(struct ddsi_handshake *handshake, const struct ddsi_participant *pp, const struct ddsi_proxy_participant *proxypp, const struct nn_participant_generic_message *msg);

 \
\
\
\
\
\
\
\
\

void ddsi_handshake_crypto_tokens_received(struct ddsi_handshake *handshake);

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
\

int64_t ddsi_handshake_get_shared_secret(const struct ddsi_handshake *handshake);

 \
\
\
\
\
\
\
\
\

int64_t ddsi_handshake_get_handle(const struct ddsi_handshake *handshake);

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
\
\
\

void ddsi_handshake_register(struct ddsi_participant *pp, struct ddsi_proxy_participant *proxypp, ddsi_handshake_end_cb_t callback);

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

void ddsi_handshake_remove(struct ddsi_participant *pp, struct ddsi_proxy_participant *proxypp);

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

struct ddsi_handshake * ddsi_handshake_find(struct ddsi_participant *pp, struct ddsi_proxy_participant *proxypp);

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

struct ddsi_handshake * ddsi_handshake_find(struct ddsi_participant *pp, struct ddsi_proxy_participant *proxypp);

 \
\
\
\

void ddsi_handshake_admin_init(struct ddsi_domaingv *gv);

 \
\
\
\

void ddsi_handshake_admin_stop(struct ddsi_domaingv *gv);

 \
\
\
\

void ddsi_handshake_admin_deinit(struct ddsi_domaingv *gv);

#else  

#include "dds/ddsi/q_unused.h"

DDS_INLINE_EXPORT inline void ddsi_handshake_register(UNUSED_ARG(struct ddsi_participant *pp), UNUSED_ARG(struct ddsi_proxy_participant *proxypp), UNUSED_ARG(ddsi_handshake_end_cb_t callback))
{
}

DDS_INLINE_EXPORT inline void ddsi_handshake_release(UNUSED_ARG(struct ddsi_handshake *handshake))
{
}

DDS_INLINE_EXPORT inline void ddsi_handshake_crypto_tokens_received(UNUSED_ARG(struct ddsi_handshake *handshake))
{
}

DDS_INLINE_EXPORT inline int64_t ddsi_handshake_get_shared_secret(UNUSED_ARG(const struct ddsi_handshake *handshake))
{
  return 0;
}

DDS_INLINE_EXPORT inline int64_t ddsi_handshake_get_handle(UNUSED_ARG(const struct ddsi_handshake *handshake))
{
  return 0;
}

DDS_INLINE_EXPORT inline void ddsi_handshake_remove(UNUSED_ARG(struct ddsi_participant *pp), UNUSED_ARG(struct ddsi_proxy_participant *proxypp), UNUSED_ARG(struct ddsi_handshake *handshake))
{
}

DDS_INLINE_EXPORT inline struct ddsi_handshake * ddsi_handshake_find(UNUSED_ARG(struct ddsi_participant *pp), UNUSED_ARG(struct ddsi_proxy_participant *proxypp))
{
  return NULL;
}

#endif  

#if defined (__cplusplus)
}
#endif

#endif  

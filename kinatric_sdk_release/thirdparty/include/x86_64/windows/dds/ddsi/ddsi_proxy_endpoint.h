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

#ifndef DDSI_PROXY_ENDPOINT_H
#define DDSI_PROXY_ENDPOINT_H

#include "dds/export.h"
#include "dds/features.h"

#include "dds/ddsrt/avl.h"
#include "dds/ddsrt/atomics.h"
#include "dds/ddsi/ddsi_guid.h"
#include "dds/ddsi/ddsi_domaingv.h"
#include "dds/ddsi/ddsi_entity.h"

#if defined (__cplusplus)
extern "C" {
#endif

struct ddsi_proxy_participant;
struct dds_qos;
struct addrset;

struct ddsi_proxy_endpoint_common
{
  struct ddsi_proxy_participant *proxypp;  
  struct ddsi_proxy_endpoint_common *next_ep;  
  struct ddsi_proxy_endpoint_common *prev_ep;  
  struct dds_qos *xqos;  
  struct addrset *as;  
  ddsi_guid_t group_guid;  
  nn_vendorid_t vendor;  
  seqno_t seq;  
#ifdef DDS_HAS_TYPE_DISCOVERY
  struct ddsi_type_pair *type_pair;
#endif
#ifdef DDS_HAS_SECURITY
  nn_security_info_t security_info;
#endif
};

struct ddsi_generic_proxy_endpoint {
  struct ddsi_entity_common e;
  struct ddsi_proxy_endpoint_common c;
};

struct ddsi_proxy_writer {
  struct ddsi_entity_common e;
  struct ddsi_proxy_endpoint_common c;
  ddsrt_avl_tree_t readers;  
  int32_t n_reliable_readers;  
  int32_t n_readers_out_of_sync;  
  seqno_t last_seq;  
  uint32_t last_fragnum;  
  nn_count_t nackfragcount;  
  ddsrt_atomic_uint32_t next_deliv_seq_lowword;  
  unsigned deliver_synchronously: 1;  
  unsigned have_seen_heartbeat: 1;  
  unsigned local_matching_inprogress: 1;  
  unsigned alive: 1;  
  unsigned filtered: 1;  
  unsigned redundant_networking: 1;  
#ifdef DDS_HAS_SSM
  unsigned supports_ssm: 1;  
#endif
#ifdef DDS_HAS_SHM
  unsigned is_iceoryx : 1;
#endif
  uint32_t alive_vclock;  
  struct nn_defrag *defrag;  
  struct nn_reorder *reorder;  
  struct nn_dqueue *dqueue;  
  struct xeventq *evq;  
  struct ddsi_local_reader_ary rdary;  
  ddsi2direct_directread_cb_t ddsi2direct_cb;
  void *ddsi2direct_cbarg;
  struct lease *lease;
};


typedef int (*ddsi_filter_fn_t)(struct ddsi_writer *wr, struct ddsi_proxy_reader *prd, struct ddsi_serdata *serdata);

struct ddsi_proxy_reader {
  struct ddsi_entity_common e;
  struct ddsi_proxy_endpoint_common c;
  unsigned deleting: 1;  
  unsigned is_fict_trans_reader: 1;  
  unsigned requests_keyhash: 1;  
  unsigned redundant_networking: 1;  
#ifdef DDS_HAS_SSM
  unsigned favours_ssm: 1;  
#endif
#ifdef DDS_HAS_SHM
  unsigned is_iceoryx: 1;
#endif
  ddsrt_avl_tree_t writers;  
  uint32_t receive_buffer_size;  
  ddsi_filter_fn_t filter;
};

DDS_EXPORT extern const ddsrt_avl_treedef_t ddsi_pwr_readers_treedef;
DDS_EXPORT extern const ddsrt_avl_treedef_t ddsi_prd_writers_treedef;

void ddsi_proxy_writer_set_alive_may_unlock (struct ddsi_proxy_writer *pwr, bool notify);
int ddsi_proxy_writer_set_notalive (struct ddsi_proxy_writer *pwr, bool notify);
void ddsi_proxy_writer_get_alive_state (struct ddsi_proxy_writer *pwr, struct ddsi_alive_state *st);
struct ddsi_entity_common *ddsi_entity_common_from_proxy_endpoint_common (const struct ddsi_proxy_endpoint_common *c);
bool ddsi_is_proxy_endpoint (const struct ddsi_entity_common *e);


 \

DDS_EXPORT int ddsi_new_proxy_writer (struct ddsi_domaingv *gv, const struct ddsi_guid *ppguid, const struct ddsi_guid *guid, struct addrset *as, const struct ddsi_plist *plist, struct nn_dqueue *dqueue, struct xeventq *evq, ddsrt_wctime_t timestamp, seqno_t seq);
DDS_EXPORT int ddsi_new_proxy_reader (struct ddsi_domaingv *gv, const struct ddsi_guid *ppguid, const struct ddsi_guid *guid, struct addrset *as, const struct ddsi_plist *plist, ddsrt_wctime_t timestamp, seqno_t seq
#ifdef DDS_HAS_SSM
, int favours_ssm
#endif
);

 \
\
\
\

DDS_EXPORT int ddsi_delete_proxy_writer (struct ddsi_domaingv *gv, const struct ddsi_guid *guid, ddsrt_wctime_t timestamp, int isimplicit);
DDS_EXPORT int ddsi_delete_proxy_reader (struct ddsi_domaingv *gv, const struct ddsi_guid *guid, ddsrt_wctime_t timestamp, int isimplicit);

DDS_EXPORT void ddsi_update_proxy_reader (struct ddsi_proxy_reader *prd, seqno_t seq, struct addrset *as, const struct dds_qos *xqos, ddsrt_wctime_t timestamp);
DDS_EXPORT void ddsi_update_proxy_writer (struct ddsi_proxy_writer *pwr, seqno_t seq, struct addrset *as, const struct dds_qos *xqos, ddsrt_wctime_t timestamp);

#if defined (__cplusplus)
}
#endif

#endif  

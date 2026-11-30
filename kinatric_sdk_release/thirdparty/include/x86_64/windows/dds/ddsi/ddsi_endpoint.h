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

#ifndef DDSI_ENDPOINT_H
#define DDSI_ENDPOINT_H

#include "dds/export.h"
#include "dds/features.h"

#include "dds/ddsrt/fibheap.h"

#if defined (__cplusplus)
extern "C" {
#endif

struct ddsi_participant;
struct ddsi_type_pair;
struct ddsi_entity_common;
struct ddsi_endpoint_common;
struct dds_qos;

 \

enum ddsi_liveliness_changed_data_extra {
  DDSI_LIVELINESS_CHANGED_ADD_ALIVE,
  DDSI_LIVELINESS_CHANGED_ADD_NOT_ALIVE,
  DDSI_LIVELINESS_CHANGED_REMOVE_NOT_ALIVE,
  DDSI_LIVELINESS_CHANGED_REMOVE_ALIVE,
  DDSI_LIVELINESS_CHANGED_ALIVE_TO_NOT_ALIVE,
  DDSI_LIVELINESS_CHANGED_NOT_ALIVE_TO_ALIVE
};

struct ddsi_endpoint_common {
  struct ddsi_participant *pp;
  ddsi_guid_t group_guid;
#ifdef DDS_HAS_TYPE_DISCOVERY
  struct ddsi_type_pair *type_pair;
#endif
};

enum ddsi_writer_state {
  WRST_OPERATIONAL,  
  WRST_INTERRUPT,  
  WRST_LINGERING,  
  WRST_DELETING  
};

typedef ddsrt_atomic_uint64_t seq_xmit_t;

struct ldur_fhnode {
  ddsrt_fibheap_node_t heapnode;
  dds_duration_t ldur;
};

struct ddsi_writer
{
  struct ddsi_entity_common e;
  struct ddsi_endpoint_common c;
  ddsi_status_cb_t status_cb;
  void * status_cb_entity;
  ddsrt_cond_t throttle_cond;  
  seqno_t seq;  
  seqno_t cs_seq;  
  seq_xmit_t seq_xmit;  
  seqno_t min_local_readers_reject_seq;  
  nn_count_t hbcount;  
  nn_count_t hbfragcount;  
  int throttling;  
  struct hbcontrol hbcontrol;  
  struct dds_qos *xqos;
  enum ddsi_writer_state state;
  unsigned reliable: 1;  
  unsigned handle_as_transient_local: 1;  
  unsigned force_md5_keyhash: 1;  
  unsigned retransmitting: 1;  
  unsigned alive: 1;  
  unsigned test_ignore_acknack : 1;  
  unsigned test_suppress_retransmit : 1;  
  unsigned test_suppress_heartbeat : 1;  
  unsigned test_drop_outgoing_data : 1;  
#ifdef DDS_HAS_SHM
  unsigned has_iceoryx : 1;
#endif
#ifdef DDS_HAS_SSM
  unsigned supports_ssm: 1;
  struct addrset *ssm_as;
#endif
  uint32_t alive_vclock;  
  const struct ddsi_sertype * type;  
  struct addrset *as;  
  struct xevent *heartbeat_xevent;  
  struct ldur_fhnode *lease_duration;  
  struct whc *whc;  
  uint32_t whc_low, whc_high;  
  ddsrt_etime_t t_rexmit_start;
  ddsrt_etime_t t_rexmit_end;  
  ddsrt_etime_t t_whc_high_upd;  
  uint32_t init_burst_size_limit;  
  uint32_t rexmit_burst_size_limit;  
  uint32_t num_readers;  
  uint32_t num_reliable_readers;  
  uint32_t num_readers_requesting_keyhash;  
  ddsrt_avl_tree_t readers;  
  ddsrt_avl_tree_t local_readers;  
#ifdef DDS_HAS_NETWORK_PARTITIONS
  const struct ddsi_config_networkpartition_listelem *network_partition;
#endif
  uint32_t num_acks_received;  
  uint32_t num_nacks_received;  
  uint32_t throttle_count;  
  uint32_t throttle_tracing;
  uint32_t rexmit_count;  
  uint32_t rexmit_lost_count;  
  uint64_t rexmit_bytes;  
  uint64_t time_throttled;  
  uint64_t time_retransmit;  
  struct xeventq *evq;  
  struct ddsi_local_reader_ary rdary;  
  struct lease *lease;  
#ifdef DDS_HAS_SECURITY
  struct ddsi_writer_sec_attributes *sec_attr;
#endif
};

struct ddsi_local_orphan_writer {
  struct ddsi_writer wr;
};

struct ddsi_reader
{
  struct ddsi_entity_common e;
  struct ddsi_endpoint_common c;
  ddsi_status_cb_t status_cb;
  void * status_cb_entity;
  struct ddsi_rhc * rhc;  
  struct dds_qos *xqos;
  unsigned reliable: 1;  
  unsigned handle_as_transient_local: 1;  
  unsigned request_keyhash: 1;  
#ifdef DDS_HAS_SSM
  unsigned favours_ssm: 1;  
#endif
#ifdef DDS_HAS_SHM
  unsigned has_iceoryx : 1;
#endif
  nn_count_t init_acknack_count;  
#ifdef DDS_HAS_NETWORK_PARTITIONS
  struct networkpartition_address *uc_as;
  struct networkpartition_address *mc_as;
#endif
  const struct ddsi_sertype * type;  
  uint32_t num_writers;  
  ddsrt_avl_tree_t writers;  
  ddsrt_avl_tree_t local_writers;  
  ddsi2direct_directread_cb_t ddsi2direct_cb;
  void *ddsi2direct_cbarg;
#ifdef DDS_HAS_SECURITY
  struct ddsi_reader_sec_attributes *sec_attr;
#endif
};

DDS_EXPORT extern const ddsrt_avl_treedef_t ddsi_wr_readers_treedef;
DDS_EXPORT extern const ddsrt_avl_treedef_t ddsi_wr_local_readers_treedef;
DDS_EXPORT extern const ddsrt_avl_treedef_t ddsi_rd_writers_treedef;
DDS_EXPORT extern const ddsrt_avl_treedef_t ddsi_rd_local_writers_treedef;

DDS_INLINE_EXPORT inline seqno_t ddsi_writer_read_seq_xmit (const struct ddsi_writer *wr)
{
  return ddsrt_atomic_ld64 (&wr->seq_xmit);
}

DDS_INLINE_EXPORT inline void ddsi_writer_update_seq_xmit (struct ddsi_writer *wr, seqno_t nv)
{
  uint64_t ov;
  do {
    ov = ddsrt_atomic_ld64 (&wr->seq_xmit);
    if (nv <= ov) break;
  } while (!ddsrt_atomic_cas64 (&wr->seq_xmit, ov, nv));
}

 
bool ddsi_is_local_orphan_endpoint (const struct ddsi_entity_common *e);
int ddsi_is_keyed_endpoint_entityid (ddsi_entityid_t id);
int ddsi_is_builtin_volatile_endpoint (ddsi_entityid_t id);

DDS_EXPORT int ddsi_is_builtin_endpoint (ddsi_entityid_t id, nn_vendorid_t vendorid);

 
dds_return_t ddsi_new_writer_guid (struct ddsi_writer **wr_out, const struct ddsi_guid *guid, const struct ddsi_guid *group_guid, struct ddsi_participant *pp, const char *topic_name, const struct ddsi_sertype *type, const struct dds_qos *xqos, struct whc *whc, ddsi_status_cb_t status_cb, void *status_entity);
int ddsi_is_writer_entityid (ddsi_entityid_t id);
void ddsi_deliver_historical_data (const struct ddsi_writer *wr, const struct ddsi_reader *rd);
unsigned ddsi_remove_acked_messages (struct ddsi_writer *wr, struct whc_state *whcst, struct whc_node **deferred_free_list);
seqno_t ddsi_writer_max_drop_seq (const struct ddsi_writer *wr);
int ddsi_writer_must_have_hb_scheduled (const struct ddsi_writer *wr, const struct whc_state *whcst);
void ddsi_writer_set_retransmitting (struct ddsi_writer *wr);
void ddsi_writer_clear_retransmitting (struct ddsi_writer *wr);
dds_return_t ddsi_delete_writer_nolinger (struct ddsi_domaingv *gv, const struct ddsi_guid *guid);
void ddsi_writer_get_alive_state (struct ddsi_writer *wr, struct ddsi_alive_state *st);
void ddsi_rebuild_writer_addrset (struct ddsi_writer *wr);
void ddsi_writer_set_alive_may_unlock (struct ddsi_writer *wr, bool notify);
int ddsi_writer_set_notalive (struct ddsi_writer *wr, bool notify);

DDS_EXPORT struct ddsi_local_orphan_writer *ddsi_new_local_orphan_writer (struct ddsi_domaingv *gv, ddsi_entityid_t entityid, const char *topic_name, struct ddsi_sertype *type, const struct dds_qos *xqos, struct whc *whc);
DDS_EXPORT void ddsi_delete_local_orphan_writer (struct ddsi_local_orphan_writer *wr);
DDS_EXPORT dds_return_t ddsi_new_writer (struct ddsi_writer **wr_out, struct ddsi_guid *wrguid, const struct ddsi_guid *group_guid, struct ddsi_participant *pp, const char *topic_name, const struct ddsi_sertype *type, const struct dds_qos *xqos, struct whc * whc, ddsi_status_cb_t status_cb, void *status_cb_arg);
DDS_EXPORT void ddsi_update_writer_qos (struct ddsi_writer *wr, const struct dds_qos *xqos);
DDS_EXPORT void ddsi_make_writer_info(struct ddsi_writer_info *wrinfo, const struct ddsi_entity_common *e, const struct dds_qos *xqos, uint32_t statusinfo);
DDS_EXPORT dds_return_t ddsi_writer_wait_for_acks (struct ddsi_writer *wr, const ddsi_guid_t *rdguid, dds_time_t abstimeout);
DDS_EXPORT dds_return_t ddsi_unblock_throttled_writer (struct ddsi_domaingv *gv, const struct ddsi_guid *guid);
DDS_EXPORT dds_return_t ddsi_delete_writer (struct ddsi_domaingv *gv, const struct ddsi_guid *guid);

 
dds_return_t ddsi_new_reader_guid (struct ddsi_reader **rd_out, const struct ddsi_guid *guid, const struct ddsi_guid *group_guid, struct ddsi_participant *pp, const char *topic_name, const struct ddsi_sertype *type, const struct dds_qos *xqos, struct ddsi_rhc *rhc, ddsi_status_cb_t status_cb, void * status_entity);
int ddsi_is_reader_entityid (ddsi_entityid_t id);
void ddsi_reader_update_notify_wr_alive_state (struct ddsi_reader *rd, const struct ddsi_writer *wr, const struct ddsi_alive_state *alive_state);
void ddsi_reader_update_notify_pwr_alive_state (struct ddsi_reader *rd, const struct ddsi_proxy_writer *pwr, const struct ddsi_alive_state *alive_state);
void ddsi_reader_update_notify_pwr_alive_state_guid (const struct ddsi_guid *rd_guid, const struct ddsi_proxy_writer *pwr, const struct ddsi_alive_state *alive_state);
void ddsi_update_reader_init_acknack_count (const ddsrt_log_cfg_t *logcfg, const struct entity_index *entidx, const struct ddsi_guid *rd_guid, nn_count_t count);

DDS_EXPORT dds_return_t ddsi_new_reader (struct ddsi_reader **rd_out, struct ddsi_guid *rdguid, const struct ddsi_guid *group_guid, struct ddsi_participant *pp, const char *topic_name, const struct ddsi_sertype *type, const struct dds_qos *xqos, struct ddsi_rhc * rhc, ddsi_status_cb_t status_cb, void *status_cb_arg);
DDS_EXPORT void ddsi_update_reader_qos (struct ddsi_reader *rd, const struct dds_qos *xqos);
DDS_EXPORT dds_return_t ddsi_delete_reader (struct ddsi_domaingv *gv, const struct ddsi_guid *guid);


#if defined (__cplusplus)
}
#endif

#endif  

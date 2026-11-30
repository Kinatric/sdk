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

#ifndef DDSI_ENTITY_MATCH_H
#define DDSI_ENTITY_MATCH_H

#include "dds/export.h"
#include "dds/features.h"

#include "dds/ddsrt/avl.h"
#include "dds/ddsi/ddsi_entity.h"
#include "dds/ddsi/q_addrset.h"

#if defined (__cplusplus)
extern "C" {
#endif

struct ddsi_participant;
struct ddsi_proxy_participant;
struct ddsi_writer;
struct ddsi_reader;
struct ddsi_proxy_writer;
struct ddsi_proxy_reader;
struct ddsi_alive_state;
struct ddsi_generic_proxy_endpoint;

struct bestab {
  unsigned besflag;
  unsigned entityid;
  const char *topic_name;
};

#ifdef DDS_HAS_SECURITY
struct setab {
  enum ddsi_entity_kind kind;
  uint32_t id;
};
#endif

struct ddsi_prd_wr_match {
  ddsrt_avl_node_t avlnode;
  ddsi_guid_t wr_guid;
#ifdef DDS_HAS_SECURITY
  int64_t crypto_handle;
#endif
};

struct ddsi_rd_pwr_match {
  ddsrt_avl_node_t avlnode;
  ddsi_guid_t pwr_guid;
  unsigned pwr_alive: 1;  
  uint32_t pwr_alive_vclock;  
#ifdef DDS_HAS_SSM
  ddsi_xlocator_t ssm_mc_loc;
  ddsi_xlocator_t ssm_src_loc;
#endif
#ifdef DDS_HAS_SECURITY
  int64_t crypto_handle;
#endif
};

struct ddsi_wr_rd_match {
  ddsrt_avl_node_t avlnode;
  ddsi_guid_t rd_guid;
};

struct ddsi_rd_wr_match {
  ddsrt_avl_node_t avlnode;
  ddsi_guid_t wr_guid;
  unsigned wr_alive: 1;  
  uint32_t wr_alive_vclock;  
};

struct ddsi_wr_prd_match {
  ddsrt_avl_node_t avlnode;
  ddsi_guid_t prd_guid;  
  unsigned assumed_in_sync: 1;  
  unsigned has_replied_to_hb: 1;  
  unsigned all_have_replied_to_hb: 1;  
  unsigned is_reliable: 1;  
  seqno_t min_seq;  
  seqno_t max_seq;  
  seqno_t seq;  
  seqno_t last_seq;  
  uint32_t num_reliable_readers_where_seq_equals_max;
  ddsi_guid_t arbitrary_unacked_reader;
  nn_count_t prev_acknack;  
  nn_count_t prev_nackfrag;  
  ddsrt_etime_t t_acknack_accepted;  
  ddsrt_etime_t t_nackfrag_accepted;  
  struct nn_lat_estim hb_to_ack_latency;
  ddsrt_wctime_t hb_to_ack_latency_tlastlog;
  uint32_t non_responsive_count;
  uint32_t rexmit_requests;
#ifdef DDS_HAS_SECURITY
  int64_t crypto_handle;
#endif
};

enum pwr_rd_match_syncstate {
  PRMSS_SYNC,  
  PRMSS_TLCATCHUP,  
  PRMSS_OUT_OF_SYNC  
};

struct last_nack_summary {
  seqno_t seq_end_p1;  
  seqno_t seq_base;
  uint32_t frag_end_p1;  
  uint32_t frag_base;
};

struct ddsi_pwr_rd_match {
  ddsrt_avl_node_t avlnode;
  ddsi_guid_t rd_guid;
  ddsrt_mtime_t tcreate;
  nn_count_t count;  
  nn_count_t prev_heartbeat;  
  ddsrt_wctime_t hb_timestamp;  
  ddsrt_etime_t t_heartbeat_accepted;  
  ddsrt_mtime_t t_last_nack;  
  ddsrt_mtime_t t_last_ack;  
  seqno_t last_seq;  
  struct last_nack_summary last_nack;
  struct xevent *acknack_xevent;  
  enum pwr_rd_match_syncstate in_sync;  
  unsigned ack_requested : 1;  
  unsigned heartbeat_since_ack : 1;  
  unsigned heartbeatfrag_since_ack : 1;  
  unsigned directed_heartbeat : 1;  
  unsigned nack_sent_on_nackdelay : 1;  
  unsigned filtered : 1;
  union {
    struct {
      seqno_t end_of_tl_seq;  
      struct nn_reorder *reorder;  
    } not_in_sync;
  } u;
#ifdef DDS_HAS_SECURITY
  int64_t crypto_handle;
#endif
};

void connect_writer_with_proxy_reader_secure (struct ddsi_writer *wr, struct ddsi_proxy_reader *prd, ddsrt_mtime_t tnow, int64_t crypto_handle);
void connect_reader_with_proxy_writer_secure (struct ddsi_reader *rd, struct ddsi_proxy_writer *pwr, ddsrt_mtime_t tnow, int64_t crypto_handle);
void match_writer_with_proxy_readers (struct ddsi_writer *wr, ddsrt_mtime_t tnow);
void match_writer_with_local_readers (struct ddsi_writer *wr, ddsrt_mtime_t tnow);
void match_reader_with_proxy_writers (struct ddsi_reader *rd, ddsrt_mtime_t tnow);
void match_reader_with_local_writers (struct ddsi_reader *rd, ddsrt_mtime_t tnow);
void match_proxy_writer_with_readers (struct ddsi_proxy_writer *pwr, ddsrt_mtime_t tnow);
void match_proxy_reader_with_writers (struct ddsi_proxy_reader *prd, ddsrt_mtime_t tnow);
void free_wr_prd_match (const struct ddsi_domaingv *gv, const ddsi_guid_t *wr_guid, struct ddsi_wr_prd_match *m);
void free_rd_pwr_match (struct ddsi_domaingv *gv, const ddsi_guid_t *rd_guid, struct ddsi_rd_pwr_match *m);
void free_pwr_rd_match (struct ddsi_pwr_rd_match *m);
void free_prd_wr_match (struct ddsi_prd_wr_match *m);
void free_rd_wr_match (struct ddsi_rd_wr_match *m);
void free_wr_rd_match (struct ddsi_wr_rd_match *m);

void writer_add_connection (struct ddsi_writer *wr, struct ddsi_proxy_reader *prd, int64_t crypto_handle);
void writer_add_local_connection (struct ddsi_writer *wr, struct ddsi_reader *rd);
void reader_add_connection (struct ddsi_reader *rd, struct ddsi_proxy_writer *pwr, nn_count_t *init_count, const struct ddsi_alive_state *alive_state, int64_t crypto_handle);
void reader_add_local_connection (struct ddsi_reader *rd, struct ddsi_writer *wr, const struct ddsi_alive_state *alive_state);
void proxy_writer_add_connection (struct ddsi_proxy_writer *pwr, struct ddsi_reader *rd, ddsrt_mtime_t tnow, nn_count_t init_count, int64_t crypto_handle);
void proxy_reader_add_connection (struct ddsi_proxy_reader *prd, struct ddsi_writer *wr, int64_t crypto_handle);

void writer_drop_connection (const struct ddsi_guid *wr_guid, const struct ddsi_proxy_reader *prd);
void writer_drop_local_connection (const struct ddsi_guid *wr_guid, struct ddsi_reader *rd);
void reader_drop_connection (const struct ddsi_guid *rd_guid, const struct ddsi_proxy_writer *pwr);
void reader_drop_local_connection (const struct ddsi_guid *rd_guid, const struct ddsi_writer *wr);
void proxy_writer_drop_connection (const struct ddsi_guid *pwr_guid, struct ddsi_reader *rd);
void proxy_reader_drop_connection (const struct ddsi_guid *prd_guid, struct ddsi_writer *wr);

void local_reader_ary_init (struct ddsi_local_reader_ary *x);
void local_reader_ary_fini (struct ddsi_local_reader_ary *x);
void local_reader_ary_setinvalid (struct ddsi_local_reader_ary *x);
void local_reader_ary_insert (struct ddsi_local_reader_ary *x, struct ddsi_reader *rd);
void local_reader_ary_remove (struct ddsi_local_reader_ary *x, struct ddsi_reader *rd);
void local_reader_ary_setfastpath_ok (struct ddsi_local_reader_ary *x, bool fastpath_ok);

#ifdef DDS_HAS_SECURITY
void handshake_end_cb (struct ddsi_handshake *handshake, struct ddsi_participant *pp, struct ddsi_proxy_participant *proxypp, enum ddsi_handshake_state result);
bool proxy_participant_has_pp_match (struct ddsi_domaingv *gv, struct ddsi_proxy_participant *proxypp);
void proxy_participant_create_handshakes (struct ddsi_domaingv *gv, struct ddsi_proxy_participant *proxypp);
void disconnect_proxy_participant_secure (struct ddsi_proxy_participant *proxypp);
void match_volatile_secure_endpoints (struct ddsi_participant *pp, struct ddsi_proxy_participant *proxypp);
void update_proxy_participant_endpoint_matching (struct ddsi_proxy_participant *proxypp, struct ddsi_participant *pp);
#endif

DDS_EXPORT void ddsi_update_proxy_endpoint_matching (const struct ddsi_domaingv *gv, struct ddsi_generic_proxy_endpoint *proxy_ep);

#if defined (__cplusplus)
}
#endif

#endif  

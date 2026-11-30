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

#ifndef DDSI_PROXY_PARTICIPANT_H
#define DDSI_PROXY_PARTICIPANT_H

#include "dds/export.h"
#include "dds/features.h"

#include "dds/ddsrt/atomics.h"
#include "dds/ddsrt/avl.h"
#include "dds/ddsrt/fibheap.h"
#include "dds/ddsi/ddsi_domaingv.h"
#include "dds/ddsi/ddsi_entity.h"
#include "dds/ddsi/ddsi_topic.h"

#if defined (__cplusplus)
extern "C" {
#endif

struct lease;
struct ddsi_plist;
struct addrset;
struct ddsi_proxy_endpoint_common;

struct ddsi_proxy_participant
{
  struct ddsi_entity_common e;
  uint32_t refc;  
  nn_vendorid_t vendor;  
  unsigned bes;  
  ddsi_guid_t privileged_pp_guid;  
  struct ddsi_plist *plist;  
  ddsrt_atomic_voidp_t minl_auto;  
  ddsrt_fibheap_t leaseheap_auto;  
  ddsrt_atomic_voidp_t minl_man;  
  ddsrt_fibheap_t leaseheap_man;  
  struct lease *lease;  
  struct addrset *as_default;  
  struct addrset *as_meta;  
  struct ddsi_proxy_endpoint_common *endpoints;  
#ifdef DDS_HAS_TOPIC_DISCOVERY
  ddsrt_avl_tree_t topics;
#endif
  seqno_t seq;  
  uint32_t receive_buffer_size;  
  unsigned implicitly_created : 1;  
  unsigned is_ddsi2_pp: 1;  
  unsigned minimal_bes_mode: 1;
  unsigned lease_expired: 1;
  unsigned deleting: 1;
  unsigned proxypp_have_spdp: 1;
  unsigned owns_lease: 1;
  unsigned redundant_networking: 1;  
#ifdef DDS_HAS_SECURITY
  nn_security_info_t security_info;
  struct ddsi_proxy_participant_sec_attributes *sec_attr;
#endif
};

#ifdef DDS_HAS_TOPIC_DISCOVERY
extern const ddsrt_avl_treedef_t ddsi_proxypp_proxytp_treedef;
#endif

 \
\
\
\

#define CF_IMPLICITLY_CREATED_PROXYPP          (1 << 0)
 \

#define CF_PARTICIPANT_IS_DDSI2                (1 << 1)
 
#define CF_PROXYPP_NO_SPDP                     (1 << 2)

int ddsi_update_proxy_participant_plist_locked (struct ddsi_proxy_participant *proxypp, seqno_t seq, const struct ddsi_plist *datap, ddsrt_wctime_t timestamp);
void ddsi_proxy_participant_reassign_lease (struct ddsi_proxy_participant *proxypp, struct lease *newlease);
void ddsi_purge_proxy_participants (struct ddsi_domaingv *gv, const ddsi_xlocator_t *loc, bool delete_from_as_disc);
int ddsi_ref_proxy_participant (struct ddsi_proxy_participant *proxypp, struct ddsi_proxy_endpoint_common *c);
void ddsi_unref_proxy_participant (struct ddsi_proxy_participant *proxypp, struct ddsi_proxy_endpoint_common *c);
void ddsi_proxy_participant_add_pwr_lease_locked (struct ddsi_proxy_participant * proxypp, const struct ddsi_proxy_writer * pwr);
void ddsi_proxy_participant_remove_pwr_lease_locked (struct ddsi_proxy_participant * proxypp, struct ddsi_proxy_writer * pwr);

 \
\
\
\
\
\
\


DDS_EXPORT bool ddsi_new_proxy_participant (struct ddsi_domaingv *gv, const struct ddsi_guid *guid, uint32_t bes, const struct ddsi_guid *privileged_pp_guid, struct addrset *as_default, struct addrset *as_meta, const struct ddsi_plist *plist, dds_duration_t tlease_dur, nn_vendorid_t vendor, unsigned custom_flags, ddsrt_wctime_t timestamp, seqno_t seq);
DDS_EXPORT int ddsi_delete_proxy_participant_by_guid (struct ddsi_domaingv *gv, const struct ddsi_guid *guid, ddsrt_wctime_t timestamp, int isimplicit);

#if defined (__cplusplus)
}
#endif

#endif  

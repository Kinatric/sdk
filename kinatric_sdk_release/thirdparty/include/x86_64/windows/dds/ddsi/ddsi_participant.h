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

#ifndef DDSI_PARTICIPANT_H
#define DDSI_PARTICIPANT_H

#include "dds/export.h"
#include "dds/features.h"

#include "dds/ddsrt/avl.h"
#include "dds/ddsrt/fibheap.h"
#include "dds/ddsrt/sync.h"
#include "dds/ddsi/ddsi_entity.h"

#if defined (__cplusplus)
extern "C" {
#endif

#define DPG_LOCAL 1
#define DPG_REMOTE 2

extern const ddsrt_fibheap_def_t ldur_fhdef;
extern const ddsrt_fibheap_def_t lease_fhdef_pp;

struct deleted_participant {
  ddsrt_avl_node_t avlnode;
  ddsi_guid_t guid;
  unsigned for_what;
  ddsrt_mtime_t t_prune;
};

struct deleted_participants_admin {
  ddsrt_mutex_t deleted_participants_lock;
  ddsrt_avl_tree_t deleted_participants;
  const ddsrt_log_cfg_t *logcfg;
  int64_t delay;
};

struct avail_entityid_set {
  struct inverse_uint32_set x;
};

enum ddsi_participant_state {
  DDSI_PARTICIPANT_STATE_INITIALIZING,
  DDSI_PARTICIPANT_STATE_OPERATIONAL,
  DDSI_PARTICIPANT_STATE_DELETE_STARTED,
  DDSI_PARTICIPANT_STATE_DELETING_BUILTINS
};

struct ddsi_participant
{
  struct ddsi_entity_common e;
  dds_duration_t lease_duration;  
  uint32_t bes;  
  unsigned is_ddsi2_pp: 1;  
  struct ddsi_plist *plist;  
  struct xevent *spdp_xevent;  
  struct xevent *pmd_update_xevent;  
  ddsi_locator_t m_locator;  
  ddsi_tran_conn_t m_conn;  
  struct avail_entityid_set avail_entityids;  
  ddsrt_mutex_t refc_lock;
  int32_t user_refc;  
  int32_t builtin_refc;  
  enum ddsi_participant_state state;  
  ddsrt_fibheap_t ldur_auto_wr;  
  ddsrt_atomic_voidp_t minl_man;  
  ddsrt_fibheap_t leaseheap_man;  
#ifdef DDS_HAS_SECURITY
  struct participant_sec_attributes *sec_attr;
  nn_security_info_t security_info;
#endif
};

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
\
\
\
\
\
\
\


 \
\

#define RTPS_PF_NO_BUILTIN_READERS 1u
 \
\
\

#define RTPS_PF_NO_BUILTIN_WRITERS 2u
 \
\

#define RTPS_PF_PRIVILEGED_PP 4u
   
#define RTPS_PF_IS_DDSI2_PP 8u
   
#define RTPS_PF_ONLY_LOCAL 16u


void ddsi_participant_add_wr_lease_locked (struct ddsi_participant * pp, const struct ddsi_writer * wr);
void ddsi_participant_remove_wr_lease_locked (struct ddsi_participant * pp, struct ddsi_writer * wr);
dds_return_t ddsi_participant_allocate_entityid (ddsi_entityid_t *id, uint32_t kind, struct ddsi_participant *pp);
void ddsi_participant_release_entityid (struct ddsi_participant *pp, ddsi_entityid_t id);
void ddsi_gc_participant_lease (struct gcreq *gcreq);
void ddsi_prune_deleted_participant_guids (struct deleted_participants_admin *admin, ddsrt_mtime_t tnow);
void ddsi_remove_deleted_participant_guid (struct deleted_participants_admin *admin, const struct ddsi_guid *guid, unsigned for_what);
void ddsi_remember_deleted_participant_guid (struct deleted_participants_admin *admin, const struct ddsi_guid *guid);
struct ddsi_participant *ddsi_ref_participant (struct ddsi_participant *pp, const struct ddsi_guid *guid_of_refing_entity);
void ddsi_unref_participant (struct ddsi_participant *pp, const struct ddsi_guid *guid_of_refing_entity);
struct deleted_participants_admin *ddsi_deleted_participants_admin_new (const ddsrt_log_cfg_t *logcfg, int64_t delay);
void ddsi_deleted_participants_admin_free (struct deleted_participants_admin *admin);
int ddsi_is_deleted_participant_guid (struct deleted_participants_admin *admin, const struct ddsi_guid *guid, unsigned for_what);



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

DDS_EXPORT dds_return_t ddsi_new_participant (struct ddsi_guid *ppguid, struct ddsi_domaingv *gv, unsigned flags, const struct ddsi_plist *plist);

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

DDS_EXPORT dds_return_t ddsi_delete_participant (struct ddsi_domaingv *gv, const struct ddsi_guid *ppguid);

 \
\
\
\
\
\

DDS_EXPORT void ddsi_update_participant_plist (struct ddsi_participant *pp, const struct ddsi_plist *plist);

 \
\
\
\
\
\

DDS_EXPORT dds_duration_t ddsi_participant_get_pmd_interval (struct ddsi_participant *pp);

 \
\
\
\
\
\
\
\

DDS_EXPORT struct ddsi_writer *ddsi_get_builtin_writer (const struct ddsi_participant *pp, unsigned entityid);

#if defined (__cplusplus)
}
#endif

#endif  

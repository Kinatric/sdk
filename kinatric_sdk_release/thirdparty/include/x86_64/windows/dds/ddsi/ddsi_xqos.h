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

#ifndef DDSI_XQOS_H
#define DDSI_XQOS_H

#include "dds/features.h"

#include "dds/ddsc/dds_public_qosdefs.h"
#include "dds/ddsi/q_protocol.h"
#include "dds/ddsi/q_rtps.h"
#include "dds/ddsi/q_log.h"

#if defined (__cplusplus)
extern "C" {
#endif

struct ddsi_typeinfo;

typedef struct ddsi_octetseq {
  uint32_t length;
  unsigned char *value;
} ddsi_octetseq_t;

typedef ddsi_octetseq_t dds_userdata_qospolicy_t;
typedef ddsi_octetseq_t dds_topicdata_qospolicy_t;
typedef ddsi_octetseq_t dds_groupdata_qospolicy_t;

typedef struct dds_property {
   \
\
\

  unsigned char propagate;
  char *name;
  char *value;
} dds_property_t;

typedef struct dds_propertyseq {
  uint32_t n;
  dds_property_t *props;
} dds_propertyseq_t;

typedef struct dds_binaryproperty {
   \
\
\

  unsigned char propagate;
  char *name;
  ddsi_octetseq_t value;
} dds_binaryproperty_t;

typedef struct dds_binarypropertyseq {
  uint32_t n;
  dds_binaryproperty_t *props;
} dds_binarypropertyseq_t;

typedef struct dds_property_qospolicy {
  dds_propertyseq_t value;
  dds_binarypropertyseq_t binary_value;
} dds_property_qospolicy_t;

typedef struct dds_durability_qospolicy {
  dds_durability_kind_t kind;
} dds_durability_qospolicy_t;

typedef struct dds_history_qospolicy {
  dds_history_kind_t kind;
  int32_t depth;
} dds_history_qospolicy_t;

typedef struct dds_resource_limits_qospolicy {
  int32_t max_samples;
  int32_t max_instances;
  int32_t max_samples_per_instance;
} dds_resource_limits_qospolicy_t;

typedef struct dds_durability_service_qospolicy {
  dds_duration_t service_cleanup_delay;
  dds_history_qospolicy_t history;
  dds_resource_limits_qospolicy_t resource_limits;
} dds_durability_service_qospolicy_t;

typedef struct dds_external_durability_service_qospolicy {
  ddsi_duration_t service_cleanup_delay;
  dds_history_qospolicy_t history;
  dds_resource_limits_qospolicy_t resource_limits;
} dds_external_durability_service_qospolicy_t;

typedef struct dds_presentation_qospolicy {
  dds_presentation_access_scope_kind_t access_scope;
  unsigned char coherent_access;
  unsigned char ordered_access;
} dds_presentation_qospolicy_t;

typedef struct dds_deadline_qospolicy {
  dds_duration_t deadline;
} dds_deadline_qospolicy_t;

typedef struct dds_external_deadline_qospolicy {
  ddsi_duration_t deadline;
} dds_external_deadline_qospolicy_t;

typedef struct dds_latency_budget_qospolicy {
  dds_duration_t duration;
} dds_latency_budget_qospolicy_t;

typedef struct dds_external_latency_budget_qospolicy {
  ddsi_duration_t duration;
} dds_external_latency_budget_qospolicy_t;

typedef struct dds_ownership_qospolicy {
  dds_ownership_kind_t kind;
} dds_ownership_qospolicy_t;

typedef struct dds_ownership_strength_qospolicy {
  int32_t value;
} dds_ownership_strength_qospolicy_t;

typedef struct dds_liveliness_qospolicy {
  dds_liveliness_kind_t kind;
  dds_duration_t lease_duration;
} dds_liveliness_qospolicy_t;

typedef struct dds_external_liveliness_qospolicy {
  dds_liveliness_kind_t kind;
  ddsi_duration_t lease_duration;
} dds_external_liveliness_qospolicy_t;

typedef struct dds_time_based_filter_qospolicy {
  dds_duration_t minimum_separation;
} dds_time_based_filter_qospolicy_t;

typedef struct dds_external_time_based_filter_qospolicy {
  ddsi_duration_t minimum_separation;
} dds_external_time_based_filter_qospolicy_t;

typedef struct ddsi_stringseq {
  uint32_t n;
  char **strs;
} ddsi_stringseq_t;

typedef ddsi_stringseq_t dds_partition_qospolicy_t;

typedef struct dds_reliability_qospolicy {
  dds_reliability_kind_t kind;
  dds_duration_t max_blocking_time;
} dds_reliability_qospolicy_t;

typedef enum dds_external_reliability_kind {
  DDS_EXTERNAL_RELIABILITY_BEST_EFFORT = 1,
  DDS_EXTERNAL_RELIABILITY_RELIABLE = 2
} dds_external_reliability_kind_t;

typedef struct dds_external_reliability_qospolicy {
  dds_external_reliability_kind_t kind;
  ddsi_duration_t max_blocking_time;
} dds_external_reliability_qospolicy_t;

typedef struct dds_transport_priority_qospolicy {
  int32_t value;
} dds_transport_priority_qospolicy_t;

typedef struct dds_lifespan_qospolicy {
  dds_duration_t duration;
} dds_lifespan_qospolicy_t;

typedef struct dds_external_lifespan_qospolicy {
  ddsi_duration_t duration;
} dds_external_lifespan_qospolicy_t;

typedef struct dds_destination_order_qospolicy {
  dds_destination_order_kind_t kind;
} dds_destination_order_qospolicy_t;

typedef struct dds_entity_factory_qospolicy {
  unsigned char autoenable_created_entities;
} dds_entity_factory_qospolicy_t;

typedef struct dds_writer_data_lifecycle_qospolicy {
  unsigned char autodispose_unregistered_instances;
} dds_writer_data_lifecycle_qospolicy_t;

typedef struct dds_reader_data_lifecycle_qospolicy {
  dds_duration_t autopurge_nowriter_samples_delay;
  dds_duration_t autopurge_disposed_samples_delay;
} dds_reader_data_lifecycle_qospolicy_t;

typedef struct dds_external_reader_data_lifecycle_qospolicy {
  ddsi_duration_t autopurge_nowriter_samples_delay;
  ddsi_duration_t autopurge_disposed_samples_delay;
} dds_external_reader_data_lifecycle_qospolicy_t;

typedef struct dds_subscription_keys_qospolicy {
  unsigned char use_key_list;
  ddsi_stringseq_t key_list;
} dds_subscription_keys_qospolicy_t;

typedef struct dds_reader_lifespan_qospolicy {
  unsigned char use_lifespan;
  dds_duration_t duration;
} dds_reader_lifespan_qospolicy_t;

typedef struct dds_external_reader_lifespan_qospolicy {
  unsigned char use_lifespan;
  ddsi_duration_t duration;
} dds_external_reader_lifespan_qospolicy_t;

typedef struct dds_writer_batching_qospolicy {
  unsigned char batch_updates;
} dds_writer_batching_qospolicy_t;

typedef struct dds_ignorelocal_qospolicy {
  dds_ignorelocal_kind_t value;
} dds_ignorelocal_qospolicy_t;

typedef struct dds_type_consistency_enforcement_qospolicy {
  dds_type_consistency_kind_t kind;
  bool ignore_sequence_bounds;
  bool ignore_string_bounds;
  bool ignore_member_names;
  bool prevent_type_widening;
  bool force_type_validation;
} dds_type_consistency_enforcement_qospolicy_t;

typedef uint32_t dds_locator_mask_t;

typedef struct dds_data_representation_id_seq {
  uint32_t n;
  dds_data_representation_id_t *ids;
} dds_data_representation_id_seq_t;

typedef struct dds_data_representation_qospolicy {
  dds_data_representation_id_seq_t value;
} dds_data_representation_qospolicy_t;


 

 
#define QP_TOPIC_NAME                        ((uint64_t)1 <<  0)
#define QP_TYPE_NAME                         ((uint64_t)1 <<  1)
#define QP_PRESENTATION                      ((uint64_t)1 <<  2)
#define QP_PARTITION                         ((uint64_t)1 <<  3)
#define QP_GROUP_DATA                        ((uint64_t)1 <<  4)
#define QP_TOPIC_DATA                        ((uint64_t)1 <<  5)
#define QP_DURABILITY                        ((uint64_t)1 <<  6)
#define QP_DURABILITY_SERVICE                ((uint64_t)1 <<  7)
#define QP_DEADLINE                          ((uint64_t)1 <<  8)
#define QP_LATENCY_BUDGET                    ((uint64_t)1 <<  9)
#define QP_LIVELINESS                        ((uint64_t)1 << 10)
#define QP_RELIABILITY                       ((uint64_t)1 << 11)
#define QP_DESTINATION_ORDER                 ((uint64_t)1 << 12)
#define QP_HISTORY                           ((uint64_t)1 << 13)
#define QP_RESOURCE_LIMITS                   ((uint64_t)1 << 14)
#define QP_TRANSPORT_PRIORITY                ((uint64_t)1 << 15)
#define QP_LIFESPAN                          ((uint64_t)1 << 16)
#define QP_USER_DATA                         ((uint64_t)1 << 17)
#define QP_OWNERSHIP                         ((uint64_t)1 << 18)
#define QP_OWNERSHIP_STRENGTH                ((uint64_t)1 << 19)
#define QP_TIME_BASED_FILTER                 ((uint64_t)1 << 20)
#define QP_ADLINK_WRITER_DATA_LIFECYCLE      ((uint64_t)1 << 21)
#define QP_ADLINK_READER_DATA_LIFECYCLE      ((uint64_t)1 << 22)
#define QP_ADLINK_READER_LIFESPAN            ((uint64_t)1 << 24)
#define QP_ADLINK_SUBSCRIPTION_KEYS          ((uint64_t)1 << 25)
#define QP_CYCLONE_WRITER_BATCHING           ((uint64_t)1 << 26)
#define QP_ADLINK_ENTITY_FACTORY             ((uint64_t)1 << 27)
#define QP_CYCLONE_IGNORELOCAL               ((uint64_t)1 << 30)
#define QP_PROPERTY_LIST                     ((uint64_t)1 << 31)
#define QP_TYPE_CONSISTENCY_ENFORCEMENT      ((uint64_t)1 << 32)
#define QP_TYPE_INFORMATION                  ((uint64_t)1 << 33)
#define QP_LOCATOR_MASK                      ((uint64_t)1 << 34)
#define QP_DATA_REPRESENTATION               ((uint64_t)1 << 35)
#define QP_ENTITY_NAME                       ((uint64_t)1 << 36)


 \
\
\

#define QP_RXO_MASK (QP_DURABILITY | QP_PRESENTATION | QP_DEADLINE | QP_LATENCY_BUDGET | QP_OWNERSHIP | QP_LIVELINESS | QP_RELIABILITY | QP_DESTINATION_ORDER | QP_DATA_REPRESENTATION)
#define QP_CHANGEABLE_MASK (QP_USER_DATA | QP_TOPIC_DATA | QP_GROUP_DATA | QP_DEADLINE | QP_LATENCY_BUDGET | QP_OWNERSHIP_STRENGTH | QP_TIME_BASED_FILTER | QP_PARTITION | QP_TRANSPORT_PRIORITY | QP_LIFESPAN | QP_ADLINK_ENTITY_FACTORY | QP_ADLINK_WRITER_DATA_LIFECYCLE | QP_ADLINK_READER_DATA_LIFECYCLE)
#define QP_UNRECOGNIZED_INCOMPATIBLE_MASK ((uint64_t) 0)

 \

struct dds_qos {
   
  uint64_t present;
  uint64_t aliased;

   \
\
\

   
   char *topic_name;
   char *type_name;
   char *entity_name;
#ifdef DDS_HAS_TYPE_DISCOVERY
   struct ddsi_typeinfo *type_information;
#endif
   
   dds_presentation_qospolicy_t presentation;
   dds_partition_qospolicy_t partition;
   dds_groupdata_qospolicy_t group_data;
   dds_entity_factory_qospolicy_t entity_factory;
   
   dds_topicdata_qospolicy_t topic_data;
   
   dds_durability_qospolicy_t durability;
   dds_durability_service_qospolicy_t durability_service;
   dds_deadline_qospolicy_t deadline;
   dds_latency_budget_qospolicy_t latency_budget;
   dds_liveliness_qospolicy_t liveliness;
   dds_reliability_qospolicy_t reliability;
   dds_destination_order_qospolicy_t destination_order;
   dds_history_qospolicy_t history;
   dds_resource_limits_qospolicy_t resource_limits;
   dds_transport_priority_qospolicy_t transport_priority;
   dds_lifespan_qospolicy_t lifespan;
   dds_userdata_qospolicy_t user_data;
   dds_ownership_qospolicy_t ownership;
   dds_ownership_strength_qospolicy_t ownership_strength;
   dds_time_based_filter_qospolicy_t time_based_filter;
   dds_writer_data_lifecycle_qospolicy_t writer_data_lifecycle;
   dds_reader_data_lifecycle_qospolicy_t reader_data_lifecycle;
   dds_subscription_keys_qospolicy_t subscription_keys;
   dds_reader_lifespan_qospolicy_t reader_lifespan;
   dds_writer_batching_qospolicy_t writer_batching;
   dds_ignorelocal_qospolicy_t ignorelocal;
   dds_property_qospolicy_t property;
   dds_type_consistency_enforcement_qospolicy_t type_consistency;
   dds_locator_mask_t ignore_locator_type;
   dds_data_representation_qospolicy_t data_representation;
};

struct nn_xmsg;

DDS_EXPORT extern const dds_qos_t ddsi_default_qos_reader;
DDS_EXPORT extern const dds_qos_t ddsi_default_qos_writer;
DDS_EXPORT extern const dds_qos_t ddsi_default_qos_topic;
DDS_EXPORT extern const dds_qos_t ddsi_default_qos_publisher_subscriber;

 \
\
\
\
\
\
\

DDS_EXPORT void ddsi_xqos_init_empty (dds_qos_t *xqos);

 \
\
\
\
\

DDS_EXPORT void ddsi_xqos_copy (dds_qos_t *dst, const dds_qos_t *src);

 \
\
\
\
\
\
\
\
\

DDS_EXPORT void ddsi_xqos_unalias (dds_qos_t *xqos);

 \
\
\
\
\
\
\
\
\

DDS_EXPORT void ddsi_xqos_fini (dds_qos_t *xqos);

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

DDS_EXPORT void ddsi_xqos_fini_mask (dds_qos_t *xqos, uint64_t mask);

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

DDS_EXPORT dds_return_t ddsi_xqos_valid (const struct ddsrt_log_cfg *logcfg, const dds_qos_t *xqos);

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

DDS_EXPORT void ddsi_xqos_mergein_missing (dds_qos_t *a, const dds_qos_t *b, uint64_t mask);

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

DDS_EXPORT uint64_t ddsi_xqos_delta (const dds_qos_t *a, const dds_qos_t *b, uint64_t mask);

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

DDS_EXPORT void ddsi_xqos_addtomsg (struct nn_xmsg *m, const dds_qos_t *xqos, uint64_t wanted);

 \
\
\
\
\
\

DDS_EXPORT void ddsi_xqos_log (uint32_t cat, const struct ddsrt_log_cfg *logcfg, const dds_qos_t *xqos);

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

DDS_EXPORT size_t ddsi_xqos_print (char * __restrict buf, size_t bufsize, const dds_qos_t *xqos);

 \
\
\
\
\
\
\
\
\

DDS_EXPORT bool ddsi_xqos_add_property_if_unset (dds_qos_t *xqos, bool propagate, const char *name, const char *value);

 \
\
\
\
\
\

DDS_EXPORT dds_qos_t *ddsi_xqos_dup (const dds_qos_t *src);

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

DDS_EXPORT bool ddsi_xqos_has_prop_prefix (const dds_qos_t *xqos, const char *nameprefix);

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

DDS_EXPORT bool ddsi_xqos_find_prop (const dds_qos_t *xqos, const char *name, const char **value);

#ifdef DDS_HAS_SECURITY
struct ddsi_config_omg_security;
DDS_EXPORT void ddsi_xqos_mergein_security_config (dds_qos_t *xqos, const struct ddsi_config_omg_security *cfg);
#endif

#if defined (__cplusplus)
}
#endif

#endif  

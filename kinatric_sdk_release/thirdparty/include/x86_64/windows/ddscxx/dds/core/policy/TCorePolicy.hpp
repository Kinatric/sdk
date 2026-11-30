#ifndef OMG_TDDS_CORE_POLICY_CORE_POLICY_HPP_
#define OMG_TDDS_CORE_POLICY_CORE_POLICY_HPP_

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


#include <dds/core/detail/conformance.hpp>
#include <dds/core/LengthUnlimited.hpp>
#include <dds/core/detail/Value.hpp>
#include <dds/core/policy/PolicyKind.hpp>

 
 
namespace dds
{
namespace core
{
namespace policy
{

 
 \
\

template <typename D>
class TUserData : public dds::core::Value<D>
{
public:
     \
\

    TUserData();

     \
\
\
\

    explicit TUserData(const dds::core::ByteSeq& sequence);

     \
\
\
\
\
\
\

    TUserData(const uint8_t* value_begin, const uint8_t* value_end);

     \
\
\
\

    TUserData(const TUserData& other);

     \
\
\
\
\
\

    TUserData& operator=(const TUserData& other) = default;

public:
     \
\
\
\

    TUserData& value(const dds::core::ByteSeq& sequence);

     \
\
\
\
\
\

    template <typename OCTET_ITER>
    TUserData& value(OCTET_ITER begin, OCTET_ITER end);

     \
\
\
\

    const dds::core::ByteSeq value() const;

     \
\
\
\

    const uint8_t* begin() const;

     \
\
\
\

    const uint8_t* end() const;
};

 

 \
\

template <typename D>
class TGroupData : public dds::core::Value<D>
{
public:
     \
\

    TGroupData();

     \
\
\
\

    explicit TGroupData(const dds::core::ByteSeq& sequence);

     \
\
\
\

    TGroupData(const TGroupData& other);

     \
\
\
\
\
\

    TGroupData& operator=(const TGroupData& other) = default;

     \
\
\
\
\
\
\

    TGroupData(const uint8_t* value_begin, const uint8_t* value_end);

public:
     \
\
\
\

    TGroupData& value(const dds::core::ByteSeq& sequence);

     \
\
\
\
\
\

    template <typename OCTET_ITER>
    TGroupData& value(OCTET_ITER begin, OCTET_ITER end);

     \
\
\
\

    const dds::core::ByteSeq value() const;

     \
\
\
\

    const uint8_t* begin() const;

     \
\
\
\

    const uint8_t* end() const;
};

 

 \
\

template <typename D>
class TTopicData : public dds::core::Value<D>
{
public:
     \
\

    TTopicData();

     \
\
\
\

    explicit TTopicData(const dds::core::ByteSeq& sequence);

     \
\
\
\

    TTopicData(const TTopicData& other);

     \
\
\
\
\
\
\

    TTopicData(const uint8_t* value_begin, const uint8_t* value_end);

     \
\
\
\
\
\

    TTopicData& operator=(const TTopicData& other) = default;

public:
     \
\
\
\

    TTopicData& value(const dds::core::ByteSeq& sequence);

     \
\
\
\
\
\

    template <typename OCTET_ITER>
    TTopicData& value(OCTET_ITER begin, OCTET_ITER end);

     \
\
\
\

    const dds::core::ByteSeq value() const;

     \
\
\
\

    const uint8_t* begin() const;

     \
\
\
\

    const uint8_t* end() const;
};


 

 \
\

template <typename D>
class TEntityFactory : public dds::core::Value<D>
{
public:
     \
\
\
\
\

    explicit TEntityFactory(bool autoenable_created_entities = true);

     \
\
\
\

    TEntityFactory(const TEntityFactory& other);

     \
\
\
\
\
\

    TEntityFactory& operator=(const TEntityFactory& other) = default;

public:
     \
\
\
\
\
\

    TEntityFactory& autoenable_created_entities(bool autoenable_created_entities);

     \
\
\
\
\

    bool autoenable_created_entities() const;

public:
     \
\
\

    static TEntityFactory AutoEnable();

     \
\
\

    static TEntityFactory ManuallyEnable();
};

 

 \
\

template <typename D>
class TTransportPriority : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TTransportPriority(int32_t priority = 0);

     \
\
\
\

    TTransportPriority(const TTransportPriority& other);

     \
\
\
\
\
\

    TTransportPriority& operator=(const TTransportPriority& other) = default;

public:
     \
\
\
\

    TTransportPriority& value(int32_t priority);

     \
\
\
\

    int32_t value() const;
};

 

 \
\

template <typename D>
class TLifespan : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TLifespan(const dds::core::Duration& duration = dds::core::Duration::infinite());

     \
\
\
\

    TLifespan(const TLifespan& other);

     \
\
\
\
\
\

    TLifespan& operator=(const TLifespan& other) = default;

public:
     \
\
\
\

    TLifespan& duration(const dds::core::Duration& duration);

     \
\
\
\

    const dds::core::Duration duration() const;
};

 

 \
\

template <typename D>
class TDeadline : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TDeadline(const dds::core::Duration& period = dds::core::Duration::infinite());

     \
\
\
\

    TDeadline(const TDeadline& other);

     \
\
\
\
\
\

    TDeadline& operator=(const TDeadline& other) = default;

public:
     \
\
\
\

    TDeadline& period(const dds::core::Duration& period);

     \
\
\
\

    const dds::core::Duration period() const;
};

 

 \
\

template <typename D>
class TLatencyBudget : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TLatencyBudget(const dds::core::Duration& duration = dds::core::Duration::zero());

     \
\
\
\

    TLatencyBudget(const TLatencyBudget& other);

     \
\
\
\
\
\

    TLatencyBudget& operator=(const TLatencyBudget& other) = default;

public:
     \
\
\
\

    TLatencyBudget& duration(const dds::core::Duration& duration);

     \
\
\
\

    const dds::core::Duration duration() const;
};

 

 \
\

template <typename D>
class TTimeBasedFilter : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TTimeBasedFilter(
        const dds::core::Duration& period = dds::core::Duration::zero());

     \
\
\
\

    TTimeBasedFilter(const TTimeBasedFilter& other);

     \
\
\
\
\
\

    TTimeBasedFilter& operator=(const TTimeBasedFilter& other) = default;

public:
     \
\
\
\

    TTimeBasedFilter& minimum_separation(const dds::core::Duration& period);

     \
\
\
\

    const dds::core::Duration minimum_separation() const;
};


 

 \
\

template <typename D>
class TPartition : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TPartition(const std::string& name = "");

     \
\
\
\

    explicit TPartition(const dds::core::StringSeq& names);

     \
\
\
\

    TPartition(const TPartition& other);

     \
\
\
\
\
\

    TPartition& operator=(const TPartition& other) = default;

public:
     \
\
\
\

    TPartition& name(const std::string& name);

     \
\
\
\

    TPartition& name(const dds::core::StringSeq& names);

     \
\
\
\

    const dds::core::StringSeq name() const;
};

 
#ifdef OMG_DDS_OWNERSHIP_SUPPORT

 \
\

template <typename D>
class TOwnership : public dds::core::Value<D>
{
public:
    #   if defined (__SUNPRO_CC) && defined(SHARED)
#       undef SHARED
    #   endif
     \
\
\
\

    explicit TOwnership(
        dds::core::policy::OwnershipKind::Type kind = dds::core::policy::OwnershipKind::SHARED);

     \
\
\
\

    TOwnership(const TOwnership& other);

     \
\
\
\
\
\

    TOwnership& operator=(const TOwnership& other) = default;

public:
     \
\
\
\
\
\

    TOwnership& kind(dds::core::policy::OwnershipKind::Type kind);

     \
\
\
\

    dds::core::policy::OwnershipKind::Type kind() const;

public:
     \
\

    static TOwnership Exclusive();

     \
\

    static TOwnership Shared();
};


 

 \
\

template <typename D>
class TOwnershipStrength : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TOwnershipStrength(int32_t strength = 0);

     \
\
\
\

    TOwnershipStrength(const TOwnershipStrength& other);

     \
\
\
\
\
\

    TOwnershipStrength& operator=(const TOwnershipStrength& other) = default;

public:
     \
\
\
\

    int32_t value() const;

     \
\
\
\

    TOwnershipStrength& value(int32_t strength);
};

#endif   
 

 \
\

template <typename D>
class TWriterDataLifecycle : public dds::core::Value<D>
{
public:
     \
\
\
\
\

    explicit TWriterDataLifecycle(bool autodispose_unregistered_instances = true);

     \
\
\
\

    TWriterDataLifecycle(const TWriterDataLifecycle& other);

     \
\
\
\
\
\

    TWriterDataLifecycle& operator=(const TWriterDataLifecycle& other) = default;

public:
     \
\
\
\

    bool autodispose_unregistered_instances() const;

     \
\
\
\
\

    TWriterDataLifecycle& autodispose_unregistered_instances(
        bool autodispose_unregistered_instances);

public:
     \
\
\

    static TWriterDataLifecycle AutoDisposeUnregisteredInstances();

     \
\
\

    static TWriterDataLifecycle ManuallyDisposeUnregisteredInstances();

};
 

template <typename D>
class TWriterBatching : public dds::core::Value<D>
{
public:
     \
\
\
\
\

    explicit TWriterBatching(bool batch_updates = false);

     \
\
\
\

    TWriterBatching(const TWriterBatching& other);

     \
\
\
\
\
\

    TWriterBatching& operator=(const TWriterBatching& other) = default;

public:
     \
\
\
\

    bool batch_updates() const;

     \
\
\
\

    TWriterBatching& batch_updates(
        bool batch_updates);

public:
     \
\
\

    static TWriterBatching BatchUpdates();

     \
\
\

    static TWriterBatching DoNotBatchUpdates();

};

 

 \
\

template <typename D>
class TReaderDataLifecycle : public dds::core::Value<D>
{
public:
     \
\
\
\
\

    TReaderDataLifecycle(
        const dds::core::Duration& autopurge_nowriter_samples_delay = dds::core::Duration::infinite(),
        const dds::core::Duration& autopurge_disposed_samples_delay = dds::core::Duration::infinite());

     \
\
\
\

    TReaderDataLifecycle(const TReaderDataLifecycle& other);

     \
\
\
\
\
\

    TReaderDataLifecycle& operator=(const TReaderDataLifecycle& other) = default;
public:
     \
\
\
\

    const dds::core::Duration autopurge_nowriter_samples_delay() const;

     \
\
\
\

    TReaderDataLifecycle& autopurge_nowriter_samples_delay(
        const dds::core::Duration& autopurge_nowriter_samples_delay);

     \
\
\
\

    const dds::core::Duration autopurge_disposed_samples_delay() const;

     \
\
\
\

    TReaderDataLifecycle& autopurge_disposed_samples_delay(
        const dds::core::Duration& autopurge_disposed_samples_delay);

public:
     \
\
\

    static TReaderDataLifecycle NoAutoPurgeDisposedSamples();

     \
\
\
\

    static TReaderDataLifecycle AutoPurgeDisposedSamples(
        const dds::core::Duration& autopurge_disposed_samples_delay);

};

 

 \
\

template <typename D>
class TDurability : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TDurability(
        dds::core::policy::DurabilityKind::Type kind = dds::core::policy::DurabilityKind::VOLATILE);

     \
\
\
\

    TDurability(const TDurability& other);

     \
\
\
\
\
\

    TDurability& operator=(const TDurability& other) = default;

public:
     \
\
\
\
\
\

    TDurability& kind(dds::core::policy::DurabilityKind::Type kind);

     \
\
\
\

    dds::core::policy::DurabilityKind::Type  kind() const;

public:
     \
\

    static TDurability Volatile();

     \
\

    static TDurability TransientLocal();

     \
\

    static TDurability Transient();

     \
\

    static TDurability Persistent();
};

 

 \
\

template <typename D>
class TPresentation : public dds::core::Value<D>
{
public:
     \
\
\
\
\
\

    TPresentation(
        dds::core::policy::PresentationAccessScopeKind::Type access_scope
        = dds::core::policy::PresentationAccessScopeKind::INSTANCE,
        bool coherent_access = false,
        bool ordered_access = false);

     \
\
\
\

    TPresentation(const TPresentation& other);

     \
\
\
\
\
\

    TPresentation& operator=(const TPresentation& other) = default;

public:
     \
\
\
\

    TPresentation& access_scope(dds::core::policy::PresentationAccessScopeKind::Type access_scope);

     \
\
\
\

    dds::core::policy::PresentationAccessScopeKind::Type access_scope() const;

     \
\
\
\

    TPresentation& coherent_access(bool coherent_access);

     \
\
\
\

    bool coherent_access() const;

     \
\
\
\

    TPresentation& ordered_access(bool ordered_access);

     \
\
\
\

    bool ordered_access() const;

public:
     \
\
\
\
\
\

    static TPresentation GroupAccessScope(bool coherent_access = false, bool ordered_access = false);

     \
\
\
\
\
\

    static TPresentation InstanceAccessScope(bool coherent_access = false, bool ordered_access = false);

     \
\
\
\
\
\

    static TPresentation TopicAccessScope(bool coherent_access = false, bool ordered_access = false);
};

 

 \
\

template <typename D>
class TReliability : public dds::core::Value<D>
{
public:
     \
\
\
\
\

    TReliability(
        dds::core::policy::ReliabilityKind::Type kind = dds::core::policy::ReliabilityKind::BEST_EFFORT,
        const dds::core::Duration& max_blocking_time = dds::core::Duration::from_millisecs(100));

     \
\
\
\

    TReliability(const TReliability& other);

     \
\
\
\
\
\

    TReliability& operator=(const TReliability& other) = default;

public:
     \
\
\
\

    TReliability& kind(dds::core::policy::ReliabilityKind::Type kind);

     \
\
\
\

    dds::core::policy::ReliabilityKind::Type kind() const;

     \
\
\
\

    TReliability& max_blocking_time(const dds::core::Duration& max_blocking_time);

     \
\
\
\

    const dds::core::Duration max_blocking_time() const;

public:
     \
\
\
\

    static TReliability Reliable(const dds::core::Duration& max_blocking_time = dds::core::Duration::from_millisecs(100));

     \
\

    static TReliability BestEffort(const dds::core::Duration& max_blocking_time = dds::core::Duration::from_millisecs(100));

};

 

 \
\

template <typename D>
class TDestinationOrder : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TDestinationOrder(
        dds::core::policy::DestinationOrderKind::Type kind
        = dds::core::policy::DestinationOrderKind::BY_RECEPTION_TIMESTAMP);

     \
\
\
\

    TDestinationOrder(const TDestinationOrder& other);

     \
\
\
\
\
\

    TDestinationOrder& operator=(const TDestinationOrder& other) = default;

public:
     \
\
\
\

    TDestinationOrder& kind(dds::core::policy::DestinationOrderKind::Type kind);

     \
\
\
\

    dds::core::policy::DestinationOrderKind::Type kind() const;

public:
     \
\

    static TDestinationOrder SourceTimestamp();

     \
\

    static TDestinationOrder ReceptionTimestamp();
};

 

 \
\

template <typename D>
class THistory : public dds::core::Value<D>
{
public:
     \
\
\
\
\

    THistory(dds::core::policy::HistoryKind::Type kind = dds::core::policy::HistoryKind::KEEP_LAST,
             int32_t depth = 1);

     \
\
\
\

    THistory(const THistory& other);

     \
\
\
\
\
\

    THistory& operator=(const THistory& other) = default;

public:
     \
\
\
\

    dds::core::policy::HistoryKind::Type kind() const;

     \
\
\
\

    THistory& kind(dds::core::policy::HistoryKind::Type kind);

     \
\
\
\

    int32_t depth() const;

     \
\
\
\
\
\

    THistory& depth(int32_t depth);

public:
     \
\

    static THistory KeepAll();

     \
\
\
\

    static THistory KeepLast(uint32_t depth);
};

 

 \
\

template <typename D>
class TResourceLimits : public dds::core::Value<D>
{
public:
     \
\
\
\
\
\

    TResourceLimits(int32_t max_samples = dds::core::LENGTH_UNLIMITED,
                    int32_t max_instances = dds::core::LENGTH_UNLIMITED,
                    int32_t max_samples_per_instance = dds::core::LENGTH_UNLIMITED);

     \
\
\
\

    TResourceLimits(const TResourceLimits& other);

     \
\
\
\
\
\

    TResourceLimits& operator=(const TResourceLimits& other) = default;

public:
     \
\
\
\

    TResourceLimits& max_samples(int32_t max_samples);

     \
\
\
\

    int32_t max_samples() const;

     \
\
\
\

    TResourceLimits& max_instances(int32_t max_instances);

     \
\
\
\

    int32_t max_instances() const;

     \
\
\
\

    TResourceLimits& max_samples_per_instance(int32_t max_samples_per_instance);

     \
\
\
\

    int32_t max_samples_per_instance() const;
};

 

 \
\

template <typename D>
class TLiveliness : public dds::core::Value<D>
{
public:
     \
\
\
\
\

    TLiveliness(
        dds::core::policy::LivelinessKind::Type kind = dds::core::policy::LivelinessKind::AUTOMATIC,
        const dds::core::Duration& lease_duration = dds::core::Duration::infinite());

     \
\
\
\

    TLiveliness(const TLiveliness& other);

     \
\
\
\
\
\

    TLiveliness& operator=(const TLiveliness& other) = default;

public:
     \
\
\
\

    TLiveliness& kind(dds::core::policy::LivelinessKind::Type kind);

     \
\
\
\

    dds::core::policy::LivelinessKind::Type kind() const;

     \
\
\
\

    TLiveliness& lease_duration(const dds::core::Duration& lease_duration);

     \
\
\
\

    const dds::core::Duration lease_duration() const;

public:
     \
\
\

    static TLiveliness Automatic(const dds::core::Duration& lease_duration = dds::core::Duration::infinite());

     \
\
\

    static TLiveliness ManualByParticipant(const dds::core::Duration& lease_duration = dds::core::Duration::infinite());

     \
\
\

    static TLiveliness ManualByTopic(const dds::core::Duration& lease_duration = dds::core::Duration::infinite());
};


 
#ifdef OMG_DDS_PERSISTENCE_SUPPORT

 \
\

template <typename D>
class TDurabilityService : public dds::core::Value<D>
{
public:
     \
\
\
\
\
\
\
\
\

    TDurabilityService(
        const dds::core::Duration& service_cleanup_delay = dds::core::Duration::zero(),
        dds::core::policy::HistoryKind::Type history_kind = dds::core::policy::HistoryKind::KEEP_LAST,
        int32_t history_depth = 1,
        int32_t max_samples = dds::core::LENGTH_UNLIMITED,
        int32_t max_instances = dds::core::LENGTH_UNLIMITED,
        int32_t max_samples_per_instance = dds::core::LENGTH_UNLIMITED);

     \
\
\
\

    TDurabilityService(const TDurabilityService& other);

     \
\
\
\

    TDurabilityService<D>& operator=(const TDurabilityService<D>& other) = default;

public:
     \
\
\
\

    TDurabilityService& service_cleanup_delay(const dds::core::Duration& service_cleanup_delay);

     \
\
\
\

    const dds::core::Duration service_cleanup_delay() const;

     \
\
\
\
\
\

    TDurabilityService& history_kind(dds::core::policy::HistoryKind::Type history_kind);

     \
\
\
\

    dds::core::policy::HistoryKind::Type history_kind() const;

     \
\
\
\

    TDurabilityService& history_depth(int32_t history_depth);

     \
\
\
\

    int32_t history_depth() const;

     \
\
\
\

    TDurabilityService& max_samples(int32_t max_samples);

     \
\
\
\

    int32_t max_samples() const;

     \
\
\
\

    TDurabilityService& max_instances(int32_t max_instances);

     \
\
\

    int32_t max_instances() const;

     \
\
\
\

    TDurabilityService& max_samples_per_instance(int32_t max_samples_per_instance);

     \
\
\
\

    int32_t max_samples_per_instance() const;
};

#endif   

 

 

#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT

 \
\

template <typename D>
class TDataRepresentation : public dds::core::Value<D>
{
public:
     \
\
\
\

    explicit TDataRepresentation(
        const dds::core::policy::DataRepresentationIdSeq &value = { });

     \
\
\
\

    TDataRepresentation(const TDataRepresentation& other);

     \
\
\
\
\
\

    TDataRepresentation& operator=(const TDataRepresentation& other) = default;

public:
     \
\
\
\
\
\

    TDataRepresentation& value(const dds::core::policy::DataRepresentationIdSeq &value);

     \
\
\
\

    const dds::core::policy::DataRepresentationIdSeq& value() const;
};

#endif   


 

#ifdef OMG_DDS_EXTENSIBLE_AND_DYNAMIC_TOPIC_TYPE_SUPPORT

 \
\

template <typename D>
class TTypeConsistencyEnforcement : public dds::core::Value<D>
{
public:
     \
\
\
\

    TTypeConsistencyEnforcement(const TTypeConsistencyEnforcement& other);

     \
\
\
\
\
\
\
\
\

    explicit TTypeConsistencyEnforcement(
        dds::core::policy::TypeConsistencyKind::Type kind = dds::core::policy::TypeConsistencyKind::DISALLOW_TYPE_COERCION,
        bool ignore_sequence_bounds = false,
        bool ignore_string_bounds = false,
        bool ignore_member_names = false,
        bool prevent_type_widening = true,
        bool force_type_validation = false);

     \
\
\
\

    TTypeConsistencyEnforcement& operator=(const TTypeConsistencyEnforcement& other) = default;

public:
     \
\
\
\
\
\

    TTypeConsistencyEnforcement& kind(dds::core::policy::TypeConsistencyKind::Type kind);

     \
\
\
\

    dds::core::policy::TypeConsistencyKind::Type  kind() const;

     \
\
\
\
\
\

    TTypeConsistencyEnforcement&  ignore_sequence_bounds(bool ignore_sequence_bounds);

     \
\
\
\

    bool ignore_sequence_bounds() const;

     \
\
\
\
\
\

    TTypeConsistencyEnforcement&  ignore_string_bounds(bool ignore_string_bounds);

     \
\
\
\

    bool ignore_string_bounds() const;

     \
\
\
\
\
\

    TTypeConsistencyEnforcement&  ignore_member_names(bool ignore_member_names);

     \
\
\
\

    bool ignore_member_names() const;

     \
\
\
\
\
\

    TTypeConsistencyEnforcement&  prevent_type_widening(bool prevent_type_widening);

     \
\
\
\

    bool prevent_type_widening() const;

     \
\
\
\
\
\

    TTypeConsistencyEnforcement&  force_type_validation(bool force_type_validation);

     \
\
\
\

    bool force_type_validation() const;
};

#endif   


 


}
}
}

#endif  

#ifndef OMG_DDS_CORE_POLICY_POLICYKIND_HPP_
#define OMG_DDS_CORE_POLICY_POLICYKIND_HPP_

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
#include <dds/core/SafeEnumeration.hpp>
#include <vector>
#include <cstdint>

namespace dds
{
namespace core
{
namespace policy
{

#if defined (__SUNPRO_CC) && defined(SHARED)
#   undef SHARED
#endif
struct OwnershipKind_def
{
    enum Type
    {
        SHARED    \
\
\

        #ifdef  OMG_DDS_OWNERSHIP_SUPPORT
        ,
        EXCLUSIVE  \
\
\

        #endif   
    };
};

typedef dds::core::safe_enum<OwnershipKind_def> OwnershipKind;

struct DataRepresentationId_def
{
    enum Type: std::int16_t
    {
      XCDR1 = 0,   
      XML = 1,     
      XCDR2 = 2    
    };
};

typedef dds::core::safe_enum<DataRepresentationId_def> DataRepresentationId;
typedef std::vector<DataRepresentationId> DataRepresentationIdSeq;

struct DurabilityKind_def
{
    enum Type
    {
        VOLATILE,        \
\
\
\
\
\

        TRANSIENT_LOCAL  \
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

        #ifdef  OMG_DDS_PERSISTENCE_SUPPORT
        ,
        TRANSIENT,       \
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

        PERSISTENT       \
\
\
\
\
\
\

        #endif   
    };
};
typedef dds::core::safe_enum<DurabilityKind_def> DurabilityKind;

struct PresentationAccessScopeKind_def
{
    enum Type
    {
        INSTANCE,  
        TOPIC      

        #ifdef  OMG_DDS_OBJECT_MODEL_SUPPORT
        ,
        GROUP      
        #endif   
    };
};
typedef dds::core::safe_enum<PresentationAccessScopeKind_def> PresentationAccessScopeKind;


struct ReliabilityKind_def
{
    enum Type
    {
        BEST_EFFORT,  \
\
\
\
\

        RELIABLE      \
\
\
\
\
\
\
\
\

    };
};
typedef dds::core::safe_enum<ReliabilityKind_def> ReliabilityKind;


struct DestinationOrderKind_def
{
    enum Type
    {
        BY_RECEPTION_TIMESTAMP,  \
\

        BY_SOURCE_TIMESTAMP      \
\

    };
};

typedef dds::core::safe_enum<DestinationOrderKind_def> DestinationOrderKind;

struct HistoryKind_def
{
    enum Type
    {
        KEEP_LAST,  \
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

        KEEP_ALL    \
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

    };
};

typedef dds::core::safe_enum<HistoryKind_def> HistoryKind;

struct LivelinessKind_def
{
    enum Type
    {
        AUTOMATIC,              \
\
\

        MANUAL_BY_PARTICIPANT,  \
\
\
\
\
\
\

        MANUAL_BY_TOPIC         \
\
\
\

    };
};
typedef dds::core::safe_enum<LivelinessKind_def> LivelinessKind;

struct TypeConsistencyKind_def
{
    enum Type
    {
        DISALLOW_TYPE_COERCION,
        ALLOW_TYPE_COERCION
    };
};

typedef dds::core::safe_enum<TypeConsistencyKind_def> TypeConsistencyKind;

}
}
}
#endif  

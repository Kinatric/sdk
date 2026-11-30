#ifndef OMG_DDS_XTYPE_
#define OMG_DDS_TYPE_OBJECT_HPP_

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


#include <bitset>
#include <dds/core/SafeEnumeration.hpp>
#include <dds/core/detail/conformance.hpp>



#if defined(OMG_DDS_X_TYPES_DYNANIC_TYPE_SUPPORT)


 

namespace dds
{
namespace core
{
namespace xtypes
{
struct TypeKind_def
{
    enum type
    {
        NO_TYPE           =  0,  
        PRIMITIVE_TYPE    = 0x4000,
        CONSTRUCTED_TYPE  = 0x8000,
        COLLECTION_TYPE   = 0x0200,
        AGGREGATION_TYPE  = 0x0100,
        ANNOTATION_TYPE   = 0x0080,

        BOOLEAN_TYPE     =  PRIMITIVE_TYPE | 0x0001,
        UINT_8_TYPE      =  PRIMITIVE_TYPE | 0x0002,
        INT_16_TYPE      =  PRIMITIVE_TYPE | 0x0003,
        UINT_16_TYPE     =  PRIMITIVE_TYPE | 0x0004,
        INT_32_TYPE      =  PRIMITIVE_TYPE | 0x0005,
        UINT_32_TYPE     =  PRIMITIVE_TYPE | 0x0006,
        INT_64_TYPE      =  PRIMITIVE_TYPE | 0x0007,
        UINT_64_TYPE     =  PRIMITIVE_TYPE | 0x0008,
        FLOAT_32_TYPE    =  PRIMITIVE_TYPE | 0x0009,
        FLOAT_64_TYPE    =  PRIMITIVE_TYPE | 0x000A,
        FLOAT_128_TYPE   =  PRIMITIVE_TYPE | 0x000B,
        CHAR_8_TYPE      =  PRIMITIVE_TYPE | 0x000C,
        CHAR_32_TYPE     =  PRIMITIVE_TYPE | 0x000D,

        ENUMERATION_TYPE = CONSTRUCTED_TYPE | 0x0001,
        BITSET_TYPE      = CONSTRUCTED_TYPE | 0x0002,
        ALIAS_TYPE       = CONSTRUCTED_TYPE | 0x0003,

        ARRAY_TYPE       = CONSTRUCTED_TYPE | COLLECTION_TYPE | 0x0004,
        SEQUENCE_TYPE    = CONSTRUCTED_TYPE | COLLECTION_TYPE | 0x0005,
        STRING_TYPE      = CONSTRUCTED_TYPE | COLLECTION_TYPE | 0x0006,
        MAP_TYPE         = CONSTRUCTED_TYPE | COLLECTION_TYPE | 0x0007,

        UNION_TYPE       = CONSTRUCTED_TYPE | AGGREGATION_TYPE | 0x0008,
        STRUCTURE_TYPE   = CONSTRUCTED_TYPE | AGGREGATION_TYPE | 0x0009,
        UNION_FWD_DECL_TYPE       = CONSTRUCTED_TYPE | AGGREGATION_TYPE | 0x000A,
        STRUCTURE_FWD_DECL_TYPE   = CONSTRUCTED_TYPE | AGGREGATION_TYPE | 0x000B
    };
};

typedef dds::core::safe_enum<TypeKind_def> TypeKind;
}
}
}

#endif   


#endif  

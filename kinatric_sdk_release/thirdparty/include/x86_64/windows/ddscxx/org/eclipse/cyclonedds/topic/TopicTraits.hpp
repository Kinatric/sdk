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


#ifndef CYCLONEDDS_TOPIC_TOPICTRAITS_HPP_
#define CYCLONEDDS_TOPIC_TOPICTRAITS_HPP_

#include "dds/ddsrt/heap.h"
#include "dds/ddsi/ddsi_serdata.h"
#include "org/eclipse/cyclonedds/core/cdr/cdr_enums.hpp"
#include "dds/features.hpp"

 
template <typename T, class S> class ddscxx_sertype;

namespace org
{
namespace eclipse
{
namespace cyclonedds
{

namespace core
{
namespace cdr
{
 
class basic_cdr_stream;
class xcdr_v1_stream;
class xcdr_v2_stream;
}
}

namespace topic
{

using core::cdr::extensibility;
using core::cdr::encoding_version;
using core::cdr::allowable_encodings_t;
using core::cdr::basic_cdr_stream;
using core::cdr::xcdr_v1_stream;
using core::cdr::xcdr_v2_stream;

template <class TOPIC> class TopicTraits
{
public:

     \
\
\
\
\
\
\

    static constexpr bool isKeyless()
    {
        return false;
    }

     \
\
\
\
\
\
\

    static constexpr const char *getTypeName()
    {
        return "";
    }

     \
\
\
\
\
\
\

    static ddsi_sertype *getSerType(allowable_encodings_t kinds = allowableEncodings())
    {
        if (kinds & allowableEncodings() & DDS_DATA_REPRESENTATION_FLAG_XCDR1)
            return static_cast<ddsi_sertype*>(new ddscxx_sertype<TOPIC,basic_cdr_stream>());
        else if (kinds & allowableEncodings() & DDS_DATA_REPRESENTATION_FLAG_XCDR2)
            return static_cast<ddsi_sertype*>(new ddscxx_sertype<TOPIC,xcdr_v2_stream>());
        else
            return nullptr;
    }

     \
\
\
\
\
\

    static constexpr size_t getSampleSize()
    {
        return sizeof(TOPIC);
    }

     \
\
\
\
\
\
\

    static constexpr bool isSelfContained()
    {
        return true;
    }

     \
\
\
\
\
\

    static constexpr allowable_encodings_t allowableEncodings()
    {
        return 0xFFFFFFFFu;
    }

     \
\
\
\
\
\
\

    static constexpr extensibility getExtensibility()
    {
        return extensibility::ext_final;
    }

#ifdef DDSCXX_HAS_TYPE_DISCOVERY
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

    static ddsi_typeid_t* getTypeId(const struct ddsi_sertype *, ddsi_typeid_kind_t kind)
    {
        auto ti = getTypeInfo(NULL);
        if (ti) {
            auto id = ddsi_typeinfo_typeid(ti, kind);
            ddsi_typeinfo_fini(ti);
            ddsrt_free(ti);
            return id;
        } else {
            return nullptr;
        }
    }

     \
\
\
\
\
\
\

    static ddsi_typemap_t* getTypeMap(const struct ddsi_sertype *)
    {
        ddsi_sertype_cdr_data_t cdr{type_map_blob_sz(), const_cast<uint8_t*>(type_map_blob())};
        return ddsi_typemap_deser(&cdr);
    }

     \
\
\
\
\
\
\

    static ddsi_typeinfo_t* getTypeInfo(const struct ddsi_sertype *)
    {
        ddsi_sertype_cdr_data_t cdr{type_info_blob_sz(), const_cast<uint8_t*>(type_info_blob())};
        return ddsi_typeinfo_deser(&cdr);
    }

     \
\
\
\
\
\

    static constexpr unsigned int type_map_blob_sz()
    {
        return static_cast<unsigned int>(-1);
    }

     \
\
\
\
\
\

    static constexpr unsigned int type_info_blob_sz()
    {
        return static_cast<unsigned int>(-1);
    }

     \
\
\
\
\
\

    static inline const uint8_t * type_map_blob()
    {
        return nullptr;
    }

     \
\
\
\
\
\

    static inline const uint8_t * type_info_blob()
    {
        return nullptr;
    }
#endif   

     \
\
\
\
\
\
\
\

    static struct ddsi_sertype* deriveSertype(const struct ddsi_sertype *, dds_data_representation_id_t data_representation, dds_type_consistency_enforcement_qospolicy_t)
    {
        struct ddsi_sertype *ptr = nullptr;
        switch (data_representation) {
          case DDS_DATA_REPRESENTATION_XCDR1:
              ptr = getSerType(DDS_DATA_REPRESENTATION_FLAG_XCDR1);
              break;
          case DDS_DATA_REPRESENTATION_XCDR2:
              ptr = getSerType(DDS_DATA_REPRESENTATION_FLAG_XCDR2);
              break;
        }
        if (ptr) {
            uint32_t refc = ddsrt_atomic_ld32 (&ptr->flags_refc);
            ddsrt_atomic_st32 (&ptr->flags_refc, refc & ~DDSI_SERTYPE_REFC_MASK);
        }
        return ptr;
    }
};

}
}
}
}

#endif  

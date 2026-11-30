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

#ifndef OMG_DDS_CORE_XTYPES_DETAIL_PRIMITIVE_TYPES_HPP_
#define OMG_DDS_CORE_XTYPES_DETAIL_PRIMITIVE_TYPES_HPP_

#include <dds/core/xtypes/TypeKind.hpp>

 
 
 
namespace dds {
  namespace core {
    namespace xtypes {
       
       
      template<>
      struct dynamic_type_traits<uint8_t> {
        static const TypeKind TYPE_ID = TypeKind::UINT_8_TYPE;
        static const  char* const NAME;  
      };

      template<>
      struct dynamic_type_traits<int16_t> {
        static const TypeKind TYPE_ID = TypeKind::INT_16_TYPE;
        static const  char* const NAME;  
      };


      template<>
      struct dynamic_type_traits<uint16_t> {
        static const TypeKind TYPE_ID = TypeKind::UINT_16_TYPE;
        static const  char* const NAME;  
      };

      template<>
      struct dynamic_type_traits<int32_t> {
        static const TypeKind TYPE_ID = TypeKind::INT_32_TYPE;
        static const  char* const NAME;  
      };

      template<>
      struct dynamic_type_traits<uint32_t> {
        static const TypeKind TYPE_ID = TypeKind::UINT_32_TYPE;
        static const  char* const NAME;  
      };

    }
  }
}


#endif  

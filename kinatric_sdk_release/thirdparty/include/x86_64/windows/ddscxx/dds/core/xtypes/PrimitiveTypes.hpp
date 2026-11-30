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

#ifndef OMG_DDS_CORE_XTYPES_PRIMITIVE_TYPES_HPP_
#define OMG_DDS_CORE_XTYPES_PRIMITIVE_TYPES_HPP_

#include <dds/core/xtypes/DynamicType.hpp>
#include <dds/core/xtypes/TypeKind.hpp>

namespace dds
{
namespace core
{
namespace xtypes
{
template <typename T>
class TPrimitiveType;

template <typename T>
struct dynamic_type_traits
{
    static const TypeKind TYPE_ID = TypeKind::NO_TYPE;
    static const std::string NAME;
};

 \
\
\
\
\

template <typename T>
TPrimitiveType<T> PrimitiveType();
}
}
}

template <typename T>
class dds::core::xtypes::TPrimitiveType : public dds::core::xtypes::DynamicType
{
public:
    TPrimitiveType() : DynamicType(dynamic_type_traits<T>::TYPE_ID, dynamic_type_traits<T>::NAME) { }
};

template <typename T>
dds::core::xtypes::TPrimitiveType<T>
dds::core::xtypes::PrimitiveType()
{
    static dds::core::xtypes::TPrimitiveType<T> t();
    return t;
}

 
 
#include <dds/core/xtypes/detail/PrimitiveTypes.hpp>

#endif  

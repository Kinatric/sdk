#ifndef OMG_DDS_CORE_XTYPES_T_DYNAMIC_TYPE_HPP_
#define OMG_DDS_CORE_XTYPES_T_DYNAMIC_TYPE_HPP_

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


#include <string>
#include <vector>
#include <dds/core/conformance.hpp>
#include <dds/core/Reference.hpp>
#include <dds/core/xtypes/Annotations.hpp>

#if defined (OMG_DDS_X_TYPES_DYNANIC_TYPE_SUPPORT)

namespace dds
{
namespace core
{
namespace xtypes
{
template <typename DELEGATE>
class TDynamicType;

template <typename T>
bool isPrimitiveType(const TDynamicType<T>& t);

template <typename T>
bool isConstructedType(const TDynamicType<T>& t);

template <typename T>
bool isCollectionType(const TDynamicType<T>& t);

template <typename T>
bool isAggregationType(const TDynamicType<T>& t);
}
}
}


 \
\

template <typename DELEGATE>
class dds::core::xtypes::TDynamicType : public dds::core::Reference<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE(TDynamicType, dds::core::Reference, DELEGATE)

protected:
    TDynamicType(const std::string& name, TypeKind kind);
    TDynamicType(const std::string& name, TypeKind kind, const Annotation& annotation);
    TDynamicType(const std::string& name, TypeKind kind, const std::vector<Annotation>& annotations);
    template <typename FWI>
    TDynamicType(const std::string& name, TypeKind kind, const FWI& annotation_begin, const FWI& annotation_end);
    TDynamicType(const DyamicType& other);
    ~TDynamicType();
public:
     \
\

    TypeKind kind() const;

     \
\

    const std::string& name() const;

    const std::vector<Annotation>& annotations() const;

public:
    bool operator == (const DynamicType& that) const;

};


#endif   


#endif  

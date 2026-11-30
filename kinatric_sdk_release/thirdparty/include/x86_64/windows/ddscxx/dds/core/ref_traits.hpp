#ifndef OMG_DDS_CORE_REF_TRAITS_H_
#define OMG_DDS_CORE_REF_TRAITS_H_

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



namespace  dds
{
namespace core
{

 \
\
\


template <typename T1, typename T2>
struct is_base_of;

template <typename T1, typename T2>
struct is_same;

template <typename T>
struct smart_ptr_traits;

template <typename TO, typename FROM>
TO  polymorphic_cast(FROM& from);

 

}
}  


 
 
#include <dds/core/detail/ref_traits.hpp>

#endif  

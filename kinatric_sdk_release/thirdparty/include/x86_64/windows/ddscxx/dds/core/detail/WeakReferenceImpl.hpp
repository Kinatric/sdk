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

#ifndef CYCLONEDDS_DDS_CORE_WEAK_REFERENCE_IMPL_HPP_
#define CYCLONEDDS_DDS_CORE_WEAK_REFERENCE_IMPL_HPP_

 \
\


 \
\

#include <dds/core/detail/ReferenceImpl.hpp>
#include <dds/core/WeakReference.hpp>


 
namespace dds
{
namespace core
{

template <typename T>
WeakReference<T>::WeakReference() { }

template <typename T>
WeakReference<T>::WeakReference(const T& t)
{
    if (!t.is_nil()) {
        impl_ = t.delegate();
    }
}

template <typename T>
bool WeakReference<T>::expired()
{
    return impl_.expired();
}

template <typename T>
T WeakReference<T>::lock()
{
    return T(impl_.lock());
}
}
}
 

#endif  

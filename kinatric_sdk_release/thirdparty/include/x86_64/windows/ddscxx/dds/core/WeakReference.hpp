#ifndef OMG_DDS_CORE_WEAK_REFERENCE_HPP_
#define OMG_DDS_CORE_WEAK_REFERENCE_HPP_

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


#include <dds/core/Reference.hpp>

namespace dds
{
namespace core
{
template <typename T>
class WeakReference;
}
}
 \
\
\
\
\
\
\

template <typename T>
class dds::core::WeakReference
{
public:
    typedef T ReferenceType;

public:
     \
\

    WeakReference();

     \
\
\
\

    WeakReference(const T& t);

     \
\
\
\

    bool expired();

     \
\
\
\
\
\

    T lock();

private:
    typename T::DELEGATE_WEAK_REF_T impl_;
};

#endif  

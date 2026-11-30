#ifndef OMG_DDS_SUB_TSAMPLEREF_HPP_
#define OMG_DDS_SUB_TSAMPLEREF_HPP_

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


#include <dds/core/Value.hpp>
#include <dds/sub/SampleInfo.hpp>

namespace dds
{
namespace sub
{
template <typename T, template <typename Q> class DELEGATE>
class SampleRef;
}
}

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

template <typename T, template <typename Q> class DELEGATE>
class dds::sub::SampleRef : public dds::core::Value< DELEGATE<T> >
{
public:
     \
\

    typedef T DataType;

public:
     \
\

    SampleRef();

     \
\
\
\
\

    SampleRef(const T& data, const SampleInfo& info);

     \
\
\
\

    SampleRef(const SampleRef& other);

     \
\
\
\

    const DataType& data() const;

     \
\
\
\

    const SampleInfo& info() const;
};

#endif  

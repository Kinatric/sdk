#ifndef OMG_DDS_SUB_TSAMPLE_HPP_
#define OMG_DDS_SUB_TSAMPLE_HPP_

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
class Sample;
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
class dds::sub::Sample : public dds::core::Value< DELEGATE<T> >
{
public:
     \
\

    typedef T DataType;

public:
     \
\

    Sample();

     \
\
\
\
\

    Sample(const T& data, const SampleInfo& info);

     \
\
\
\

    Sample(const Sample& other);

     \
\
\
\

    const DataType& data() const;

     \
\
\
\

    void data(const DataType& data);

     \
\
\
\

    const SampleInfo& info() const;

     \
\
\
\

    void info(const SampleInfo& info);
};

#endif  

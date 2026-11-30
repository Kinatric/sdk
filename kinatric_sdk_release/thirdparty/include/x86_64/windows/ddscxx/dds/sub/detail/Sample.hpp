#ifndef OMG_DDS_PUB_DETAIL_SAMPLE_HPP_
#define OMG_DDS_PUB_DETAIL_SAMPLE_HPP_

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



namespace dds
{
namespace sub
{
namespace detail
{
template <typename T>
class Sample;
}}}

#include <dds/sub/SampleInfo.hpp>
 

namespace dds
{
namespace sub
{
namespace detail
{
template <typename T>
class Sample
{
public:
    Sample() { }

    Sample(const T& d, const dds::sub::SampleInfo& i)
    {
        this->data_ = d;
        this->info_ = i;
    }

    Sample(const Sample& other)
    {
        copy(other);
    }

    Sample& operator=(const Sample& other)
    {
        return copy(other);
    }

    Sample& copy(const Sample& other)
    {
        this->data_ = other.data_;
        this->info_ = other.info_;

        return *this;
    }

public:
    const T& data() const
    {
        return data_;
    }

    T& data()
    {
        return data_;
    }

    void data(const T& d)
    {
        data_ = d;
    }

    const dds::sub::SampleInfo& info() const
    {
        return info_;
    }

    dds::sub::SampleInfo& info()
    {
        return info_;
    }

    void info(const dds::sub::SampleInfo& i)
    {
        info_ = i;
    }

    bool operator ==(const Sample& other) const
    {
        (void)other;
        return false;
    }

    T* data_ptr()
    {
        return &this->data_;
    }

private:
    T data_;
    dds::sub::SampleInfo info_;
};

}
}
}

#endif  

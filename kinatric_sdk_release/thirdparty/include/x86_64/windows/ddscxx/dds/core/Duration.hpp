#ifndef OMG_DDS_CORE_DURATION_HPP_
#define OMG_DDS_CORE_DURATION_HPP_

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


#include <dds/core/types.hpp>

namespace dds
{
namespace core
{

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

class OMG_DDS_API Duration
{
public:
     \
\

    static const Duration zero();        

     \
\

    static const Duration infinite();    

public:
     \
\

    Duration();

     \
\
\
\
\

    explicit Duration(int32_t sec, uint32_t nanosec = 0);
#if __cplusplus >= 199711L
     
    explicit Duration(int64_t sec, uint32_t nanosec = 0);
#endif

public:
     \
\
\

    static const Duration from_microsecs(int64_t microseconds);

     \
\
\

    static const Duration from_millisecs(int64_t milliseconds);

     \
\
\

    static const Duration from_secs(double seconds);

public:
     \
\
\

    int64_t sec() const;
     \
\
\

    void sec(int64_t s);

     \
\
\

    uint32_t nanosec() const;
     \
\
\

    void nanosec(uint32_t ns);

public:
     \
\
\
\
\
\
\
\
\

    int compare(const Duration& that) const;

     \
\
\
\
\

    bool operator >(const Duration& that) const;

     \
\
\
\

    bool operator >=(const Duration& that) const;

     \
\
\
\
\

    bool operator !=(const Duration& that) const;

     \
\
\
\
\

    bool operator ==(const Duration& that) const;

     \
\
\
\
\

    bool operator <=(const Duration& that) const;

     \
\
\
\
\

    bool operator <(const Duration& that) const;

public:
     \
\
\
\
\

    Duration& operator+=(const Duration& a_ti);

     \
\
\
\
\

    Duration& operator-=(const Duration& a_ti);

     \
\
\
\
\

    Duration& operator*=(uint64_t factor);

     \
\
\
\
\

    const Duration operator +(const Duration& other) const;

     \
\
\
\
\

    const Duration operator -(const Duration& other) const;
public:
     \
\
\
\

    int64_t to_millisecs() const;

     \
\
\
\

    int64_t to_microsecs() const;

     \
\
\
\

    double to_secs() const;

private:
    int32_t sec_;
    uint32_t nsec_;
};

 \
\
\
\
\
\
\

const Duration OMG_DDS_API operator *(uint64_t lhs,
                                      const Duration& rhs);

 \
\
\
\
\
\
\

const Duration OMG_DDS_API operator *(const Duration& lhs,
                                      uint64_t rhs);

 \
\
\
\
\

const Duration OMG_DDS_API operator /(const Duration& lhs,
                                      uint64_t rhs);

}
}  
#endif  

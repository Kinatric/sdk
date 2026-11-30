#ifndef OMG_TDDS_CORE_INSTANCE_HANDLE_HPP_
#define OMG_TDDS_CORE_INSTANCE_HANDLE_HPP_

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
#include <dds/core/Value.hpp>


namespace dds
{
namespace core
{
template <typename DELEGATE>
class TInstanceHandle;
}
}

 \
\
\

template <typename DELEGATE>
class dds::core::TInstanceHandle : public dds::core::Value<DELEGATE>
{
public:
     \
\

    TInstanceHandle();

     \
\
\
\

    TInstanceHandle(const dds::core::null_type& nullHandle);

     \
\
\
\

    TInstanceHandle(const TInstanceHandle& other);

     \
\
\
\

    TInstanceHandle(TInstanceHandle&& other);

     
    ~TInstanceHandle() = default;
     

     \
\
\
\
\

    template <typename ARG0>
    TInstanceHandle(const ARG0& arg0);
     

public:
     \
\
\
\

    TInstanceHandle& operator=(const TInstanceHandle& that);

     \
\
\
\

    TInstanceHandle& operator=(TInstanceHandle&& that);

     \
\
\
\
\

    bool operator==(const TInstanceHandle& that) const;

     \
\
\
\
\

    bool operator<(const TInstanceHandle& that) const;

     \
\
\
\
\

    bool operator>(const TInstanceHandle& that) const;

public:
     \
\
\
\

    static const TInstanceHandle nil();

     \
\
\
\

    bool is_nil() const;
};


#endif  

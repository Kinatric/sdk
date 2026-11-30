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

#ifndef OMG_DDS_SUB_TRANK_HPP_
#define OMG_DDS_SUB_TRANK_HPP_

#include <dds/core/Value.hpp>

namespace dds
{
namespace sub
{
template <typename DELEGATE>
class TRank;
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
\
\
\

template <typename DELEGATE>
class dds::sub::TRank : public dds::core::Value<DELEGATE>
{
public:
     \
\
\
\
\

    TRank();

     \
\
\
\

    TRank(int32_t sample_rank, int32_t generation_rank, int32_t absolute_generation_rank);
     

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

    int32_t absolute_generation() const;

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

    inline int32_t generation() const;

     \
\
\
\
\
\
\

    inline int32_t sample() const;
};

#endif  

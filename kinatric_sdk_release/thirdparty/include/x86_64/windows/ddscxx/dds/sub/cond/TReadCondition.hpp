#ifndef OMG_DDS_SUB_TCOND_READ_CONDITION_HPP_
#define OMG_DDS_SUB_TCOND_READ_CONDITION_HPP_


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


#include <dds/core/cond/TCondition.hpp>
#include <dds/sub/DataReader.hpp>
#include <dds/sub/AnyDataReader.hpp>

namespace dds
{
namespace sub
{
namespace cond
{
template <typename DELEGATE>
class TReadCondition;
}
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

template <typename DELEGATE>
class dds::sub::cond::TReadCondition : public dds::core::cond::TCondition<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TReadCondition, dds::core::cond::TCondition, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TReadCondition)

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

    TReadCondition(const dds::sub::AnyDataReader& dr, const dds::sub::status::DataState& status);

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

    template <typename FUN>
    TReadCondition(const dds::sub::AnyDataReader& dr, const dds::sub::status::DataState& status, FUN functor);

public:
     \
\
\
\
\
\
\
\

    const dds::sub::status::DataState state_filter() const;

     \
\
\
\
\
\
\

    const dds::sub::AnyDataReader& data_reader() const;

};


#endif  

#ifndef OMG_DDS_SUB_TQUERY_CONDITION_HPP_
#define OMG_DDS_SUB_TQUERY_CONDITION_HPP_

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


#include <dds/core/detail/conformance.hpp>
#include <dds/sub/cond/detail/QueryCondition.hpp>
#include <dds/sub/cond/TReadCondition.hpp>


#ifdef OMG_DDS_CONTENT_SUBSCRIPTION_SUPPORT

namespace dds
{
namespace sub
{
namespace cond
{
template <typename DELEGATE>
class TQueryCondition;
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

template <typename DELEGATE>
class dds::sub::cond::TQueryCondition :
    public dds::sub::cond::TReadCondition<DELEGATE>,
    public dds::sub::TQuery<DELEGATE>
{
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TQueryCondition, dds::sub::cond::TReadCondition, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TQueryCondition)

public:
     
     \
\

    typedef typename DELEGATE::iterator iterator;

     \
\

    typedef typename DELEGATE::const_iterator const_iterator;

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

    TQueryCondition(const dds::sub::Query& query,
                    const dds::sub::status::DataState& status);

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

    template <typename FUN>
    TQueryCondition(const dds::sub::Query& query,
                    const dds::sub::status::DataState& status, FUN functor);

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

    TQueryCondition(const dds::sub::AnyDataReader& dr,
                    const std::string& expression,
                    const std::vector<std::string>& params,
                    const dds::sub::status::DataState& status);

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

    TQueryCondition(const dds::sub::AnyDataReader& dr,
                    const dds::sub::status::DataState& status);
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

    template <typename FUN>
    TQueryCondition(const dds::sub::AnyDataReader& dr,
                    const std::string& expression,
                    const std::vector<std::string>& params,
                    const dds::sub::status::DataState& status,
                    FUN functor);

public:
     \
\
\
\
\

    void expression(const std::string& expr);

     \
\
\
\
\
\
\

    const std::string& expression();

     \
\
\
\
\
\
\
\

    const_iterator begin() const;

     \
\
\
\
\
\
\
\

    const_iterator end() const;

     \
\
\
\
\
\
\
\

    iterator begin();

     \
\
\
\
\
\
\
\

    iterator end();

     \
\
\
\
\
\
\
\

    template<typename FWIterator>
    void parameters(const FWIterator& begin, const FWIterator end);

     \
\
\
\
\
\
\

    void add_parameter(const std::string& param);

     \
\
\
\
\
\
\

    uint32_t parameters_length() const;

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

    const dds::sub::AnyDataReader& data_reader() const;
};

#endif   

#endif  

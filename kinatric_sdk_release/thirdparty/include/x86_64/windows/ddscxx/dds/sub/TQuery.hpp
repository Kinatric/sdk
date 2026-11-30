#ifndef DDS_CORE_TQUERY_HPP_
#define DDS_CORE_TQUERY_HPP_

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
#include <dds/core/Reference.hpp>
#include <dds/sub/AnyDataReader.hpp>

namespace dds
{
namespace sub
{
template <typename DELEGATE>
class TQuery;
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

template <typename DELEGATE>
class dds::sub::TQuery: public virtual dds::core::Reference<DELEGATE> {
public:
    OMG_DDS_REF_TYPE_PROTECTED_DC(TQuery, dds::core::Reference, DELEGATE)
    OMG_DDS_IMPLICIT_REF_BASE(TQuery)
    OMG_DDS_COMPLETE_RULE_OF_FIVE_VIRTUAL_EXPLICIT(TQuery)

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

  TQuery(const dds::sub::AnyDataReader& dr, const std::string& expression);

   \
\
\
\
\
\
\
\

  template<typename FWIterator>
  TQuery(const dds::sub::AnyDataReader& dr, const std::string& expression,
         const FWIterator& params_begin, const FWIterator& params_end);

   \
\
\
\
\
\
\

  TQuery(const dds::sub::AnyDataReader& dr, const std::string& expression,
         const std::vector<std::string>& params);

   \
\
\
\
\

  const std::string& expression() const;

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

  const AnyDataReader& data_reader() const;
};

#endif  

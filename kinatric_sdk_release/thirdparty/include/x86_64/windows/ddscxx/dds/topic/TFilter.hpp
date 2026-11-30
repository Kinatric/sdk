#ifndef DDS_TOPIC_TFILTER__HPP_
#define DDS_TOPIC_TFILTER__HPP_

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
namespace topic
{
template <typename D>
class TFilter;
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

template <typename D>
class dds::topic::TFilter: public dds::core::Value<D>
{
public:
     \
\

    typedef typename D::iterator iterator;

     \
\

    typedef typename D::const_iterator const_iterator;

public:
     \
\
\
\
\

    TFilter(const std::string& query_expression);

     \
\
\
\
\
\
\

    template <typename FWIterator>
    TFilter(const std::string& query_expression, const FWIterator& params_begin,
            const FWIterator& params_end);

     \
\
\
\
\
\

    TFilter(const std::string& query_expression,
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

    template <typename FWIterator>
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
};

#endif  

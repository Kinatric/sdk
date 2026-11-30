 \
\
\
\
\
\
\
\
\
\



 \
\


#ifndef CYCLONEDDS_SUB_COND_QUERYCONDITION_DELEGATE_HPP_
#define CYCLONEDDS_SUB_COND_QUERYCONDITION_DELEGATE_HPP_

#include <org/eclipse/cyclonedds/sub/cond/ReadConditionDelegate.hpp>

namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace sub
{
namespace cond
{

class OMG_DDS_API QueryConditionDelegate :
    public org::eclipse::cyclonedds::sub::cond::ReadConditionDelegate
{
public:

    typedef QueryDelegate::iterator iterator;
    typedef QueryDelegate::const_iterator const_iterator;

public:
    QueryConditionDelegate(
            const dds::sub::AnyDataReader& dr,
            const std::string& query_expression,
            const dds::sub::status::DataState& state_filter);

    QueryConditionDelegate(
            const dds::sub::AnyDataReader& dr,
            const std::string& expression,
            const std::vector<std::string>& params,
            const dds::sub::status::DataState& data_state);

    QueryConditionDelegate(
            const dds::sub::AnyDataReader& dr,
            const dds::sub::status::DataState& data_state);

    ~QueryConditionDelegate();

    typedef bool (*Filter_fn) (const void * sample);

    void set_filter(Filter_fn filter);

    Filter_fn get_filter();

    void init(ObjectDelegate::weak_ref_type weak_ref);
protected:
    Filter_fn cpp_filter;

    static bool trans_filter(const void *csample, const void *ctx);
};

}
}
}
}
}

#endif  

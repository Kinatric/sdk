#ifndef OMG_DDS_TOPIC_DETAIL_MULTI_TOPIC_HPP_
#define OMG_DDS_TOPIC_DETAIL_MULTI_TOPIC_HPP_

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


#include <string>
#include <vector>

#include <dds/core/types.hpp>
#include <dds/domain/DomainParticipant.hpp>
#include <dds/topic/detail/TopicDescription.hpp>
#include <dds/core/Query.hpp>

#ifdef OMG_DDS_MULTI_TOPIC_SUPPORT

namespace dds { namespace topic { namespace detail {


template <typename T>
class MultiTopic  : public org::eclipse::cyclonedds::topic::TopicDescriptionDelegate
{
public:
    MultiTopic(
        const dds::domain::DomainParticipant& dp,
        const std::string& name,
        const std::string expression,
        const FWDIterator& params_begin,
        const FWDIterator& params_end)
        : ::dds::core::Reference< DELEGATE<T> >(
                new dds::topic::detail::MultiTopic<T>(dp, name, expression, params_begin, params_end))
    {
         
        dds::topic::detail::TopicDescription<T>::myTypeName = org::eclipse::cyclonedds::topic::TopicTraits<T>::getTypeName();

         
    }

    virtual ~MultiTopic()
    {
         
    }

private:
#if 0
    void validate_filter()
    {
        q_expr expr = NULL;
        uint32_t length;
        c_value *params;

        length = myFilter.parameters_length();
        if (length < 100) {
            expr = q_parse(myFilter.expression().c_str());
            if (!expr ) {
                ISOCPP_THROW_EXCEPTION(ISOCPP_INVALID_ARGUMENT_ERROR,
                        "filter_expression '%s' is invalid", myFilter.expression().c_str());
            }
        } else {
            ISOCPP_THROW_EXCEPTION(ISOCPP_INVALID_ARGUMENT_ERROR,
                    "Invalid number of filter_parameters '%d', maximum is 99", length);
        }

        params = reader_parameters();
         
        if (!u_topicMultiExprValidate(dp.delegate()->get_user_handle(), myFilter.expression().c_str(), params)) {
            ISOCPP_THROW_EXCEPTION(ISOCPP_INVALID_ARGUMENT_ERROR,
                    "filter_expression '%s' is invalid.", myFilter.expression().c_str());
        }
        q_dispose(expr);
        os_free(params);
    }
#endif
public:
    std::string reader_expression() const
    {
        return myFilter.expression();
    }
#if 0
    c_value *reader_parameters() const
    {
        c_value *params = NULL;
        uint32_t n, length;
        org::eclipse::cyclonedds::topic::FilterDelegate::const_iterator paramIterator;

        length = myFilter.parameters_length();
        params = (c_value *)os_malloc(length * sizeof(struct c_value));
        for (n = 0, paramIterator = myFilter.begin(); n < length; n++, paramIterator++) {
            params[n] = c_stringValue(const_cast<char *>(paramIterator->c_str()));
        }
        return params;
    }
#endif
    const std::string expression() const
    {
        return myFilter.expression();
    }

    template <typename FWIterator>
    void expression_parameters(const FWIterator& params_begin, const FWIterator& params_end)
    {
        myFilter.parameters(begin, end);
        validate_filter();
    }

    const dds::core::StringSeq expression_parameters() const
    {
        return dds::core::StringSeq(myFilter.begin(), myFilter.end());
    }

private:
    dds::topic::Filter myFilter;
};

}
}
}
#endif  

#endif  

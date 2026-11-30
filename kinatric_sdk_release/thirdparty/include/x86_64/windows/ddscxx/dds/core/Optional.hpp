#ifndef OMG_DDS_CORE_OPTIONAL_HPP_
#define OMG_DDS_CORE_OPTIONAL_HPP_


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

template <typename T, template <typename Q> class DELEGATE>
class optional : public dds::core::Value< DELEGATE<T> >
{
public:
    optional(const T& t);

public:
     \
\

    bool is_set() const;

     \
\

    void reset();

     \
\

    const T& get() const;

     \
\

    T& get();
};

}
}
#endif  

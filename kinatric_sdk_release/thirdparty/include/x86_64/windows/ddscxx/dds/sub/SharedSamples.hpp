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

#ifndef OMG_DDS_SUB_SHARED_SAMPLES_HPP_
#define OMG_DDS_SUB_SHARED_SAMPLES_HPP_


#include <dds/core/Reference.hpp>
#include <dds/sub/Sample.hpp>
#include <dds/sub/LoanedSamples.hpp>
#include <dds/sub/detail/SharedSamples.hpp>

 
namespace dds
{
namespace sub
{
template <typename T,
          template <typename Q> class DELEGATE = detail::SharedSamples>
class SharedSamples;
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

template <typename T, template <typename Q> class DELEGATE>
class dds::sub::SharedSamples
{
public:
    typedef T                     DataType;
    typedef typename DELEGATE<T>::const_iterator        const_iterator;

    typedef typename dds::core::smart_ptr_traits< DELEGATE<T> >::ref_type DELEGATE_REF_T;

public:
     \
\

    SharedSamples();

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

    SharedSamples(dds::sub::LoanedSamples<T> ls);

     \
\

    SharedSamples(const SharedSamples& other);

    ~SharedSamples();


public:
     \
\
\
\

    const_iterator begin() const;

     \
\
\
\

    const_iterator  end() const;

     \
\
\
\

    const DELEGATE_REF_T& delegate() const;

     \
\
\
\

    DELEGATE_REF_T& delegate();

     \
\
\
\

    uint32_t length() const;

private:
    DELEGATE_REF_T delegate_;
};

#include <dds/sub/detail/SharedSamplesImpl.hpp>

#endif  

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

#ifndef OMG_DDS_SUB_TLOANED_SAMPLES_HPP_
#define OMG_DDS_SUB_TLOANED_SAMPLES_HPP_

#include <dds/core/ref_traits.hpp>
#include <dds/sub/SampleRef.hpp>

#include <dds/sub/detail/LoanedSamples.hpp>

 
namespace dds
{
namespace sub
{
template <typename T,
          template <typename Q> class DELEGATE = dds::sub::detail::LoanedSamples>
class LoanedSamples;

 
 
template <typename T> typename T::const_iterator cbegin(const T& t);
template <typename T> typename T::const_iterator cend(const T& t);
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
\
\
\
\
\
\
\
\

template <typename T, template <typename Q> class DELEGATE>
class dds::sub::LoanedSamples
{
public:
     \
\

    typedef T DataType;

     \
\

    typedef typename DELEGATE<T>::const_iterator const_iterator;

     
    typedef typename dds::core::smart_ptr_traits< DELEGATE<T> >::ref_type DELEGATE_REF_T;
     

public:
     \
\

    LoanedSamples();

     \
\
\

    ~LoanedSamples();

     \
\
\
\
\

    LoanedSamples(const LoanedSamples& other);

     \
\
\
\
\

    LoanedSamples(LoanedSamples&& other);

     \
\
\
\
\

    LoanedSamples& operator=(const LoanedSamples& other) = default;

     \
\
\
\
\

    LoanedSamples& operator=(LoanedSamples&& other) = default;


public:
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

    const_iterator end() const;

     \
\
\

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

namespace dds
{
namespace sub
{
 \
\
\
\

template <typename T, template <typename Q> class D>
LoanedSamples<T, D >
move(LoanedSamples<T, D >& a);
}
}

#include <dds/sub/detail/LoanedSamplesImpl.hpp>

#endif  

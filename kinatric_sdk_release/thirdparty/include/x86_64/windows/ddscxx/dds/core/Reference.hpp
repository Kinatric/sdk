#ifndef OMG_DDS_CORE_REFERENCE_HPP_
#define OMG_DDS_CORE_REFERENCE_HPP_

 \
\
\
\
\
\
\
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
#include <dds/core/refmacros.hpp>
#include <dds/core/Exception.hpp>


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
\
\
\
\
\
\
\
\
\
\
\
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
class Reference
{
public:
    DECLARE_TYPE_TRAITS(DELEGATE)

     \
\

    explicit Reference(dds::core::null_type&);

public:
     \
\
\
\

    explicit Reference(const Reference& ref);

     \
\
\
\

    explicit Reference(Reference&& ref);

     \
\
\
\

    template <typename D>
    explicit Reference(const Reference<D>& ref);

     \
\
\
\
\
\
\
\
\

    explicit Reference(DELEGATE_T* p);
    explicit Reference(const DELEGATE_REF_T& p);
     

public:
     \
\
\
\
\
\
\

    ~Reference();

public:
     \
\
\
\
\

    operator DELEGATE_REF_T() const;
     

     \
\
\
\
\
\
\
\

    template <typename R>
    bool operator==(const R& ref) const;

     \
\
\
\
\
\
\
\
\

    template <typename R>
    bool operator!=(const R& ref) const;

     \
\
\
\
\
\
\

    template <typename D>
    Reference& operator=(const Reference<D>& that);

     
    template <typename R>
    Reference& operator=(const R& rhs);

     
    Reference& operator=(const Reference& other) = default;

     
    Reference& operator=(Reference&& other) = default;

     \
\
\
\
\
\
\
\

    Reference&
    operator=(const null_type);

     \
\
\
\
\
\

    bool is_nil() const;

     \
\
\
\
\
\
\
\
\
\
\
\

    bool
    operator==(const null_type) const;

     \
\
\
\
\
\
\
\
\
\
\
\

    bool operator!=(const null_type nil) const;

private:
     
    void* operator new(size_t);



public:
     \
\
\
\
\

    const DELEGATE_REF_T& delegate() const;
    DELEGATE_REF_T& delegate();
     

     \
\
\
\
\
\
\
\
\
\
\
\
\
\
\
\

    DELEGATE* operator->();

     
    const DELEGATE* operator->() const;

     \
\
\
\
\

    operator DELEGATE_REF_T& ();
    operator const DELEGATE_REF_T& () const;
     

protected:
    Reference() {}

    void set_ref(DELEGATE_T* p);

protected:
    DELEGATE_REF_T impl_;
};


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

template <class D> bool operator == (dds::core::null_type, const dds::core::Reference<D>& r);

 \
\
\
\
\
\
\
\
\
\
\
\

template <class D> bool operator != (dds::core::null_type, const dds::core::Reference<D>& r);

#endif  

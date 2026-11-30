#ifndef OMG_DDS_CORE_EXTERNAL_HPP_
#define OMG_DDS_CORE_EXTERNAL_HPP_

 \
\
\
\
\
\
\
\
\
\
\
\
\
\
\


#include <memory>
#include <dds/core/Exception.hpp>

namespace dds
{
namespace core
{

template <typename T>
class external {
  public:
    external() = default;
    external(T* p, bool locked = false): ptr_(p), locked_(locked) {;}
    external(std::shared_ptr<T> p): ptr_(p) {;}
    external(const external& other);
    ~external() = default;
    external& operator=(const external& other);
    T& operator*();
    const T& operator*() const;
    T* get() {return ptr_.get();}
    const T* get() const {return ptr_.get();}
    std::shared_ptr<T> get_shared_ptr() {return ptr_;}
    T* operator->() {return get();}
    const T* operator->() const {return get();}
    bool operator==(const external<T>& other) const {return other.ptr_ == ptr_;}
    bool operator!=(const external<T>& other) const {return !(*this == other);}
    operator bool() const {return static_cast<bool>(ptr_);}
    bool is_locked() const {return locked_;}
    void lock();
  private:
    std::shared_ptr<T> ptr_;
    bool locked_ = false;
};

template <typename T>
external<T>::external(const external<T>& other)
{
  if (other.is_locked())
    ptr_ = std::make_shared<T>(*other);   
  else
    ptr_ = other.ptr_;   
}

template <typename T>
external<T>& external<T>::operator=(const external<T>& other)
{
  if (is_locked())
    throw InvalidDataError("attempting to assign to locked external field");   

  if (other.is_locked()) {
    if (ptr_)
      *ptr_ = *other;   
    else
      ptr_ = std::make_shared<T>(*other);  
  } else {
    ptr_ = other.ptr_;   
  }

  return *this;
}

template <typename T>
T& external<T>::operator*()
{
  auto p = get();
  if (!p)
    throw NullReferenceError("attempting to dereference unset external field");   

  return *p;
}

template <typename T>
const T& external<T>::operator*() const
{
  auto p = get();
  if (!p)
    throw NullReferenceError("attempting to dereference unset external field");   

  return *p;
}

template <typename T>
void external<T>::lock()
{
  if (!*this)
    throw NullReferenceError("attempting to lock unset external field");   

  locked_ = true;
}

}
}

#endif  

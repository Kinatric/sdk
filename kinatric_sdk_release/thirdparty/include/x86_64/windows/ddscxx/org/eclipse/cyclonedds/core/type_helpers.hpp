 \
\
\
\
\
\
\
\
\
\



  \
\


#ifndef CYCLONEDDS_CORE_TYPE_HELPERS_HPP_
#define CYCLONEDDS_CORE_TYPE_HELPERS_HPP_

#include <type_traits>

 
#if __cplusplus == 201103L
#include <org/eclipse/cyclonedds/core/Missing.hpp>
#endif

 
template<typename Test, template<typename...> class Ref>
struct is_specialization : std::false_type {};

template<template<typename...> class Ref, typename... Args>
struct is_specialization<Ref<Args...>, Ref> : std::true_type {};

 
template<typename T, typename _ = void>
struct is_container : std::false_type {};

template<typename... Ts>
struct is_container_helper {};

template<typename T>
struct is_container<
  T,
  std::conditional_t<
  false,
  is_container_helper<
  typename T::value_type,
  typename T::size_type,
  typename T::allocator_type,
  typename T::iterator,
  typename T::const_iterator,
  decltype(std::declval<T>().size()),
  decltype(std::declval<T>().begin()),
  decltype(std::declval<T>().end()),
  decltype(std::declval<T>().cbegin()),
  decltype(std::declval<T>().cend())
  >,
  void
  >
> : public std::true_type{};

#endif

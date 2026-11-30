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


#ifndef CYCLONEDDS_CORE_MISSING_HPP_
#define CYCLONEDDS_CORE_MISSING_HPP_

 

#if __cplusplus < 201402L
namespace std {
  template< bool B, class T, class F >
  using conditional_t = typename std::conditional<B, T, F>::type;

  template<bool cond, class T = void>
  using enable_if_t = typename std::enable_if<cond, T>::type;

  template<class T = void>
  using decay_t = typename std::decay<T>::type;
}
#endif  

#endif  

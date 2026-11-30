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

#ifndef BASIC_CDR_SERIALIZATION_HPP_
#define BASIC_CDR_SERIALIZATION_HPP_

#include "cdr_stream.hpp"

namespace org {
namespace eclipse {
namespace cyclonedds {
namespace core {
namespace cdr {

 \
\
\
\
\

class OMG_DDS_API basic_cdr_stream : public cdr_stream {
public:
   \
\
\
\
\
\
\
\

  basic_cdr_stream(endianness end = native_endianness(), uint64_t ignore_faults = 0x0) : cdr_stream(end, 8, ignore_faults) { ; }

   \
\
\
\
\
\
\
\
\

  bool start_struct(entity_properties_t &props);

};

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

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool read(basic_cdr_stream& str, T& toread, size_t N = 1) {
  return read_enum_impl<basic_cdr_stream,T,uint32_t>(str, toread, N);
}

 \
\
\
\
\
\
\

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool write(basic_cdr_stream& str, const T& towrite, size_t N = 1) {
  return write_enum_impl<basic_cdr_stream,T,uint32_t>(str, towrite, N);
}

 \
\
\
\
\
\

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool move(basic_cdr_stream& str, const T&, size_t N = 1) {
  return move(str, uint32_t(0), N);
}

 \
\
\
\
\
\

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool max(basic_cdr_stream& str, const T&, size_t N = 1) {
  return max(str, uint32_t(0), N);
}

}
}
}
}
}   
#endif

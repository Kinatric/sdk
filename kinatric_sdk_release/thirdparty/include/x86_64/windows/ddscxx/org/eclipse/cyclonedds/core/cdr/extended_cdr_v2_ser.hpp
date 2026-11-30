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

#ifndef EXTENDED_CDR_SERIALIZATION_V2_HPP_
#define EXTENDED_CDR_SERIALIZATION_V2_HPP_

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

class OMG_DDS_API xcdr_v2_stream : public cdr_stream {
public:
   \
\
\
\
\
\
\
\

  xcdr_v2_stream(endianness end = native_endianness(), uint64_t ignore_faults = 0x0) : cdr_stream(end, 4, ignore_faults) { ; }

   \
\
\
\
\

  void reset();

   \
\
\
\
\
\
\
\

  bool start_member(entity_properties_t &prop, bool is_set = true);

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

  bool finish_member(entity_properties_t &prop, bool is_set = true);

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

  entity_properties_t* next_entity(entity_properties_t *prop);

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

  entity_properties_t *first_entity(entity_properties_t *prop);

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

   \
\
\
\
\
\
\
\
\

  bool finish_struct(entity_properties_t &props);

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

  bool start_consecutive(bool is_array, bool primitive);

   \
\
\
\
\
\
\

  bool finish_consecutive();

private:
  typedef struct consecutives {
    consecutives(bool is_array = false, bool d_header_present = false) : is_array(is_array), d_header_present(d_header_present) {}
    bool is_array;
    bool d_header_present;
  } consecutives_t;

  static const uint32_t bytes_1;           
  static const uint32_t bytes_2;           
  static const uint32_t bytes_4;           
  static const uint32_t bytes_8;           
  static const uint32_t nextint;           
  static const uint32_t nextint_times_1;   
  static const uint32_t nextint_times_4;   
  static const uint32_t nextint_times_8;   
  static const uint32_t lc_mask;           
  static const uint32_t id_mask;           
  static const uint32_t must_understand;   

  DDSCXX_WARNING_MSVC_OFF(4251)
  custom_stack<consecutives_t, m_maximum_depth> m_consecutives;  
  custom_stack<size_t, m_maximum_depth> m_delimiters;  
  DDSCXX_WARNING_MSVC_ON(4251)

   \
\
\
\
\
\
\

  bool read_d_header();

   \
\
\
\
\
\
\

  bool read_em_header(entity_properties_t &props);

   \
\
\
\
\
\
\

  bool write_d_header();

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

  bool write_optional_tag(bool is_set);

   \
\
\
\
\
\
\
\

  bool move_optional_tag();

   \
\
\
\
\
\
\

  bool write_em_header(entity_properties_t &prop);

   \
\
\
\
\
\
\

  bool move_d_header() {return move(*this, uint32_t(0));}

   \
\
\
\
\

  bool move_em_header();

   \
\
\
\
\

  bool finish_d_header();

   \
\
\
\
\

  bool finish_em_header();

   \
\
\
\
\
\
\

  bool d_header_necessary(const entity_properties_t &props);

   \
\
\
\
\
\
\

  bool em_header_necessary(const entity_properties_t &props);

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

  bool list_necessary(const entity_properties_t &props);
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

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool read(xcdr_v2_stream& str, T& toread, size_t N = 1) {
  switch (str.is_key() ? bb_32_bits : get_bit_bound<T>())
  {
    case bb_8_bits:
      return read_enum_impl<xcdr_v2_stream,T,uint8_t>(str, toread, N);
      break;
    case bb_16_bits:
      return read_enum_impl<xcdr_v2_stream,T,uint16_t>(str, toread, N);
      break;
    case bb_32_bits:
      return read_enum_impl<xcdr_v2_stream,T,uint32_t>(str, toread, N);
      break;
    default:
      assert(false);
  }
  return true;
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

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool write(xcdr_v2_stream& str, const T& towrite, size_t N = 1) {
  switch (str.is_key() ? bb_32_bits : get_bit_bound<T>())
  {
    case bb_8_bits:
      return write_enum_impl<xcdr_v2_stream,T,uint8_t>(str, towrite, N);
      break;
    case bb_16_bits:
      return write_enum_impl<xcdr_v2_stream,T,uint16_t>(str, towrite, N);
      break;
    case bb_32_bits:
      return write_enum_impl<xcdr_v2_stream,T,uint32_t>(str, towrite, N);
      break;
    default:
      assert(false);
  }
  return true;
}

 \
\
\
\
\
\
\
\

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool move(xcdr_v2_stream& str, const T&, size_t N = 1) {
  switch (str.is_key() ? bb_32_bits : get_bit_bound<T>())
  {
    case bb_8_bits:
      return move(str, int8_t(0), N);
      break;
    case bb_16_bits:
      return move(str, int16_t(0), N);
      break;
    case bb_32_bits:
      return move(str, int32_t(0), N);
      break;
    default:
      assert(false);
  }
  return true;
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

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool max(xcdr_v2_stream& str, const T& max_sz, size_t N = 1) {
  return move(str, max_sz, N);
}

}
}
}
}
}   
#endif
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

#ifndef EXTENDED_CDR_SERIALIZATION_V1_HPP_
#define EXTENDED_CDR_SERIALIZATION_V1_HPP_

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

class OMG_DDS_API xcdr_v1_stream : public cdr_stream {
public:
   \
\
\
\
\
\
\
\

  xcdr_v1_stream(endianness end = native_endianness(), uint64_t ignore_faults = 0x0) : cdr_stream(end, 8, ignore_faults) { ; }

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

  bool finish_struct(entity_properties_t &props);

private:

  static const uint16_t pid_mask;                          
  static const uint16_t pid_extended;                      
  static const uint16_t pid_list_end;                      
  static const uint16_t pid_ignore;                        
  static const uint16_t pid_flag_impl_extension;           
  static const uint16_t pid_flag_must_understand;          
  static const uint32_t pl_extended_mask;                  
  static const uint32_t pl_extended_flag_impl_extension;   
  static const uint32_t pl_extended_flag_must_understand;  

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

  bool header_necessary(const entity_properties_t &props);

   \
\
\
\
\
\
\

  bool list_necessary(const entity_properties_t &props);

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

  bool read_header(entity_properties_t &out, bool &is_final);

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

  bool write_header(entity_properties_t &props);

   \
\
\
\
\
\
\
\
\

  bool finish_write_header(entity_properties_t &props);

   \
\
\
\
\

  bool write_final_list_entry();

   \
\
\
\
\

  bool move_final_list_entry();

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

  bool move_header(const entity_properties_t &props);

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

  static bool extended_header(const entity_properties_t &props);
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
\
\

template<typename T, std::enable_if_t<std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
bool read(xcdr_v1_stream& str, T& toread, size_t N = 1)
{
  switch (str.is_key() ? bb_32_bits : get_bit_bound<T>())
  {
    case bb_8_bits:
      return read_enum_impl<xcdr_v1_stream,T,uint8_t>(str, toread, N);
      break;
    case bb_16_bits:
      return read_enum_impl<xcdr_v1_stream,T,uint16_t>(str, toread, N);
      break;
    case bb_32_bits:
      return read_enum_impl<xcdr_v1_stream,T,uint32_t>(str, toread, N);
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
bool write(xcdr_v1_stream& str, const T& towrite, size_t N = 1)
{
  switch (str.is_key() ? bb_32_bits : get_bit_bound<T>())
  {
    case bb_8_bits:
      return write_enum_impl<xcdr_v1_stream,T,uint8_t>(str, towrite, N);
      break;
    case bb_16_bits:
      return write_enum_impl<xcdr_v1_stream,T,uint16_t>(str, towrite, N);
      break;
    case bb_32_bits:
      return write_enum_impl<xcdr_v1_stream,T,uint32_t>(str, towrite, N);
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
bool move(xcdr_v1_stream& str, const T&, size_t N = 1)
{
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
bool max(xcdr_v1_stream& str, const T& max_sz, size_t N = 1)
{
  return move(str, max_sz, N);
}

}
}
}
}
}   
#endif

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

#ifndef CDR_STREAM_HPP_
#define CDR_STREAM_HPP_

#include "dds/ddsrt/endian.h"
#include <org/eclipse/cyclonedds/core/type_helpers.hpp>
#include <org/eclipse/cyclonedds/core/cdr/entity_properties.hpp>
#include <stdint.h>
#include <string>
#include <stdexcept>
#include <stack>
#include <cassert>
#include <dds/core/macros.hpp>

namespace org {
namespace eclipse {
namespace cyclonedds {
namespace core {
namespace cdr {

 \
\
\

template<typename T, size_t N>
class custom_stack {
  static_assert(N > 0, "Stack capacity must be larger than 0");
  T data[N];
  size_t sz = 0;
  public:
  custom_stack() = default;
  custom_stack(const T &in) {data[0] = in; sz = 1;}
  T &top() {return data[sz-1];}
  const T& top() const {return data[sz-1];}
  void pop() {sz--;}
  void push(const T &in) {data[sz++] = in;}
  void reset() {sz = 0;}
  size_t size() const {return sz;}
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

template<typename E>
E enum_conversion(uint32_t in);

 \
\
\
\
\

template<typename T, std::enable_if_t<std::is_arithmetic<T>::value && sizeof(T) == 1, bool> = true >
inline void byte_swap(T*) noexcept {
}

 \
\
\
\
\
\
\

template<typename T, std::enable_if_t<std::is_arithmetic<T>::value && sizeof(T) == 2, bool> = true >
inline void byte_swap(T* toswap) noexcept {
    uint16_t *u = reinterpret_cast<uint16_t*>(toswap);

    *u = static_cast<uint16_t>(((*u & 0x00FF) << 8)   | ((*u & 0xFF00) >> 8));
}

 \
\
\
\
\
\
\

template<typename T, std::enable_if_t<std::is_arithmetic<T>::value && sizeof(T) == 4, bool> = true >
inline void byte_swap(T* toswap) noexcept {
    auto u = reinterpret_cast<uint32_t*>(toswap);

    *u = ((*u & 0x0000FFFF) << 16)   | ((*u & 0xFFFF0000) >> 16);
    *u = ((*u & 0x00FF00FF) << 8)    | ((*u & 0xFF00FF00) >> 8);
}

 \
\
\
\
\
\
\
\

template<typename T, std::enable_if_t<std::is_arithmetic<T>::value && sizeof(T) == 8, bool> = true >
inline void byte_swap(T* toswap) noexcept {
    auto u1 = reinterpret_cast<uint32_t*>(toswap);
    auto u2 = u1+1;

    byte_swap(u1);
    byte_swap(u2);
    std::swap(*u1, *u2);
}

 \
\
\
\
\
\
\
\

enum class endianness {
    little_endian = DDSRT_LITTLE_ENDIAN,
    big_endian = DDSRT_BIG_ENDIAN
};

 \
\
\
\
\
\
\
\

constexpr endianness native_endianness() { return endianness(DDSRT_ENDIAN); }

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

enum serialization_status : uint64_t {
  move_bound_exceeded   = 0x1 << 0,
  write_bound_exceeded  = 0x1 << 1,
  read_bound_exceeded   = 0x1 << 2,
  invalid_pl_entry      = 0x1 << 3,
  illegal_field_value   = 0x1 << 4,
  unsupported_xtypes    = 0x1 << 5,
  must_understand_fail  = 0x1 << 6
};

 \
\
\
\
\

class OMG_DDS_API cdr_stream {
public:
     \
\
\
\
\
\
\
\
\

    cdr_stream(endianness end, size_t max_align, uint64_t ignore_faults = 0x0) : m_stream_endianness(end), m_max_alignment(max_align), m_fault_mask(~ignore_faults), m_swap(native_endianness() != m_stream_endianness) { ; }

     \
\
\
\
\

    size_t alignment() const { return m_current_alignment; }

     \
\
\
\
\
\
\
\
\

    size_t alignment(size_t newalignment) { return m_current_alignment = newalignment; }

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

    bool bytes_available(size_t N = 1, bool peek = false);

     \
\
\
\
\
\

    inline size_t position() const { return m_position; }

     \
\
\
\
\
\
\
\
\

    size_t position(size_t newposition) { return m_position = newposition; }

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

    size_t incr_position(size_t incr_by) { if (m_position != SIZE_MAX) m_position += incr_by; return m_position; }

     \
\
\
\
\
\

    virtual void reset();

     \
\
\
\
\
\
\
\
\

    void set_buffer(void* toset, size_t buffer_size = SIZE_MAX);

     \
\
\
\
\
\
\
\

    inline char* get_cursor() const { return m_buffer + m_position; }

     \
\
\
\
\
\
\

    const endianness& stream_endianness() const { return m_stream_endianness; }

     \
\
\
\
\
\
\
\

    bool swap_endianness() const { return m_swap; }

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

    bool align(size_t newalignment, bool add_zeroes);

     \
\
\
\
\
\
\

    uint64_t status() const { return m_status; }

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

    bool status(serialization_status toadd) { m_status |= static_cast<uint64_t>(toadd); return abort_status(); }

     \
\
\
\
\
\
\
\

    inline bool abort_status() const { return m_status & m_fault_mask; }

     \
\
\
\
\
\
\
\
\

    enum class stream_mode {
      unset,
      read,
      write,
      move,
      max
    };

     \
\
\
\
\

    inline bool is_key() const {return m_key;}

     \
\
\
\
\
\
\
\
\

    void set_mode(stream_mode mode, bool key) {m_mode = mode; m_key = key; reset();}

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

    virtual bool start_member(entity_properties_t &prop, bool is_set = true) { prop.is_present = is_set; return true;}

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

    virtual bool finish_member(entity_properties_t &, bool is_set = true) { (void) is_set; return true;}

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

    virtual entity_properties_t* next_entity(entity_properties_t *prop);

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

    virtual entity_properties_t* first_entity(entity_properties_t *prop);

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

    virtual bool start_struct(entity_properties_t &props);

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

    virtual bool finish_struct(entity_properties_t &props);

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

    virtual bool start_consecutive(bool is_array, bool primitive) { (void) is_array; (void) primitive; return true;}

     \
\
\
\
\
\
\

    virtual bool finish_consecutive() {return true;}

protected:

     \
\

    inline void push_member_start() { m_e_sz.push(0); m_e_off.push(static_cast<uint32_t>(position())); }

     \
\

    inline void pop_member_start() { m_e_sz.pop(); m_e_off.pop(); }

     \
\
\
\
\
\
\

    void check_struct_completeness(entity_properties_t &props);

     \
\
\
\
\
\
\

    entity_properties_t* previous_entity(entity_properties_t *prop);

    static const size_t m_maximum_depth = 32;      

    endianness m_stream_endianness;                
    size_t m_position = 0,                         
        m_max_alignment,                           
        m_current_alignment = 1,                   
        m_buffer_size = 0;                         
    char* m_buffer = nullptr;                      
    uint64_t m_status = 0,                         
             m_fault_mask;                         \

    stream_mode m_mode = stream_mode::unset;       
    bool m_key = false;                            
    bool m_swap = false;                           

    DDSCXX_WARNING_MSVC_OFF(4251)
    custom_stack<size_t, m_maximum_depth> m_buffer_end;  
    custom_stack<uint32_t, m_maximum_depth> m_e_off,  
                                            m_e_sz;  
    DDSCXX_WARNING_MSVC_ON(4251)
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
\
\
\
\

template<typename S, typename T, std::enable_if_t<std::is_arithmetic<T>::value
                                               && !std::is_enum<T>::value
                                               && std::is_base_of<cdr_stream, S>::value, bool> = true >
bool read(S &str, T& toread, size_t N = 1)
{
  if (str.position() == SIZE_MAX
   || !str.align(sizeof(T), false)
   || !str.bytes_available(sizeof(T)*N))
    return false;

  const T* from = reinterpret_cast<const T*>(str.get_cursor());
  T* to = &toread;
  assert(from);
  if (N > 1 || sizeof(T) > 4)
    memcpy(to,from,sizeof(T)*N);
  else
    *to = *from;

  if (sizeof(T) > 1 && str.swap_endianness()) {
    for (size_t i = 0; i < N; i++, to++)
      byte_swap(to);
  }

  str.incr_position(sizeof(T)*N);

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
\
\
\
\
\
\

template<typename S, typename T, typename I, std::enable_if_t<std::is_integral<I>::value
                                               && std::is_enum<T>::value
                                               && std::is_base_of<cdr_stream, S>::value, bool> = true>
bool read_enum_impl(S& str, T& toread, size_t N)
{
  T *ptr = &toread;
  I holder = 0;
  for (size_t i = 0; i < N; i++, ptr++)
  {
    if (!read(str, holder))
      return false;
    *ptr = enum_conversion<T>(holder);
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
\
\
\
\
\
\

template<typename S, typename T, std::enable_if_t<std::is_arithmetic<T>::value
                                               && !std::is_enum<T>::value
                                               && std::is_base_of<cdr_stream, S>::value, bool> = true >
bool write(S& str, const T& towrite, size_t N = 1)
{
  if (str.position() == SIZE_MAX
   || !str.align(sizeof(T), true)
   || !str.bytes_available(sizeof(T)*N))
    return false;

  const T* from = &towrite;
  T* to = reinterpret_cast<T*>(str.get_cursor());
  assert(to);
  if (N > 1 || sizeof(T) > 4)
    memcpy(to,from,sizeof(T)*N);
  else
    *to = *from;

  if (sizeof(T) > 1 && str.swap_endianness()) {
    for (size_t i = 0; i < N; i++, to++)
      byte_swap(to);
  }

  str.incr_position(sizeof(T)*N);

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
\
\
\
\
\
\
\

template<typename S, typename T, typename I, std::enable_if_t<std::is_integral<I>::value
                                               && std::is_enum<T>::value
                                               && std::is_base_of<cdr_stream, S>::value, bool> = true>
bool write_enum_impl(S& str, const T& towrite, size_t N)
{
  const T *ptr = &towrite;
  if (sizeof(T) == sizeof(I)) {
      if (!write(str, *reinterpret_cast<const I*>(ptr), N))
        return false;
  } else {
    for (size_t i = 0; i < N; i++, ptr++)
      if (!write(str, *reinterpret_cast<const I*>(ptr)))
        return false;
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
\
\
\
\

template<typename S, typename T, std::enable_if_t<std::is_arithmetic<T>::value
                                               && !std::is_enum<T>::value
                                               && std::is_base_of<cdr_stream, S>::value, bool> = true >
bool move(S& str, const T&, size_t N = 1)
{
  if (str.position() == SIZE_MAX)
    return true;

  if (!str.align(sizeof(T), false))
    return false;

  str.incr_position(sizeof(T)*N);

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
\
\
\
\
\
\
\
\
\

template<typename S, typename T, std::enable_if_t<std::is_arithmetic<T>::value
                                               && !std::is_enum<T>::value
                                               && std::is_base_of<cdr_stream, S>::value, bool> = true >
bool max(S& str, const T& max_sz, size_t N = 1)
{
  return move(str, max_sz, N);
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

template<typename S, typename T, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool read_string(S& str, T& toread, size_t N)
{
  if (str.position() == SIZE_MAX)
    return false;

  uint32_t string_length = 0;

  if (!read(str, string_length)
   || !str.bytes_available(string_length))
    return false;

  if (string_length == 0
   && str.status(serialization_status::illegal_field_value))
    return false;

  if (N && string_length > N + 1)
    return false;

  auto cursor = str.get_cursor();
  toread.assign(cursor, cursor + std::min<size_t>(string_length - 1, N ? N : SIZE_MAX));   

  str.incr_position(string_length);

   
  str.alignment(1);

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
\
\
\
\

template<typename S, typename T, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool write_string(S& str, const T& towrite, size_t N)
{
  if (str.position() == SIZE_MAX)
    return false;

  size_t string_length = towrite.length() + 1;   

  if (N
   && string_length > N + 1
   && str.status(serialization_status::write_bound_exceeded))
      return false;

  if (!write(str, uint32_t(string_length))
   || !str.bytes_available(string_length))
    return false;

  memcpy(str.get_cursor(), towrite.c_str(), string_length);

  str.incr_position(string_length);

   
  str.alignment(1);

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
\
\
\
\

template<typename S, typename T, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool move_string(S& str, const T& toincr, size_t N)
{
  if (str.position() == SIZE_MAX)
    return true;

  size_t string_length = toincr.length() + 1;   

  if (N
   && string_length > N + 1
   && str.status(serialization_status::move_bound_exceeded))
      return false;

  if (!move(str, uint32_t()))
    return false;

  str.incr_position(string_length);

   
  str.alignment(1);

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
\
\
\
\

template<typename S, typename T, std::enable_if_t<std::is_base_of<cdr_stream, S>::value, bool> = true >
bool max_string(S& str, const T& max_sz, size_t N)
{
  if (N == 0)
    str.position(SIZE_MAX);  
  else
    return move_string(str, max_sz, N);

  return true;
}

}
}
}
}
}  
#endif

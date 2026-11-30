 \
\
\
\
\
\
\
\
\
\

#ifndef ENTITY_PROPERTIES_HPP_
#define ENTITY_PROPERTIES_HPP_

#include <dds/core/macros.hpp>
#include <cstdint>
#include <list>
#include <vector>
#include <map>
#include <atomic>
#include <mutex>

#if DDSCXX_USE_BOOST
#include <boost/type_traits.hpp>
#define DDSCXX_STD_IMPL boost
#else
#include <type_traits>
#define DDSCXX_STD_IMPL std
#endif

#include "cdr_enums.hpp"

namespace org {
namespace eclipse {
namespace cyclonedds {
namespace core {
namespace cdr {

#define decl_ref_type(x) DDSCXX_STD_IMPL::remove_cv_t<DDSCXX_STD_IMPL::remove_reference_t<decltype(x)>>

 \
\
\
\
\
\
\
\
\
\
\
\
\
\

enum bit_bound {
  bb_unset = 0,
  bb_8_bits = 1,
  bb_16_bits = 2,
  bb_32_bits = 4,
  bb_64_bits = 8
};

 \
\
\

DDSCXX_WARNING_MSVC_OFF(4251)
class OMG_DDS_API key_endpoint: public std::map<uint32_t, key_endpoint> {
DDSCXX_WARNING_MSVC_ON(4251)
  public:
    void add_key_endpoint(const std::list<uint32_t> &key_indices);
    operator bool() const {return !empty();}
};

 \
\
\
\
\
\
\
\

template<typename T, DDSCXX_STD_IMPL::enable_if_t<std::is_arithmetic<T>::value || std::is_enum<T>::value, bool> = true >
bit_bound get_bit_bound() {
  switch (sizeof(T)) {
    case 1:
      return bb_8_bits;
      break;
    case 2:
      return bb_16_bits;
      break;
    case 4:
      return bb_32_bits;
      break;
    case 8:
      return bb_64_bits;
      break;
    default:
      return bb_unset;
  }
}

 \
\
\
\
\
\
\

template<typename T, DDSCXX_STD_IMPL::enable_if_t<!std::is_enum<T>::value && !std::is_arithmetic<T>::value, bool> = true >
constexpr bit_bound get_bit_bound() { return bb_unset;}

typedef struct entity_properties entity_properties_t;
typedef std::vector<entity_properties_t> propvec;

 \
\
\
\
\
\
\
\

struct OMG_DDS_API entity_properties
{
  entity_properties(
    uint32_t _depth = 0,
    uint32_t _m_id = 0,
    bool _is_optional = false,
    bit_bound _bb = bb_unset,
    extensibility _ext = extensibility::ext_final,
    bool _must_understand = true):
      e_ext(_ext),
      m_id(_m_id),
      depth(_depth),
      must_understand(_must_understand),
      xtypes_necessary(_ext != extensibility::ext_final || _is_optional),
      is_optional(_is_optional),
      e_bb(_bb) {;}

  extensibility e_ext = extensibility::ext_final;  
  extensibility p_ext = extensibility::ext_final;  
  uint32_t m_id = 0;                               
  uint32_t depth = 0;                              
  bool must_understand = false;                    
  bool xtypes_necessary = false;                   
  bool implementation_extension = false;           
  bool ignore = false;                             
  bool is_optional = false;                        
  bool is_key = false;                             
  bool is_present = false;                         
  bit_bound e_bb = bb_unset;                       

  entity_properties_t  *next_on_level = nullptr,   
                       *prev_on_level = nullptr,   
                       *parent        = nullptr,   
                       *first_member  = nullptr;   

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

  void print() const;

   \
\
\
\
\
\
\
\
\

  bool has_keys() const;

   \
\
\
\
\
\
\

  void set_key_values();

   \
\
\
\
\
\

  void erase_key_values();

   \
\
\
\
\
\
\
\
\
\
\
\

  static void finish(propvec &props, const key_endpoint &keys);

   \
\
\
\
\
\
\
\
\

  static void append_struct_contents(propvec &appendto, const propvec &toappend);

   \
\
\
\
\

  static void print(const propvec &in);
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

template<typename T>
propvec& get_type_props();

}
}
}
}
}   

#endif

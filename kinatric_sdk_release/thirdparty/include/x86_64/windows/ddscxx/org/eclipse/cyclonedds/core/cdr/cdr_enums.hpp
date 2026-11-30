 \
\
\
\
\
\
\
\
\
\

#ifndef CDR_ENUMS_HPP_
#define CDR_ENUMS_HPP_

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
\
\
\
\
\
\

enum class extensibility {
  ext_final,
  ext_appendable,
  ext_mutable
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

enum class encoding_version {
  basic_cdr,
  xml,
  xcdr_v1,
  xcdr_v2
};

typedef uint32_t allowable_encodings_t;

}
}
}
}
}  
#endif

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

#ifndef CDR_SERIALIZATION_FRAGCHAIN_HPP_
#define CDR_SERIALIZATION_FRAGCHAIN_HPP_

#include <cstddef>   
#include <dds/core/macros.hpp>

 
struct nn_rdata;

namespace org { namespace eclipse { namespace cyclone { namespace core { namespace cdr {

OMG_DDS_API void serdata_from_ser_copyin_fragchain (unsigned char * __restrict cursor, const struct nn_rdata* fragchain, size_t size);

} } } } }

#endif

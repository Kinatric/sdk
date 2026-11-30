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


#ifndef _DDS_BASIC_TYPES_H_
#define _DDS_BASIC_TYPES_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

 \
\
\
\
\
\
\

typedef int32_t dds_entity_t;

 \
\
\
\
\
\
\

#define DDS_MIN_PSEUDO_HANDLE ((dds_entity_t)0x7fff0000)

 \
\
\
\

#define DDS_CYCLONEDDS_HANDLE ((dds_entity_t)(DDS_MIN_PSEUDO_HANDLE + 256))

#endif  

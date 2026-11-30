 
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


#ifndef DDSRT_MD5_H
#define DDSRT_MD5_H

#include <stddef.h>
#include "dds/export.h"

 \
\
\
\
\
\
\
\


typedef unsigned char ddsrt_md5_byte_t;  
typedef unsigned int ddsrt_md5_word_t;  

 
typedef struct ddsrt_md5_state_s {
    ddsrt_md5_word_t count[2];         
    ddsrt_md5_word_t abcd[4];          
    ddsrt_md5_byte_t buf[64];          
} ddsrt_md5_state_t;

#ifdef __cplusplus
extern "C"
{
#endif

 
DDS_EXPORT void ddsrt_md5_init(ddsrt_md5_state_t *pms);

 
DDS_EXPORT void ddsrt_md5_append(ddsrt_md5_state_t *pms, const ddsrt_md5_byte_t *data, unsigned nbytes);

 
DDS_EXPORT void ddsrt_md5_finish(ddsrt_md5_state_t *pms, ddsrt_md5_byte_t digest[16]);

#ifdef __cplusplus
}   
#endif

#endif  

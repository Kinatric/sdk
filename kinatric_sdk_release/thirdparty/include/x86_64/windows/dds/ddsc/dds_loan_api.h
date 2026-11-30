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


 
 

#ifndef _DDS_LOAN_API_H_
#define _DDS_LOAN_API_H_

#include "dds/ddsc/dds_basic_types.h"
#include "dds/ddsrt/retcode.h"
#include "dds/export.h"

#if defined(__cplusplus)
extern "C" {
#endif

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

DDS_EXPORT bool dds_is_loan_available(const dds_entity_t entity);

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

DDS_EXPORT bool dds_is_shared_memory_available(const dds_entity_t entity);

DDS_DEPRECATED_EXPORT bool is_loan_available(const dds_entity_t entity);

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

DDS_EXPORT dds_return_t dds_loan_shared_memory_buffer(dds_entity_t writer,
                                                      size_t size,
                                                      void **buffer);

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

DDS_EXPORT dds_return_t dds_loan_sample(dds_entity_t writer, void **sample);

#if defined(__cplusplus)
}
#endif
#endif

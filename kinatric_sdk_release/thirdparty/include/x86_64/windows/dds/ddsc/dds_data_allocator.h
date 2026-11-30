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


#ifndef DDS_DATA_ALLOCATOR_H
#define DDS_DATA_ALLOCATOR_H

 \
\
\
\


#include "dds/dds.h"
#include "dds/ddsrt/attributes.h"
#include "dds/export.h"

#if defined (__cplusplus)
extern "C" {
#endif

 
 
#define DDS_DATA_ALLOCATOR_MAX_SIZE (12 * sizeof (void *))

 \
\
\
\

typedef struct dds_data_allocator {
  dds_entity_t entity;   
  union {
    unsigned char bytes[DDS_DATA_ALLOCATOR_MAX_SIZE];  
    void *align_ptr;  
    uint64_t align_u64;  
  } opaque;  
} dds_data_allocator_t;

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

DDS_EXPORT dds_return_t dds_data_allocator_init (dds_entity_t entity, dds_data_allocator_t *data_allocator);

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

DDS_EXPORT dds_return_t dds_data_allocator_init_heap (dds_data_allocator_t *data_allocator);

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

DDS_EXPORT dds_return_t dds_data_allocator_fini (dds_data_allocator_t *data_allocator);

 \
\
\
\
\
\
\
\

DDS_EXPORT void *dds_data_allocator_alloc (dds_data_allocator_t *data_allocator, size_t size)
  ddsrt_attribute_warn_unused_result ddsrt_attribute_malloc;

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

DDS_EXPORT dds_return_t dds_data_allocator_free (dds_data_allocator_t *data_allocator, void *ptr);

#ifndef DOXYGEN_SHOULD_SKIP_THIS
 
 
DDS_EXPORT bool dds_is_loan_available(const dds_entity_t entity);

 
 
DDS_EXPORT bool is_loan_available(const dds_entity_t entity);
#endif

#if defined (__cplusplus)
}
#endif
#endif

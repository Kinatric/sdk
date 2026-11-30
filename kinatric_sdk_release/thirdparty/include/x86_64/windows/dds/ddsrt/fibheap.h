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

#ifndef DDSRT_FIBHEAP_H
#define DDSRT_FIBHEAP_H

#include <stdint.h>

#include "dds/export.h"

#if defined (__cplusplus)
extern "C" {
#endif

typedef struct ddsrt_fibheap_node {
  struct ddsrt_fibheap_node *parent, *children;
  struct ddsrt_fibheap_node *prev, *next;
  unsigned mark: 1;
  unsigned degree: 31;
} ddsrt_fibheap_node_t;

typedef struct ddsrt_fibheap_def {
    uintptr_t offset;
    int (*cmp) (const void *va, const void *vb);
} ddsrt_fibheap_def_t;

typedef struct ddsrt_fibheap {
  ddsrt_fibheap_node_t *roots;  
} ddsrt_fibheap_t;

#define DDSRT_FIBHEAPDEF_INITIALIZER(offset, cmp) { (offset), (cmp) }

DDS_EXPORT void ddsrt_fibheap_def_init (ddsrt_fibheap_def_t *fhdef, uintptr_t offset, int (*cmp) (const void *va, const void *vb));
DDS_EXPORT void ddsrt_fibheap_init (const ddsrt_fibheap_def_t *fhdef, ddsrt_fibheap_t *fh);
DDS_EXPORT void *ddsrt_fibheap_min (const ddsrt_fibheap_def_t *fhdef, const ddsrt_fibheap_t *fh);
DDS_EXPORT void ddsrt_fibheap_merge (const ddsrt_fibheap_def_t *fhdef, ddsrt_fibheap_t *a, ddsrt_fibheap_t *b);
DDS_EXPORT void ddsrt_fibheap_insert (const ddsrt_fibheap_def_t *fhdef, ddsrt_fibheap_t *fh, const void *vnode);
DDS_EXPORT void ddsrt_fibheap_delete (const ddsrt_fibheap_def_t *fhdef, ddsrt_fibheap_t *fh, const void *vnode);
DDS_EXPORT void *ddsrt_fibheap_extract_min (const ddsrt_fibheap_def_t *fhdef, ddsrt_fibheap_t *fh);
DDS_EXPORT void ddsrt_fibheap_decrease_key (const ddsrt_fibheap_def_t *fhdef, ddsrt_fibheap_t *fh, const void *vnode);  

#if defined (__cplusplus)
}
#endif

#endif  

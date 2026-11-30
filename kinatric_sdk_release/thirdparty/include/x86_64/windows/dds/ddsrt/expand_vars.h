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

#ifndef DDSRT_EXPAND_VARS_H
#define DDSRT_EXPAND_VARS_H

#include "dds/export.h"
#include "dds/ddsrt/attributes.h"
#include "dds/ddsrt/retcode.h"

#if defined(__cplusplus)
extern "C" {
#endif

typedef const char * (*expand_lookup_fn)(const char *name, void *data);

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

DDS_EXPORT char*
ddsrt_expand_vars(
  const char *string,
  expand_lookup_fn lookup,
  void * data);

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

DDS_EXPORT char*
ddsrt_expand_vars_sh(
  const char *string,
  expand_lookup_fn lookup,
  void * data);

#if defined(__cplusplus)
}
#endif

#endif  

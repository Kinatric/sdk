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

#ifndef DDSRT_ENVIRON_H
#define DDSRT_ENVIRON_H

#include "dds/export.h"
#include "dds/ddsrt/attributes.h"
#include "dds/ddsrt/expand_vars.h"
#include "dds/ddsrt/retcode.h"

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
\
\
\
\
\
\
\

DDS_EXPORT dds_return_t
ddsrt_getenv(
  const char *name,
  const char **value)
ddsrt_nonnull_all;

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

DDS_EXPORT dds_return_t
ddsrt_setenv(
  const char *name,
  const char *value)
ddsrt_nonnull_all;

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

DDS_EXPORT dds_return_t
ddsrt_unsetenv(
  const char *name)
ddsrt_nonnull_all;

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

DDS_EXPORT char*
ddsrt_expand_envvars(
  const char *string,
  uint32_t domid);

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
ddsrt_expand_envvars_sh(
  const char *string,
  uint32_t domid);


#if defined(__cplusplus)
}
#endif

#endif  

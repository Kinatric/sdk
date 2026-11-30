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

#ifndef DDSRT_STRTOL_H
#define DDSRT_STRTOL_H

#include <stdint.h>

#include "dds/export.h"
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

DDS_EXPORT int32_t ddsrt_todigit(const int chr);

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

DDS_EXPORT dds_return_t
ddsrt_strtoll(
  const char *str,
  char **endptr,
  int32_t base,
  long long *llng);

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

DDS_EXPORT dds_return_t
ddsrt_strtoull(
  const char *str,
  char **endptr,
  int32_t base,
  unsigned long long *ullng);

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
ddsrt_atoll(
  const char *str,
  long long *llng);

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
ddsrt_atoull(
  const char *str,
  unsigned long long *ullng);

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

DDS_EXPORT char *
ddsrt_lltostr(
  long long num,
  char *str,
  size_t len,
  char **endptr);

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

DDS_EXPORT char *
ddsrt_ulltostr(
  unsigned long long num,
  char *str,
  size_t len,
  char **endptr);

#if defined(__cplusplus)
}
#endif

#endif  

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

#ifndef DDSRT_IO_H
#define DDSRT_IO_H

#include <stdarg.h>
#include <stdio.h>

#include "dds/export.h"
#include "dds/ddsrt/attributes.h"

#if defined(__cplusplus)
extern "C" {
#endif

 \
\

DDS_EXPORT int
ddsrt_vasprintf(
  char **strp,
  const char *fmt,
  va_list ap);

 \
\

DDS_EXPORT int
ddsrt_asprintf(
  char **strp,
  const char *fmt,
  ...) ddsrt_attribute_format ((printf, 2, 3));

#if defined(_MSC_VER) && (_MSC_VER < 1900)
extern int snprintf(char *s, size_t n, const char *format, ...);
#endif

#if defined(__cplusplus)
}
#endif

#endif  

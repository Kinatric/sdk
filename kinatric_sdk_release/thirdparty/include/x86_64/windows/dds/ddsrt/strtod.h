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

#ifndef DDSRT_STRTOD_H
#define DDSRT_STRTOD_H

#include "dds/export.h"
#include "dds/ddsrt/retcode.h"

#if defined (__cplusplus)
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

DDS_EXPORT dds_return_t
ddsrt_strtod(const char *nptr, char **endptr, double *dblptr);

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
ddsrt_strtof(const char *nptr, char **endptr, float *fltptr);

 \
\
\
\
\
\
\
\

DDS_EXPORT int
ddsrt_dtostr(double src, char *str, size_t size);

 \
\
\
\
\
\
\
\

DDS_EXPORT int
ddsrt_ftostr(float src, char *str, size_t size);

#if defined (__cplusplus)
}
#endif

#endif  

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

#ifndef DDSRT_TYPES_VXWORKS_H
#define DDSRT_TYPES_VXWORKS_H

#if defined(_WRS_KERNEL)
 
#include <st_inttypes.h>
#include <cafe/inttypes.h>
 
#ifdef _WRS_CONFIG_LP64  
#define _PFX_64 "l"
typedef unsigned long int       uintmax_t;
#else
#define _PFX_64 "ll"
typedef unsigned long long int  uintmax_t;
#endif

 
#define PRId8      "d"
#define PRId16     "d"
#define PRId32     "d"
#define PRId64     _PFX_64 "d"

#define PRIi8      "i"
#define PRIi16     "i"
#define PRIi32     "i"
#define PRIi64     _PFX_64 "i"

#define PRIo8      "o"
#define PRIo16     "o"
#define PRIo32     "o"
#define PRIo64     _PFX_64 "o"

#define PRIu8      "u"
#define PRIu16     "u"
#define PRIu32     "u"
#define PRIu64     _PFX_64 "u"

#define PRIx8      "x"
#define PRIx16     "x"
#define PRIx32     "x"

#define PRIX8      "X"
#define PRIX16     "X"
#define PRIX32     "X"
#define PRIX64     _PFX_64 "X"

#define PRIdMAX    _PFX_64 "d"
#define PRIiMAX    _PFX_64 "i"
#define PRIoMAX    _PFX_64 "o"
#define PRIuMAX    _PFX_64 "u"
#define PRIxMAX    _PFX_64 "x"
#define PRIXMAX    _PFX_64 "X"

#define PRIdPTR    _PFX_64 "d"
#define PRIiPTR    _PFX_64 "i"
#define PRIoPTR    _PFX_64 "o"
#define PRIXPTR    _PFX_64 "X"

#else  
#include <inttypes.h>
#endif  

#endif  

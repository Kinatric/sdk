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

#ifndef DDS_ERROR_H
#define DDS_ERROR_H

#include "dds/export.h"
#include "dds/ddsrt/log.h"
#include "dds/ddsrt/retcode.h"

#if defined (__cplusplus)
extern "C" {
#endif

 
#ifndef DOXYGEN_SHOULD_SKIP_THIS

 

#define DDS_ERR_NR_MASK       0x000000ff
#define DDS_ERR_LINE_MASK     0x003fff00
#define DDS_ERR_FILE_ID_MASK  0x7fc00000

 

 
#define dds_err_nr(e) (e)

 
#define dds_err_line(e) (0)

 
#define dds_err_file_id(e) (0)

#endif  

#if defined (__cplusplus)
}
#endif
#endif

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


#ifndef DDS_INTERNAL_API_H
#define DDS_INTERNAL_API_H

#if defined (__cplusplus)
extern "C" {
#endif

 \
\
\
\

#define DDS_READ_WITHOUT_LOCK (0xFFFFFFED)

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

DDS_EXPORT uint32_t
dds_reader_lock_samples (dds_entity_t reader);

#if defined (__cplusplus)
}
#endif
#endif

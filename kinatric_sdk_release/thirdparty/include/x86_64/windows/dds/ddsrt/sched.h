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

#ifndef DDSRT_SCHED_H
#define DDSRT_SCHED_H

#if defined (__cplusplus)
extern "C" {
#endif

 \
\
\

typedef enum {
   \
\
\

  DDSRT_SCHED_DEFAULT,
   \
\
\
\
\

  DDSRT_SCHED_REALTIME,
   \
\
\
\

  DDSRT_SCHED_TIMESHARE
} ddsrt_sched_t;
 

#if defined (__cplusplus)
}
#endif

#endif  

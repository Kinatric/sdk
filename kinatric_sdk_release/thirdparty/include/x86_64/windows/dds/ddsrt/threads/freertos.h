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

#ifndef DDSRT_THREADS_FREERTOS_H
#define DDSRT_THREADS_FREERTOS_H

#include <FreeRTOS.h>
#include <task.h>

#define DDSRT_HAVE_THREAD_SETNAME (0)
#define DDSRT_HAVE_THREAD_LIST (0)

#if defined(__cplusplus)
extern "C" {
#endif

typedef struct {
  TaskHandle_t task;
} ddsrt_thread_t;

typedef UBaseType_t ddsrt_tid_t;
typedef TaskHandle_t ddsrt_thread_list_id_t;
#define PRIdTID "lu"

#if defined(__cplusplus)
}
#endif

#endif  

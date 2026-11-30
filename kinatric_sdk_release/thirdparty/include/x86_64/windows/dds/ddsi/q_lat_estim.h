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

#ifndef NN_LAT_ESTIM_H
#define NN_LAT_ESTIM_H

#include "dds/ddsi/q_log.h"

#if defined (__cplusplus)
extern "C" {
#endif

#define NN_LAT_ESTIM_MEDIAN_WINSZ 7

struct nn_lat_estim {
   \

  int index;
  float window[NN_LAT_ESTIM_MEDIAN_WINSZ];
   
  float smoothed;
};

void nn_lat_estim_init (struct nn_lat_estim *le);
void nn_lat_estim_fini (struct nn_lat_estim *le);
void nn_lat_estim_update (struct nn_lat_estim *le, int64_t est);
double nn_lat_estim_current (const struct nn_lat_estim *le);
int nn_lat_estim_log (uint32_t logcat, const struct ddsrt_log_cfg *logcfg, const char *tag, const struct nn_lat_estim *le);

#if defined (__cplusplus)
}
#endif

#endif  

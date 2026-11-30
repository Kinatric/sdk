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

#ifndef Q_DEBMON_H
#define Q_DEBMON_H

#if defined (__cplusplus)
extern "C" {
#endif

struct debug_monitor;
typedef int (*debug_monitor_cpf_t) (ddsi_tran_conn_t conn, const char *fmt, ...);
typedef int (*debug_monitor_plugin_t) (ddsi_tran_conn_t conn, debug_monitor_cpf_t cpf, void *arg);

struct debug_monitor *new_debug_monitor (struct ddsi_domaingv *gv, int32_t port);
void add_debug_monitor_plugin (struct debug_monitor *dm, debug_monitor_plugin_t fn, void *arg);
bool get_debug_monitor_locator (struct debug_monitor *dm, ddsi_locator_t *locator);
void free_debug_monitor (struct debug_monitor *dm);

#if defined (__cplusplus)
}
#endif

#endif

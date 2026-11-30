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

#ifndef Q_SOCKWAITSET_H
#define Q_SOCKWAITSET_H

#if defined (__cplusplus)
extern "C" {
#endif

typedef struct os_sockWaitset * os_sockWaitset;
typedef struct os_sockWaitsetCtx * os_sockWaitsetCtx;
struct ddsi_tran_conn;

 \
\
\
\
\
\

os_sockWaitset os_sockWaitsetNew (void);

 \
\
\

void os_sockWaitsetFree (os_sockWaitset ws);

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

void os_sockWaitsetTrigger (os_sockWaitset ws);

 \
\
\
\
\
\
\
\
\

int os_sockWaitsetAdd (os_sockWaitset ws, struct ddsi_tran_conn * conn);

 \
\
\
\
\

void os_sockWaitsetPurge (os_sockWaitset ws, unsigned index);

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

os_sockWaitsetCtx os_sockWaitsetWait (os_sockWaitset ws);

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

int os_sockWaitsetNextEvent (os_sockWaitsetCtx ctx, struct ddsi_tran_conn ** conn);

 
void os_sockWaitsetRemove (os_sockWaitset ws, struct ddsi_tran_conn * conn);

#if defined (__cplusplus)
}
#endif
#endif  

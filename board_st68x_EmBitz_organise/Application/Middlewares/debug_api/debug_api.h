#ifndef __DEBUG_API_H_
#define __DEBUG_API_H_

#include "GenericTypeDefs.h"

#define _DBG_MODE_DIRECT 0
#define _DBG_MODE_INDIRECT 1
#define _DEBUG_TRACE_MODE _DBG_MODE_INDIRECT

#ifdef DEBUG_MODE
    #define PRINTF_DBG(...) printf(__VA_ARGS__)
#else
    #define PRINTF_DBG(...)
#endif //DEBUG_MODE

#if (_DEBUG_TRACE_MODE == _DBG_MODE_INDIRECT)
typedef struct s_Trace
{
    char *data;
    int length;
} t_Trace ;
#endif //_DEBUG_TRACE_MODE

extern void debug_trace_init(void);
extern s16 dbg_trace_consommateur(void);

#endif //__DEBUG_API_H_

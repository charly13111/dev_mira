#ifndef __DEBUG_API_H_
#define __DEBUG_API_H_

#include "GenericTypeDefs.h"

#ifdef DEBUG_MODE
    #define PRINTF_DBG(...) //ESP_LOGI(__VA_ARGS__)
#else
    #define PRINTF_DBG(...)
#endif //DEBUG_MODE

#endif //__DEBUG_API_H_

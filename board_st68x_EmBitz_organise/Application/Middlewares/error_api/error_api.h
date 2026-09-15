#ifndef __ERROR_API_H_
#define __ERROR_API_H_

#define _FIFO_ERR_TAG 0x00000000
#define _SCHEDULER_ERR_TAG 0x00000100
#define _DBG_ERR_TAG 0x00000200
#define _APP_ERR_TAG 0x00000300
#define _THERMO_ERR_TAG 0x00000400

#include "GenericTypeDefs.h"

//Msg list
typedef enum
{
  _ERR_NOTHING=0,
  _ERR_SCHEDULER_INIT_FAILED = (_SCHEDULER_ERR_TAG|0x01),
  _ERR_SCHEDULER_PROD_FAILED = (_SCHEDULER_ERR_TAG|0x02),
  _ERR_SCHEDULER_INT_PROD_FAILED = (_SCHEDULER_ERR_TAG|0x03),
  _ERR_DBG_FIFO_INIT_FAILED = (_DBG_ERR_TAG|0x01),
  _ERR_LAST_ALLOWED
} ret_code_t;

#define APP_ERROR_HANDLER(ERR_CODE)                                    \
do                                                                 \
{                                                                  \
    extern void app_error_handler(ret_code_t error_code, U32 line_num, const U8 * p_file_name); \
    app_error_handler((ERR_CODE), __LINE__, (U8*) __FILE__);  \
} while (0)

#endif //__ERROR_API_H_

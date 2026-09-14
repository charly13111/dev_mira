/* ========================================================================== */
/*                                                                            */
/*   Filename.c                                                               */
/*   (c) 2012 Author                                                          */
/*                                                                            */
/*   Description                                                              */
/*                                                                            */
/* ========================================================================== */
#include "error_api.h"

U32 u32LastLoggedError=0;
void app_error_handler(ret_code_t error_code, U32 line_num, const U8 * p_file_name)
{
  //PRINTF_E("Error Code !!! %ld\n\r",error_code);
  u32LastLoggedError = error_code;
}

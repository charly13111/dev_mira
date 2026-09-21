/* ========================================================================== */
/*                                                                            */
/*   board_config.h                                                               */
/*   (c) 2018 CC                                                          */
/*                                                                            */
/*   Description                                                              */
/*                                                                            */
/* ========================================================================== */
#ifndef __BOARD_CONFIG_API_
#define __BOARD_CONFIG_API_

#include "main.h"
#include "GenericTypeDefs.h"

//Board options
#define _SYS_CLK_TIME_BASE_DIVIDER (1000U) // systicks=1ms
#define _WAIT_1MS (_SYS_CLK_TIME_BASE_DIVIDER/1000U)

#define WSIO_TP0 WSIO_TP0_GPIO_Port,WSIO_TP0_Pin
#define WSIO_DET_CROSS_ZERO WSIO_DET_CROSS_ZERO_GPIO_Port,WSIO_DET_CROSS_ZERO_Pin
#define WSIO_BACKLIGHT WSIO_BACKLIGHT_GPIO_Port,WSIO_BACKLIGHT_Pin
#define WSIO_CMDE_TRIAC1 WSIO_TRIAC1_GPIO_Port,WSIO_TRIAC1_Pin

#endif //__BOARD_CONFIG_API_

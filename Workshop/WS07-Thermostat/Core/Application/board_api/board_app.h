/* ========================================================================== */
/*                                                                            */
/*   board_app.h                                                               */
/*   (c) 2018 CC                                                          */
/*                                                                            */
/*   Description                                                              */
/*                                                                            */
/* ========================================================================== */
#ifndef __BOARD_CONFIG_API_
#define __BOARD_CONFIG_API_

#include "main.h"
#include "GenericTypeDefs.h"

#define _ADC_EOC_POLLING 0
#define _ADC_EOC_IT 1
#define _ADC_EOC_DMA 2

#define _ADC_EOC_MODE _ADC_EOC_POLLING

extern void board_init(void);
extern void board_polling(void);

#endif //__BOARD_CONFIG_API_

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
#define BOARD_ADC_CHANNEL_COUNT 5U

void board_adc_start(void);
void board_adc_poll(void);
uint16_t board_adc_get_value(uint32_t channel);
void board_activity_toggle(void);
extern void board_init(void);
extern void board_polling(void);
extern void printf_consommateur(void);

#endif //__BOARD_CONFIG_API_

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
void board_activity_toggle(void);
extern void board_init(void);
extern void board_polling(void);

#endif //__BOARD_CONFIG_API_

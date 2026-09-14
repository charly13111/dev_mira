/* ========================================================================== */
/*                                                                            */
/*   Filename.c                                                               */
/*   (c) 2012 Author                                                          */
/*                                                                            */
/*   Description                                                              */
/*                                                                            */
/* ========================================================================== */
#include "debug_api.h"


#include <sys/unistd.h>
#include "stm32f0xx_hal.h"

extern UART_HandleTypeDef huart1;

int _write(int file, char *data, int length)
{
    HAL_StatusTypeDef status;

    (void)file;

    status = HAL_UART_Transmit(
        &huart1,
        (uint8_t *)data,
        (uint16_t)length,
        100U
    );

    if (status != HAL_OK)
    {
        return -1;
    }

    return length;
}

/*EOF*/

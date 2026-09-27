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
#include "fifo_app.h"
#include "error_api.h"

extern UART_HandleTypeDef huart2;

s16 dbg_trace_uart_transmit(char *data, int length);

#if (_DEBUG_TRACE_MODE == _DBG_MODE_INDIRECT)
#define _DBG_TRACE_FIFO_DEPTH 10
static fifo_t debug_trace_fifo;
static U8 dbg_fifo_buffer[_DBG_TRACE_FIFO_DEPTH * sizeof(t_Trace)];
#endif //_DEBUG_TRACE_MODE

void debug_trace_init(void)
{
#if (_DEBUG_TRACE_MODE == _DBG_MODE_INDIRECT)
    if (fifo_init(&debug_trace_fifo,
                  dbg_fifo_buffer,
                  _DBG_TRACE_FIFO_DEPTH,
                  sizeof(t_Trace)) != false)
    {
        APP_ERROR_HANDLER(_ERR_DBG_FIFO_INIT_FAILED);
        return;
    }
#endif //_DEBUG_TRACE_MODE
}

/**
  * @brief add element in fifo
  * @param sTrace -> new event
  * @note
  * @retval
  */
void dbg_trace_producteur(char *data, int length)
{
    t_Trace sTrace = {0};
    sTrace.length = length;
    sTrace.data = malloc(sTrace.length+1);
    memset(sTrace.data,0,sTrace.length);
    memcpy(sTrace.data,data,sTrace.length);
    if (fifo_write(&debug_trace_fifo, &sTrace) != FIFO_OK)
    {
        APP_ERROR_HANDLER(_ERR_SCHEDULER_PROD_FAILED);
    }
}

/**
  * @brief read element from fifo
  * @param sTrace -> new event
  * @note
  * @retval
  */
s16 dbg_trace_consommateur(void)
{
#if (_DEBUG_TRACE_MODE == _DBG_MODE_INDIRECT)
    t_Trace sTrace = {0};

    if (fifo_read(&debug_trace_fifo, &sTrace) == FIFO_OK)
    {
        s16 s16Result = dbg_trace_uart_transmit(sTrace.data,sTrace.length);
        if(sTrace.data != NULL)
        {
            free(sTrace.data);
            sTrace.data = NULL;
        }
        return s16Result;
    }
#endif //_DEBUG_TRACE_MODE
    return -2;
}

/**
  * @brief send element to uart
  * @param sTrace -> new event
  * @note
  * @retval
  */
s16 dbg_trace_uart_transmit(char *data, int length)
{
    HAL_StatusTypeDef status;

    status = HAL_UART_Transmit(
        &huart2,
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

int _write(int file, char *data, int length)
{
#if (_DEBUG_TRACE_MODE == _DBG_MODE_DIRECT)
    HAL_StatusTypeDef status;

    (void)file;

    return dbg_trace_uart_transmit(data,length);

#else if (_DEBUG_TRACE_MODE == _DBG_MODE_INDIRECT)
    (void)file;
    dbg_trace_producteur(data,length);
    return length;
#endif //_DEBUG_TRACE_MODE
}

/*EOF*/

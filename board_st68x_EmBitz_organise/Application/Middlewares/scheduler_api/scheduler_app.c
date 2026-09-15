/**
  ******************************************************************************
	* @note 	scheduler_app.c
  * @author  (c) 2022 CC
  * @brief   scheduler manager for application
  *
  @verbatim
  ==============================================================================
                     ##### How to use this driver #####
  ==============================================================================
    // Not Used
  @endverbatim
  ******************************************************************************
  * @attention
  * // Not Used
  ******************************************************************************
  */

#include "scheduler_app.h"
#include "fifo_app.h"
#include "error_api.h"
#include "debug_api.h"

sys_task_t *sys_task_array_p[_MAIN_SYS_TASK_MAX_NBR]={NULL};

static fifo_t main_sys_fifo;

/*
 * Buffers used by FIFO_IMPL_MUTEX.
 * They are ignored automatically by FIFO_IMPL_QUEUE.
 */
static U8 main_sys_fifo_buffer[_MAIN_SYS_FIFO_DEPTH * sizeof(U8)];

/**
  * @brief check if a event is flaged
  * @param
  * @note
  * @retval
  */
U8 all_sys_consommateur(void)
{
    U8 u8NewMsg = _MSG_NOTHING;

    if (fifo_read(&main_sys_fifo, &u8NewMsg) == FIFO_OK)
    {
        return u8NewMsg;
    }

    return _MSG_NOTHING;
}

/**
  * @brief init all scheduler parameters
  * @param
  * @note
  * @retval
  */
void scheduler_init(void)
{
    if (fifo_init(&main_sys_fifo,
                  main_sys_fifo_buffer,
                  _MAIN_SYS_FIFO_DEPTH,
                  sizeof(U8)) != false)
    {
        APP_ERROR_HANDLER(_ERR_SCHEDULER_INIT_FAILED);
        return;
    }
    PRINTF_DBG("scheduler_init() OK!\n\p");
}
/**
  * @brief increment Ticks
  * @param
  * @note
  * @retval
  */
void main_scheduler_ticks_event(void)
{
    static U8 u8LocalCount = _SCHEDULER_TICKS_STEP_MS;

    u8LocalCount--;
    if(u8LocalCount==0)
    {
        _MSG_FROM_IT(_MSG_OSTIMER_ACTION);
        u8LocalCount = _SCHEDULER_TICKS_STEP_MS;
    }
}
/**
  * @brief create and launch a task managed by the scheduler
  * @param
  * @note
  * @retval
  */
void main_sys_task_create(sys_task_t *sys_task_p)
{
	static U8 u8TaskIndex;
	for(u8TaskIndex=0;u8TaskIndex<_MAIN_SYS_TASK_MAX_NBR;u8TaskIndex++)
	{
		if(sys_task_array_p[u8TaskIndex]==NULL)
		{
			sys_task_array_p[u8TaskIndex] = sys_task_p;
			sys_task_array_p[u8TaskIndex]->u16Timer = sys_task_array_p[u8TaskIndex]->u16Reload;
			return; //T�che cr�e
		}
	}
	while(1); // Pb de cr�ation
}
/**
  * @brief scheduler timer manager
  * @param
  * @note
  * @retval
  */
void main_sys_task_timer(void)
{
	static U8 u8TaskIndex;
	for(u8TaskIndex=0;u8TaskIndex<_MAIN_SYS_TASK_MAX_NBR;u8TaskIndex++)
	{
		if((sys_task_array_p[u8TaskIndex]!=NULL)&&(sys_task_array_p[u8TaskIndex]->bFastTask==false))
		{
			if(sys_task_array_p[u8TaskIndex]->u16Timer)
			{
				sys_task_array_p[u8TaskIndex]->u16Timer--;
			}
		}
	}
}
/**
  * @brief check if a task need to be executed
  * @param
  * @note Ticks is 10ms
  * @retval
  */
void main_sys_task_scheduler(void)
{
	static U8 u8TaskIndex;

	for(u8TaskIndex=0;u8TaskIndex<_MAIN_SYS_TASK_MAX_NBR;u8TaskIndex++)
	{
		if((sys_task_array_p[u8TaskIndex]!=NULL)&&(sys_task_array_p[u8TaskIndex]->bFastTask==false))
		{
			if(sys_task_array_p[u8TaskIndex]->u16Timer==0)
			{
				sys_task_array_p[u8TaskIndex]->u16Timer = sys_task_array_p[u8TaskIndex]->u16Reload;
				sys_task_array_p[u8TaskIndex]->CallBack_p(NULL);
			}
		}
	}
}
/**
  * @brief check if a task need to be executed
  * @param
  * @note Ticks is 1ms
  * @retval
  */
void main_sys_fast_task_scheduler(void)
{
	static U8 u8TaskIndex;
	for(u8TaskIndex=0;u8TaskIndex<_MAIN_SYS_TASK_MAX_NBR;u8TaskIndex++)
	{
		if((sys_task_array_p[u8TaskIndex]!=NULL)&&(sys_task_array_p[u8TaskIndex]->bFastTask==true))
		{
			if(sys_task_array_p[u8TaskIndex]->u16Timer)
			{
				sys_task_array_p[u8TaskIndex]->u16Timer--;
				if(sys_task_array_p[u8TaskIndex]->u16Timer==0)
				{
					sys_task_array_p[u8TaskIndex]->u16Timer = sys_task_array_p[u8TaskIndex]->u16Reload;
					sys_task_array_p[u8TaskIndex]->CallBack_p(NULL);
				}
			}
		}
	}
}

/**
  * @brief set a flag (msg)
  * @param u8Msg -> new message
  * @note message from fct from no IT subroutine
  * @retval
  */
void main_sys_producteur(U8 u8Msg)
{
    if (fifo_write(&main_sys_fifo, &u8Msg) != FIFO_OK)
    {
        APP_ERROR_HANDLER(_ERR_SCHEDULER_PROD_FAILED);
    }
}

/**
 * @brief Dépose un message dans la FIFO principale depuis une interruption.
 *
 * @param u8Msg Nouveau message à déposer.
 *
 * @note Compatible avec :
 *       - FIFO_IMPL_BAREMETAL
 *       - FIFO_IMPL_QUEUE sous FreeRTOS
 *
 *       En mode FreeRTOS Queue, le réveil et le changement éventuel
 *       de tâche sont gérés par fifo_write_from_isr().
 *
 * @retval Aucun.
 */
void interrupt_sys_producteur(U8 u8Msg)
{
    int ret;

    ret = fifo_write_from_isr(&main_sys_fifo, &u8Msg);

    if (ret != FIFO_OK)
    {
        APP_ERROR_HANDLER(_ERR_SCHEDULER_INT_PROD_FAILED);
    }
}

/*EOF*/

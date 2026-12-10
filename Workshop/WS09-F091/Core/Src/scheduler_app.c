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

//Liste de pointeur sur une structure "sys_task_t"
sys_task_t *sys_task_array_p[_MAIN_SYS_TASK_MAX_NBR]={NULL};
/* Un bit en attente par type de message. */
static volatile SchEvtMsg_e pending_messages;
static U8 *sys_ent_buffer_p=NULL;
fifo_t main_sys_event_fifo={0};
static U32 fifo_rejected;

U8 all_sys_consommateur(void)
{
    U8 message;
    if (fifo_read(&main_sys_event_fifo, &message) != FIFO_OK)
    {
    	return _MSG_NOTHING;
    }
    return message;
}

void main_sys_producteur(U8 message)
{
    if (message <= _MSG_OSTIMER_ACTION || message >= _MSG_LAST_ALLOWED)
    {
        return;
    }

    if (fifo_write(&main_sys_event_fifo, &message) != FIFO_OK)
    {
        ++fifo_rejected;
    };
}
/**
  * @brief init all scheduler parameters
  * @param
  * @note
  * @retval
  */
void scheduler_init(void)
{
	//Init de la structure
	memset(sys_task_array_p, 0, sizeof(sys_task_array_p));
	U8 u8Err=fifo_init(&main_sys_event_fifo,sys_ent_buffer_p,_MAIN_SYS_EVENT_BUFFER_DEPTH,sizeof(SchEvtMsg_e));
	if(u8Err!=FIFO_OK)
	{
		printf("scheduler_init: pb! %d\r\n",u8Err);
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
			return; //Tâche crée avec succés
		}
	}
	while(1); // Pb de création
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
		if((sys_task_array_p[u8TaskIndex]!=NULL))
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
		if((sys_task_array_p[u8TaskIndex]!=NULL))
		{
			if(sys_task_array_p[u8TaskIndex]->u16Timer==0)
			{
				sys_task_array_p[u8TaskIndex]->u16Timer = sys_task_array_p[u8TaskIndex]->u16Reload;
				sys_task_array_p[u8TaskIndex]->CallBack_p(NULL);
			}
		}
	}
}
/*EOF*/

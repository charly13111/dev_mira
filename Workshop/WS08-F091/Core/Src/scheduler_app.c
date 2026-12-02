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

//Liste de pointeur sur une structure "sys_task_t"
sys_task_t *sys_task_array_p[_MAIN_SYS_TASK_MAX_NBR]={NULL};
static SchEvtMsg_e sSchEvtMsg=_MSG_NOTHING;

U8 all_sys_consommateur(void)
{
    U8 u8LastMsg = (U8)sSchEvtMsg;
    sSchEvtMsg=_MSG_NOTHING;
	return u8LastMsg;
}

void main_sys_producteur(U8 message)
{
	sSchEvtMsg = (SchEvtMsg_e)message;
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

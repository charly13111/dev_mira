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
/* Un bit en attente par type de message. */
static volatile uint32_t pending_messages;

_Static_assert(_MSG_LAST_ALLOWED <= 32, "Le masque accepte jusqu'à 32 identifiants");

U8 all_sys_consommateur(void)
{
    if (pending_messages == 0U)
    {
        return _MSG_NOTHING;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    U8 message = _MSG_NOTHING;
    for (U8 candidate = _MSG_NOTHING + 1U; candidate < _MSG_LAST_ALLOWED; ++candidate)
    {
        uint32_t flag = UINT32_C(1) << candidate;
        if ((pending_messages & flag) != 0U)
        {
            pending_messages &= ~flag;
            message = candidate;
            break;
        }
    }
    __set_PRIMASK(primask);
    return message;
}

void main_sys_producteur(U8 message)
{
    if (message == _MSG_NOTHING || message >= _MSG_LAST_ALLOWED)
    {
        return;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    pending_messages |= UINT32_C(1) << message;
    __set_PRIMASK(primask);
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

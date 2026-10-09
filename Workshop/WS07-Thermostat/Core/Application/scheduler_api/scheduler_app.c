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

/**
  * @brief init all scheduler parameters
  * @param
  * @note
  * @retval
  */
void scheduler_init(void)
{
	//Init de la structure
	memset(sys_task_array_p,(int)NULL,sizeof(sys_task_array_p));
}

/*EOF*/

#ifndef __SCHEDULER_API_
#define __SCHEDULER_API_

#include "GenericTypeDefs.h"

#define _MAIN_SYS_TASK_MAX_NBR 10

//Task List
typedef struct
{
	U16 u16Timer;
	U16 u16Reload;
	type_CallBack_p CallBack_p;
} sys_task_t;

extern void scheduler_init(void);
extern void main_sys_task_create(sys_task_t *sys_task_p);
extern void main_sys_task_timer(void);
extern void main_sys_task_scheduler(void);

#endif //__SCHEDULER_API_

/*EOF*/

#ifndef __SCHEDULER_API_
#define __SCHEDULER_API_

#include "GenericTypeDefs.h"

#define _MAIN_SYS_TASK_MAX_NBR 10
#define _SCHEDULER_TICKS_STEP_MS 10U
#define _SCHEDULER_50_MS ((1000/_SCHEDULER_TICKS_STEP_MS)/20)
#define _SCHEDULER_200_MS ((1000/_SCHEDULER_TICKS_STEP_MS)/5)
#define _SCHEDULER_1_SEC ((1000/_SCHEDULER_TICKS_STEP_MS))

#define _MAIN_SYS_EVENT_BUFFER_DEPTH 10

//Msg list
typedef enum
{
  _MSG_NOTHING=0,
  _MSG_OSTIMER_ACTION,
  _MSG_DSP_ACTION,
  _MSG_SECOND_EVT,
  _MSG_MINUTE_EVT,
  _MSG_HOURLY_EVT,
  _MSG_DAILY_EVT,
  _MSG_WEEKLY_EVT,
  _MSG_LONG_EVT,
  _MSG_ADC_EOC,
  _MSG_MCU_REBOOT,
  _MSG_MCU_REBOOT_DELAYED,
  _MSG_EE_SAVE_ALL,
  _MSG_BP_PRESSED,
  _MSG_BP_RELAXED,
  _MSG_LAST_ALLOWED
} SchEvtMsg_e;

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
extern void main_sys_producteur(U8 u8Msg);
extern U8 all_sys_consommateur(void);

#define _MSG_NOTIFY(X) main_sys_producteur(X)

#endif //__SCHEDULER_API_

/*EOF*/

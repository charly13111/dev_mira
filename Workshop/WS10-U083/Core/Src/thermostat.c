#include "thermostat.h"
#include "scheduler_app.h"
#include "thermostat_settings.h"

void PID_Reg_Task(void *arg_p);

static sys_task_t pid_reg_tsk= {0,(U16)(_SCHEDULER_1_SEC),(type_CallBack_p)PID_Reg_Task};

void thermo_app_init(void)
{
    main_sys_task_create(&pid_reg_tsk); // Cr�ation de la t�che PID
    memset(&sThermo_EEPROM,0,sizeof(sThermo_EEPROM));
}

void PID_Reg_Task(void *arg_p)
{
	(void)arg_p;
}

/*EOF*/

#include "thermostat.h"
#include "scheduler_app.h"

void PID_Reg_Task(void);

static sys_task_t pid_reg_tsk= {0,(U16)(1000),(type_CallBack_p)PID_Reg_Task};

void thermo_app_init(void)
{
    main_sys_task_create(&pid_reg_tsk); // Cr�ation de la t�che PID
}

void PID_Reg_Task(void)
{

}

/*EOF*/

#include "thermostat.h"
#include "scheduler_app.h"

t_MEM_ThermoEE sMEM_ThermoEE={0};

void PID_Reg_Task(void);

static sys_task_t pid_reg_tsk= {false,0,(U16)(1000/_SCHEDULER_TICKS_STEP_MS),(type_CallBack_p)PID_Reg_Task};

void thermo_app_init(void)
{
    // Init du thermostat
    memset(&sMEM_ThermoEE,0,sizeof(sMEM_ThermoEE));

    main_sys_task_create(&pid_reg_tsk); // Création de la tâche PID
}

void PID_Reg_Task(void)
{
    //
    output_toggle(WSIO_TP0);
}

/*EOF*/

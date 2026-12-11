#include "application.h"
#include "scheduler_app.h"
#include "thermostat.h"
#include "board_app.h"
#include <inttypes.h>
#include <stdio.h>

static uint32_t last_tick;
/* Dernières valeurs lues par l’application, visibles au débogueur. */
static volatile uint16_t adc_last_values[BOARD_ADC_CHANNEL_COUNT];
t_Time sTimeNow;

/**
  * @brief Every seconde Task
  * @param
  * @note called every second
  * @retval
  */
void One_Sec_Task(void *arg_p)
{
	(void)arg_p;
	main_sys_producteur(_MSG_SECOND_EVT);
}
/**
  * @brief Time manager
  * @param
  * @note called every second
  * @retval
  */
void SYS_Time_Update(void)
{
  //Mise   jour des secondes

  _WS_ENTER(2);
	sTimeNow.Secondes++;
  if(sTimeNow.Secondes == 60)
  {
    sTimeNow.Secondes=0;
    //Mise   jour des minutes
    sTimeNow.Minutes++;
    if(sTimeNow.Minutes == 60)
    {
      sTimeNow.Minutes=0;
      //Mise   jour des heures
      sTimeNow.Heures++;
      if(sTimeNow.Heures == 24)
      {
        _MSG_NOTIFY(_MSG_DAILY_EVT);

        sTimeNow.Heures = 0;
        //Mise   jour du jour de la semaines
        if(sTimeNow.Jour==_DIMANCHE)
        {
          sTimeNow.Jour = _LUNDI;

          _MSG_NOTIFY(_MSG_WEEKLY_EVT);
        }
        else
          sTimeNow.Jour++;
       }
       _MSG_NOTIFY(_MSG_HOURLY_EVT);
     }
    _MSG_NOTIFY(_MSG_MINUTE_EVT);
  }
}
/**
  * @brief init all app features
  * @param
  * @note
  * @retval
  */
void application_init(void)
{
    /* Initialisation de la logique applicative du thermostat. */
	board_init();
	scheduler_init();
	thermo_app_init();

	/* après scheduler_init() */
	last_tick = HAL_GetTick();

	static sys_task_t one_sec_tsk= {0,(U16)(_SCHEDULER_1_SEC),(type_CallBack_p)One_Sec_Task}; // !!! important que cela soit en static si dans une fct !!!
	main_sys_task_create(&one_sec_tsk); // Création d'une tâche de période 1 Seconde
    board_adc_start();
}
/**
  * @brief main app process
  * @param
  * @note
  * @retval
  */
void application_process(void)
{
    switch (all_sys_consommateur())
    {
        case _MSG_OSTIMER_ACTION:
        {
            const uint32_t now = HAL_GetTick();
            while ((uint32_t)(now - last_tick) >= _SCHEDULER_TICKS_STEP_MS)
            {
                last_tick += _SCHEDULER_TICKS_STEP_MS;
                main_sys_task_timer();
                main_sys_task_scheduler();
            }
            board_polling();
            break;
        }
		case _MSG_SECOND_EVT:
			SYS_Time_Update();
			break;
		case _MSG_MINUTE_EVT:
			_NOP();
			break;
		case _MSG_HOURLY_EVT:
			break;
		case _MSG_DAILY_EVT:
			break;
		case _MSG_WEEKLY_EVT:
			break;
        case _MSG_ADC_EOC:
            for (uint32_t channel = 0; channel < BOARD_ADC_CHANNEL_COUNT; ++channel)
            {
                adc_last_values[channel] = board_adc_get_value(channel);
            }
            break;
		case _MSG_MCU_REBOOT:
			break;
		case _MSG_EE_SAVE_ALL:
			break;
		case _MSG_BP_PRESSED:
			printf("pressed;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;\r\n");
			break;
		case _MSG_BP_RELAXED:
			printf("relaxed\r\n");
			break;
		case _MSG_NOTHING:
			printf_consommateur();
			break;
		default :
			break;
	}
}
	/*EOF*/

#include "application.h"
#include "scheduler_app.h"
#include "thermostat.h"

t_Time sTimeNow;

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
void application_init(void)
{
    /* Initialisation de la logique applicative du thermostat. */
    debug_trace_init();
    scheduler_init();
    thermo_app_init();
}

void app_display_time(void)
{
    const char *jour_semaine[]={"Lundi","Mardi","Mercredi","Jeudi","Vendredi","Samedi","Dimanche"};
    //Assert du jour pour ne pas occasionner des débordement mémoire
    if(sTimeNow.Jour>=_LUNDI && sTimeNow.Jour<=_DIMANCHE)
    {
        PRINTF_DBG("j:%s h:%d:%d:%d!\n\r",jour_semaine[sTimeNow.Jour],sTimeNow.Heures,sTimeNow.Minutes,sTimeNow.Secondes);
    }

}

void application_process(void)
{
    /* Traitement cooperatif appele en continu depuis main(). */
    static U32 u32TicksCounter=0;
    U8 u8NewMsg;
    extern U8 all_sys_consommateur(void);
    u8NewMsg = all_sys_consommateur();
    switch(u8NewMsg)
    {
        case _MSG_OSTIMER_ACTION:
            u32TicksCounter++;
            if(u32TicksCounter>=(1000L/_SCHEDULER_TICKS_STEP_MS))
            {
                u32TicksCounter=0;
                _MSG_NOTIFY(_MSG_SECOND_EVT);
            }
            //output_toggle(WSIO_TP0);
            break;
        case _MSG_SECOND_EVT:
            SYS_Time_Update();
            //output_high(WSIO_TP0);
                app_display_time();
            //output_low(WSIO_TP0);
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
            break;
        case _MSG_MCU_REBOOT:
            break;
        case _MSG_EE_SAVE_ALL:
            break;
        case _MSG_NOTHING:
            //Quand on a le temps
            dbg_trace_consommateur();
            main_sys_task_scheduler(); // Appel des tâches
            break;
        default :
            break;
    }
}

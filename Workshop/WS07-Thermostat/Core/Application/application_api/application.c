#include <board_app.h>
#include "application.h"
#include "scheduler_app.h"
#include "thermostat.h"
#include "board_app.h"

static uint32_t last_tick;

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
}
/**
  * @brief main app process
  * @param
  * @note
  * @retval
  */
void application_process(void)
{
	uint32_t now = HAL_GetTick();
	if ((uint32_t)(now - last_tick) >= _SCHEDULER_TICKS_STEP_MS)
	{
	  last_tick = now;
	  main_sys_task_timer();
	}
	main_sys_task_scheduler();
	board_polling();
}

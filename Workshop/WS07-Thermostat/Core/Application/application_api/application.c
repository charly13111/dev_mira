#include <board_app.h>
#include "application.h"
#include "scheduler_app.h"
#include "thermostat.h"
#include "board_app.h"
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
}
/**
  * @brief main app process
  * @param
  * @note
  * @retval
  */
void application_process(void)
{
	board_polling();
}

#include "main.h"
#include "board_app.h"
#include "scheduler_app.h"

extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim6;
extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_adc1;

/**
  * @brief for "printf"
  * @param
  * @note
  * @retval
  */
int __io_putchar(int ch)
{
    uint8_t byte = (uint8_t)ch;

    if (HAL_UART_Transmit(&huart2, &byte, 1U, 10U) != HAL_OK)
    {
        return EOF;
    }
    return ch;
}
/**
  * @brief init all board HW
  * @param
  * @note
  * @retval
  */
void board_init(void)
{
	//Hello !
	printf("Workshop08 NUCLEO-U083RC\r\n");
}
/**
  * @brief board polling process
  * @param
  * @note
  * @retval
  */
// Appelé à chaque traitement de _MSG_OSTIMER_ACTION.
#define _BP_HYSTERESIS_VALUE 100
void board_polling(void)
{
	//LED management
	static U32 u32LedCounter=0;
	u32LedCounter++;
	if(!(u32LedCounter%100))
	{
		output_toggle(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
	}
	//BP management
	static U32 u32LocalBPcounter=0;
	if(input_state(B1_USER_GPIO_Port,B1_USER_Pin)==0)
	{
		if(u32LocalBPcounter<_BP_HYSTERESIS_VALUE)
		{
			u32LocalBPcounter++;
			if(u32LocalBPcounter>3)
			{
				//appui détecté
				u32LocalBPcounter=_BP_HYSTERESIS_VALUE;
				_MSG_NOTIFY(_MSG_BP_PRESSED);
			}
		}
	}
	else
	{
		if(u32LocalBPcounter>=_BP_HYSTERESIS_VALUE)
		{
			u32LocalBPcounter++;
			if(u32LocalBPcounter>(_BP_HYSTERESIS_VALUE+3))
			{
				//relâchement détecté
				u32LocalBPcounter=0;
				_MSG_NOTIFY(_MSG_BP_RELAXED);
			}
		}
	}
}

void board_activity_toggle(void)
{
    HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
}

/*EOF*/

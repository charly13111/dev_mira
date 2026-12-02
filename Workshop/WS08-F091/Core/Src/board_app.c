#include "main.h"
#include "board_app.h"
#include "scheduler_app.h"

extern ADC_HandleTypeDef hadc;
extern TIM_HandleTypeDef htim3;
extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_adc;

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
	printf("Workshop08 NUCLEO-F091RC\r\n");
}
/**
  * @brief board polling process
  * @param
  * @note
  * @retval
  */
//Toutes les 10ms
#define _BP_HYSTERESIS_VALUE 100
void board_polling(void)
{
	//LED management
	static U32 u32LedCounter=0;
	u32LedCounter++;
	if(!(u32LedCounter%100))
	{
		output_toggle(LD2_GPIO_Port, LD2_Pin);
	}
	//BP management
	static U32 u32LocalBPcounter=0;
	if(input_state(B1_GPIO_Port,B1_Pin)==0)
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
    HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
}

/*EOF*/

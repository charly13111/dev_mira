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
    static const char banner[] = "Workshop08 NUCLEO-U083RC\r\n";
    if (HAL_UART_Transmit(&huart2, (const uint8_t *)banner, sizeof(banner) - 1U, 100U) != HAL_OK)
    {
        Error_Handler();
    }
}
/**
  * @brief board polling process
  * @param
  * @note
  * @retval
  */
void board_polling(void)
{

}

void board_activity_toggle(void)
{
    HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
}

/*EOF*/

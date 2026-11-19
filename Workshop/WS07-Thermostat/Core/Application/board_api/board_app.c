#include "main.h"
#include "board_app.h"

/**
  * @brief init all board HW
  * @param
  * @note
  * @retval
  */
void board_init(void)
{
  printf("Welcome to STM32 world !\n\r");
}
/**
  * @brief board polling process
  * @param
  * @note
  * @retval
  */
void board_polling(void)
{
#if (_ADC_EOC_MODE == _ADC_EOC_POLLING)
	extern ADC_HandleTypeDef hadc1;
//ADC polling
	HAL_ADC_Start(&hadc1);

	while (__HAL_ADC_GET_FLAG(&hadc1, ADC_FLAG_EOS) == RESET)
	{
	    if (__HAL_ADC_GET_FLAG(&hadc1, ADC_FLAG_EOC))
	    {
	        uint16_t val = HAL_ADC_GetValue(&hadc1);

	        //@TOD0: traiter la valeur
	        val = val;
	    }
	}
#endif //_ADC_EOC_MODE
}
#if (_ADC_EOC_MODE == _ADC_EOC_IT)
#define ADC_NB_CH 3

volatile uint16_t adc_buf[ADC_NB_CH];
volatile uint8_t adc_idx = 0;
volatile uint8_t adc_seq_ready = 0;

extern ADC_HandleTypeDef hadc1;

void ADC_StartSequence(void)
{
    adc_idx = 0;
    adc_seq_ready = 0;

    HAL_ADC_Start_IT(&hadc1);
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    adc_buf[adc_idx++] = HAL_ADC_GetValue(hadc); // !!! la conversion de chaque canaux n'est pas bufferisé !!!
    // !!! pas possible avec ce STM32 d'utiliser le scan des canaux et les IT !!!
    // !!! on privilégiera l'utilisation de la DMA !!!

    if (__HAL_ADC_GET_FLAG(hadc, ADC_FLAG_EOS))
    {
        adc_seq_ready = 1;      // séquence complète
        adc_idx = 0;
    }
}
#endif //_ADC_EOC_MODE
/*EOF*/

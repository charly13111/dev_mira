#include "main.h"
#include "board_app.h"
#include "scheduler_app.h"
#include "stm32u0xx_ll_dma.h"

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_adc1;

/* Ordre des rangs U083 : IN0, IN4, IN5, IN1, IN8. */
static volatile uint16_t adc_dma_buffer[BOARD_ADC_CHANNEL_COUNT];
static volatile uint16_t adc_values[BOARD_ADC_CHANNEL_COUNT];
static volatile uint8_t adc_started;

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

/* 1. Démarrer l’ADC en continu et le DMA circulaire une seule fois. */
void board_adc_start(void)
{
    if (HAL_ADCEx_Calibration_Start(&hadc1) != HAL_OK ||
        HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_dma_buffer, BOARD_ADC_CHANNEL_COUNT) != HAL_OK)
    {
        Error_Handler();
    }

    /* HAL_ADC_Start_DMA arme les interruptions DMA. Ici, SysTick scrute TC1. */
    __HAL_DMA_DISABLE_IT(&hdma_adc1, DMA_IT_TC | DMA_IT_HT | DMA_IT_TE);
    adc_started = 1U;
}

void board_adc_poll(void)
{
    /* 2. Vérifier et acquitter la fin de transfert. */
    if (!adc_started || !LL_DMA_IsActiveFlag_TC1(DMA1))
    {
        return;
    }
    LL_DMA_ClearFlag_TC1(DMA1);

    /* 3. Mettre les dernières valeurs à disposition, puis publier le message. */
    for (uint32_t channel = 0; channel < BOARD_ADC_CHANNEL_COUNT; ++channel)
    {
        adc_values[channel] = adc_dma_buffer[channel];
    }
    main_sys_producteur(_MSG_ADC_EOC);
}

/* 4. Lire une voie depuis l’application. */
uint16_t board_adc_get_value(uint32_t channel)
{
    return channel < BOARD_ADC_CHANNEL_COUNT ? adc_values[channel] : 0U;
}

/*EOF*/

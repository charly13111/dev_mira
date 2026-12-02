#include "main.h"
#include "board_app.h"
#include "scheduler_app.h"
#include "stm32u0xx_ll_adc.h"
#include "stm32u0xx_ll_dma.h"

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_adc1;

/* Ordre des rangs U083 : IN0, IN4, IN5, IN1, IN8. */
static volatile uint16_t adc_dma_buffer[BOARD_ADC_CHANNEL_COUNT];
static volatile uint16_t adc_values[BOARD_ADC_CHANNEL_COUNT];
static volatile uint8_t adc_started;
/* Compteurs cumulés depuis le démarrage, visibles au débogueur. */
static volatile uint32_t adc_overrun_count=0;
static volatile uint32_t dma_transfer_error_count=0;
static volatile uint32_t adc_dma_sample_cnt=0;
static volatile uint32_t adc_get_sample_cnt=0;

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
	//ADC error management
	static U32 u32LocalAdcErrCounter=0;
	u32LocalAdcErrCounter++;
	if(!(u32LocalAdcErrCounter%100))
	{
		if(adc_dma_sample_cnt>adc_get_sample_cnt)
		{
			if((adc_dma_sample_cnt-adc_get_sample_cnt)>BOARD_ADC_CHANNEL_COUNT)
			{
				//pb !!!
				printf("!\r\n");
				adc_get_sample_cnt=adc_dma_sample_cnt;
			}
		}
		else
		{
			if((adc_get_sample_cnt-adc_dma_sample_cnt)>BOARD_ADC_CHANNEL_COUNT)
			{
				// pb! normalement jamais présent !!!
				printf("?\r\n");
				adc_get_sample_cnt=adc_dma_sample_cnt;
			}
		}
		{
			static U32 dma_transfer_error_count_prev = 0;
			static U32 adc_overrun_count_prev = 0;
			if(dma_transfer_error_count_prev!=dma_transfer_error_count)
			{
				printf("dma_error\r\n");
				dma_transfer_error_count_prev = dma_transfer_error_count;
			}
			if(adc_overrun_count_prev!=adc_overrun_count)
			{
				printf("adc_overrun\r\n");
				adc_overrun_count_prev = adc_overrun_count;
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
    if (!adc_started)
    {
        return;
    }

    /* TE1 reste à scruter, car le canal DMA ne déclenche pas d’interruption. */
    if (LL_DMA_IsActiveFlag_TE1(DMA1))
    {
        LL_DMA_ClearFlag_TE1(DMA1);
        LL_DMA_ClearFlag_TC1(DMA1);
        ++dma_transfer_error_count;
        adc_started = 0U;

        /* Le canal DMA s’arrête sur erreur. Arrêter aussi les conversions.
           La commande LL lance l’arrêt sans attendre dans SysTick. */
        __HAL_ADC_DISABLE_IT(&hadc1, ADC_IT_OVR);
        if (LL_ADC_REG_IsConversionOngoing(ADC1))
        {
            LL_ADC_REG_StopConversion(ADC1);
        }
        return;
    }

    /* 2. Vérifier et acquitter la fin de transfert.
       Un buffer circulaire réutilisé normalement ne signale pas une erreur. */
    if (!LL_DMA_IsActiveFlag_TC1(DMA1))
    {
        return;
    }
    LL_DMA_ClearFlag_TC1(DMA1);

    /* 3. Mettre les dernières valeurs à disposition, puis publier le message. */
    for (uint32_t channel = 0; channel < BOARD_ADC_CHANNEL_COUNT; ++channel)
    {
        adc_values[channel] = adc_dma_buffer[channel];
        adc_dma_sample_cnt++;
    }
    main_sys_producteur(_MSG_ADC_EOC);
}

void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *adc)
{
    /* OVR : une conversion se termine avant que le DMA lise la précédente.
       HAL_ADC_IRQHandler() acquitte OVR avant d’appeler ce callback. */
    if (adc->Instance == ADC1 && (HAL_ADC_GetError(adc) & HAL_ADC_ERROR_OVR) != 0U)
    {
        ++adc_overrun_count;
    }
}

/* 4. Lire une voie depuis l’application. */
uint16_t board_adc_get_value(uint32_t channel)
{
	adc_get_sample_cnt++;
	return channel < BOARD_ADC_CHANNEL_COUNT ? adc_values[channel] : 0U;
}

/*EOF*/

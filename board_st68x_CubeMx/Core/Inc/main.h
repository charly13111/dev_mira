/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define WSIO_DET_CZ_Pin GPIO_PIN_13
#define WSIO_DET_CZ_GPIO_Port GPIOC
#define BP_OK_Pin GPIO_PIN_0
#define BP_OK_GPIO_Port GPIOF
#define BP_MA_Pin GPIO_PIN_1
#define BP_MA_GPIO_Port GPIOF
#define AN_PILOT_Pin GPIO_PIN_0
#define AN_PILOT_GPIO_Port GPIOA
#define AN_CASE_T_Pin GPIO_PIN_1
#define AN_CASE_T_GPIO_Port GPIOA
#define AN_AMB_T_Pin GPIO_PIN_2
#define AN_AMB_T_GPIO_Port GPIOA
#define AN_VAC_ELEM_Pin GPIO_PIN_3
#define AN_VAC_ELEM_GPIO_Port GPIOA
#define AN_DET_PRES_Pin GPIO_PIN_4
#define AN_DET_PRES_GPIO_Port GPIOA
#define COM1_Pin GPIO_PIN_5
#define COM1_GPIO_Port GPIOA
#define COM2_Pin GPIO_PIN_6
#define COM2_GPIO_Port GPIOA
#define BUZZER_PWM_Pin GPIO_PIN_7
#define BUZZER_PWM_GPIO_Port GPIOA
#define COM3_Pin GPIO_PIN_0
#define COM3_GPIO_Port GPIOB
#define SEG7_Pin GPIO_PIN_1
#define SEG7_GPIO_Port GPIOB
#define WSIO_TRIAC1_Pin GPIO_PIN_2
#define WSIO_TRIAC1_GPIO_Port GPIOB
#define SEG8_Pin GPIO_PIN_10
#define SEG8_GPIO_Port GPIOB
#define SEG9_Pin GPIO_PIN_11
#define SEG9_GPIO_Port GPIOB
#define WSIO_BACKLIGHT_Pin GPIO_PIN_12
#define WSIO_BACKLIGHT_GPIO_Port GPIOB
#define BP_MENU_Pin GPIO_PIN_13
#define BP_MENU_GPIO_Port GPIOB
#define SEG10_Pin GPIO_PIN_14
#define SEG10_GPIO_Port GPIOB
#define SEG11_Pin GPIO_PIN_15
#define SEG11_GPIO_Port GPIOB
#define SEG12_Pin GPIO_PIN_8
#define SEG12_GPIO_Port GPIOA
#define SEG1_Pin GPIO_PIN_9
#define SEG1_GPIO_Port GPIOA
#define SEG2_Pin GPIO_PIN_10
#define SEG2_GPIO_Port GPIOA
#define SEG3_Pin GPIO_PIN_11
#define SEG3_GPIO_Port GPIOA
#define BP_MOINS_Pin GPIO_PIN_12
#define BP_MOINS_GPIO_Port GPIOA
#define BP_Plus_Pin GPIO_PIN_15
#define BP_Plus_GPIO_Port GPIOA
#define COM4_Pin GPIO_PIN_3
#define COM4_GPIO_Port GPIOB
#define WSIO_BT_RST_Pin GPIO_PIN_4
#define WSIO_BT_RST_GPIO_Port GPIOB
#define SEG4_Pin GPIO_PIN_5
#define SEG4_GPIO_Port GPIOB
#define WSIO_TP0_Pin GPIO_PIN_11
#define WSIO_TP0_GPIO_Port GPIOF
#define SEG5_Pin GPIO_PIN_8
#define SEG5_GPIO_Port GPIOB
#define SEG6_Pin GPIO_PIN_9
#define SEG6_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

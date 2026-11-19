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
#include "stm32u0xx_hal.h"

#include "stm32u0xx_nucleo.h"
#include <stdio.h>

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define OSC32_IN_Pin GPIO_PIN_14
#define OSC32_IN_GPIO_Port GPIOC
#define OSC32_OUT_Pin GPIO_PIN_15
#define OSC32_OUT_GPIO_Port GPIOC
#define OSC_IN_Pin GPIO_PIN_0
#define OSC_IN_GPIO_Port GPIOF
#define OSC_OUT_Pin GPIO_PIN_1
#define OSC_OUT_GPIO_Port GPIOF
#define _vac_elem_Pin GPIO_PIN_0
#define _vac_elem_GPIO_Port GPIOC
#define _ambiant_Pin GPIO_PIN_1
#define _ambiant_GPIO_Port GPIOC
#define _pilot_Pin GPIO_PIN_0
#define _pilot_GPIO_Port GPIOA
#define _case_Pin GPIO_PIN_1
#define _case_GPIO_Port GPIOA
#define _det_pres_Pin GPIO_PIN_4
#define _det_pres_GPIO_Port GPIOA
#define _triac_Pin GPIO_PIN_2
#define _triac_GPIO_Port GPIOB
#define _bp_ok_Pin GPIO_PIN_12
#define _bp_ok_GPIO_Port GPIOB
#define _bp_menu_Pin GPIO_PIN_13
#define _bp_menu_GPIO_Port GPIOB
#define _bp_ma_Pin GPIO_PIN_14
#define _bp_ma_GPIO_Port GPIOB
#define _bp_up_Pin GPIO_PIN_11
#define _bp_up_GPIO_Port GPIOA
#define _bp_down_Pin GPIO_PIN_12
#define _bp_down_GPIO_Port GPIOA
#define SWDIO_Pin GPIO_PIN_13
#define SWDIO_GPIO_Port GPIOA
#define SWCLK_Pin GPIO_PIN_14
#define SWCLK_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

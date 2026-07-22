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
#include "stm32f4xx_hal.h"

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
#define LED_B_Pin GPIO_PIN_0
#define LED_B_GPIO_Port GPIOB
#define LED_R_Pin GPIO_PIN_1
#define LED_R_GPIO_Port GPIOB
#define INLA_Pin GPIO_PIN_13
#define INLA_GPIO_Port GPIOB
#define INLB_Pin GPIO_PIN_14
#define INLB_GPIO_Port GPIOB
#define INLC_Pin GPIO_PIN_15
#define INLC_GPIO_Port GPIOB
#define ENC_SCLK_Pin GPIO_PIN_6
#define ENC_SCLK_GPIO_Port GPIOC
#define ENC_MISO_Pin GPIO_PIN_7
#define ENC_MISO_GPIO_Port GPIOC
#define ENC_NSS_Pin GPIO_PIN_8
#define ENC_NSS_GPIO_Port GPIOC
#define DRV_NSS_Pin GPIO_PIN_9
#define DRV_NSS_GPIO_Port GPIOC
#define INHA_Pin GPIO_PIN_8
#define INHA_GPIO_Port GPIOA
#define INLBA9_Pin GPIO_PIN_9
#define INLBA9_GPIO_Port GPIOA
#define INLCA10_Pin GPIO_PIN_10
#define INLCA10_GPIO_Port GPIOA
#define DRV_SCLK_Pin GPIO_PIN_10
#define DRV_SCLK_GPIO_Port GPIOC
#define DRV_MISO_Pin GPIO_PIN_11
#define DRV_MISO_GPIO_Port GPIOC
#define DRV_MOSI_Pin GPIO_PIN_12
#define DRV_MOSI_GPIO_Port GPIOC
#define EN_GATE_Pin GPIO_PIN_5
#define EN_GATE_GPIO_Port GPIOB
#define FAULT_Pin GPIO_PIN_7
#define FAULT_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

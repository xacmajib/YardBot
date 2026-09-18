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
#define LEFT_CURRENT_Pin GPIO_PIN_0
#define LEFT_CURRENT_GPIO_Port GPIOC
#define RIGHT_CURRENT_Pin GPIO_PIN_1
#define RIGHT_CURRENT_GPIO_Port GPIOC
#define BATTERY_VOLTAGE_Pin GPIO_PIN_0
#define BATTERY_VOLTAGE_GPIO_Port GPIOA
#define DEBUG_TX_Pin GPIO_PIN_2
#define DEBUG_TX_GPIO_Port GPIOA
#define DEBUG_RX_Pin GPIO_PIN_3
#define DEBUG_RX_GPIO_Port GPIOA
#define STATUS_LED_Pin GPIO_PIN_5
#define STATUS_LED_GPIO_Port GPIOA
#define RAIN_N_Pin GPIO_PIN_4
#define RAIN_N_GPIO_Port GPIOC
#define LEFT_NFAULT_Pin GPIO_PIN_12
#define LEFT_NFAULT_GPIO_Port GPIOB
#define RIGHT_NFAULT_Pin GPIO_PIN_13
#define RIGHT_NFAULT_GPIO_Port GPIOB
#define LEFT_DIR_Pin GPIO_PIN_6
#define LEFT_DIR_GPIO_Port GPIOC
#define RIGHT_DIR_Pin GPIO_PIN_7
#define RIGHT_DIR_GPIO_Port GPIOC
#define MOTOR_ARM_Pin GPIO_PIN_8
#define MOTOR_ARM_GPIO_Port GPIOC
#define LEFT_PWM_Pin GPIO_PIN_8
#define LEFT_PWM_GPIO_Port GPIOA
#define RIGHT_PWM_Pin GPIO_PIN_9
#define RIGHT_PWM_GPIO_Port GPIOA
#define LEFT_ENC_A_Pin GPIO_PIN_4
#define LEFT_ENC_A_GPIO_Port GPIOB
#define LEFT_ENC_B_Pin GPIO_PIN_5
#define LEFT_ENC_B_GPIO_Port GPIOB
#define RIGHT_ENC_A_Pin GPIO_PIN_6
#define RIGHT_ENC_A_GPIO_Port GPIOB
#define RIGHT_ENC_B_Pin GPIO_PIN_7
#define RIGHT_ENC_B_GPIO_Port GPIOB
#define DISTANCE_SCL_Pin GPIO_PIN_8
#define DISTANCE_SCL_GPIO_Port GPIOB
#define DISTANCE_SDA_Pin GPIO_PIN_9
#define DISTANCE_SDA_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

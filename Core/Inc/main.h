/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Test_led_Pin GPIO_PIN_2
#define Test_led_GPIO_Port GPIOE
#define Test_led_2_Pin GPIO_PIN_3
#define Test_led_2_GPIO_Port GPIOE
#define Test_led_3_Pin GPIO_PIN_4
#define Test_led_3_GPIO_Port GPIOE
#define HAL_A_Pin GPIO_PIN_0
#define HAL_A_GPIO_Port GPIOA
#define CS_Pin GPIO_PIN_4
#define CS_GPIO_Port GPIOC
#define step_direction_Pin GPIO_PIN_12
#define step_direction_GPIO_Port GPIOE
#define step_enable_Pin GPIO_PIN_13
#define step_enable_GPIO_Port GPIOE
#define R_switch_Pin GPIO_PIN_14
#define R_switch_GPIO_Port GPIOE
#define R_switch_EXTI_IRQn EXTI15_10_IRQn
#define test_led_Pin GPIO_PIN_12
#define test_led_GPIO_Port GPIOD
#define step_pwm_Pin GPIO_PIN_14
#define step_pwm_GPIO_Port GPIOD
#define L_switch_Pin GPIO_PIN_15
#define L_switch_GPIO_Port GPIOD
#define L_switch_EXTI_IRQn EXTI15_10_IRQn
#define L_PWM_Pin GPIO_PIN_6
#define L_PWM_GPIO_Port GPIOC
#define R_PWM_Pin GPIO_PIN_7
#define R_PWM_GPIO_Port GPIOC
#define LORA_TX_Pin GPIO_PIN_9
#define LORA_TX_GPIO_Port GPIOA
#define LORA_RX_Pin GPIO_PIN_10
#define LORA_RX_GPIO_Port GPIOA
#define far1_Pin GPIO_PIN_0
#define far1_GPIO_Port GPIOD
#define far2_Pin GPIO_PIN_1
#define far2_GPIO_Port GPIOD
#define far3_Pin GPIO_PIN_2
#define far3_GPIO_Port GPIOD
#define far4_Pin GPIO_PIN_3
#define far4_GPIO_Port GPIOD
#define opsiyonel_Pin GPIO_PIN_4
#define opsiyonel_GPIO_Port GPIOD
#define opsiyonel2_Pin GPIO_PIN_5
#define opsiyonel2_GPIO_Port GPIOD
#define opsiyonel3_Pin GPIO_PIN_6
#define opsiyonel3_GPIO_Port GPIOD
#define opsiyonel4_Pin GPIO_PIN_7
#define opsiyonel4_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

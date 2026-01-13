/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#include "AC_EVSE_SIMULATOR_config.h"
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define RL_CC_CTL_Pin GPIO_PIN_5
#define RL_CC_CTL_GPIO_Port GPIOE
#define RL_PP_CTL_Pin GPIO_PIN_6
#define RL_PP_CTL_GPIO_Port GPIOE
#define RL_W7_CTL_Pin GPIO_PIN_13
#define RL_W7_CTL_GPIO_Port GPIOC
#define RL_W3_1_CTL_Pin GPIO_PIN_14
#define RL_W3_1_CTL_GPIO_Port GPIOC
#define RL_W3_2_CTL_Pin GPIO_PIN_15
#define RL_W3_2_CTL_GPIO_Port GPIOC
#define RL_W5_1_CTL_Pin GPIO_PIN_0
#define RL_W5_1_CTL_GPIO_Port GPIOF
#define RL_W5_2_CTL_Pin GPIO_PIN_1
#define RL_W5_2_CTL_GPIO_Port GPIOF
#define RL_W4_1_CTL_Pin GPIO_PIN_2
#define RL_W4_1_CTL_GPIO_Port GPIOF
#define RL_W4_2_CTL_Pin GPIO_PIN_3
#define RL_W4_2_CTL_GPIO_Port GPIOF
#define RL_W6_CTL_Pin GPIO_PIN_4
#define RL_W6_CTL_GPIO_Port GPIOF
#define RL_W8_CTL_Pin GPIO_PIN_5
#define RL_W8_CTL_GPIO_Port GPIOF
#define RL_AL1_CTL_Pin GPIO_PIN_13
#define RL_AL1_CTL_GPIO_Port GPIOF
#define AC_REVER_DET_Pin GPIO_PIN_14
#define AC_REVER_DET_GPIO_Port GPIOF
#define AC_INVER_DET_Pin GPIO_PIN_15
#define AC_INVER_DET_GPIO_Port GPIOF
#define IO_IN_CTL_Pin GPIO_PIN_8
#define IO_IN_CTL_GPIO_Port GPIOE
#define IO_OUT_AUX_Pin GPIO_PIN_11
#define IO_OUT_AUX_GPIO_Port GPIOE
#define IO_OUT_CTL_Pin GPIO_PIN_12
#define IO_OUT_CTL_GPIO_Port GPIOE
#define EVCC_PWR_CTL_Pin GPIO_PIN_13
#define EVCC_PWR_CTL_GPIO_Port GPIOE
#define U3_EN_Pin GPIO_PIN_15
#define U3_EN_GPIO_Port GPIOE
#define SPI2_nCS_Pin GPIO_PIN_12
#define SPI2_nCS_GPIO_Port GPIOB
#define I_EMG_Pin GPIO_PIN_9
#define I_EMG_GPIO_Port GPIOD
#define STE_LED2_Pin GPIO_PIN_11
#define STE_LED2_GPIO_Port GPIOD
#define STE_LED1_Pin GPIO_PIN_12
#define STE_LED1_GPIO_Port GPIOD
#define I_DEBUG_DET_Pin GPIO_PIN_3
#define I_DEBUG_DET_GPIO_Port GPIOG
#define SET_RESET_CTL_Pin GPIO_PIN_4
#define SET_RESET_CTL_GPIO_Port GPIOG
#define SET_METERING_CTL_Pin GPIO_PIN_5
#define SET_METERING_CTL_GPIO_Port GPIOG
#define SET_MP_CTL_Pin GPIO_PIN_6
#define SET_MP_CTL_GPIO_Port GPIOG
#define MP_SIGNAL_Pin GPIO_PIN_7
#define MP_SIGNAL_GPIO_Port GPIOG
#define ACIN_MC2_Pin GPIO_PIN_15
#define ACIN_MC2_GPIO_Port GPIOA
#define ACIN_MC1_Pin GPIO_PIN_10
#define ACIN_MC1_GPIO_Port GPIOC
#define ACIN_WD1_Pin GPIO_PIN_11
#define ACIN_WD1_GPIO_Port GPIOC
#define U5_EN_Pin GPIO_PIN_0
#define U5_EN_GPIO_Port GPIOD
#define RL_SH_CTL_Pin GPIO_PIN_6
#define RL_SH_CTL_GPIO_Port GPIOB
#define RL_W9_CTL_Pin GPIO_PIN_7
#define RL_W9_CTL_GPIO_Port GPIOB
#define RL_W1_CTL_Pin GPIO_PIN_9
#define RL_W1_CTL_GPIO_Port GPIOB
#define RL_W2_1_CTL_Pin GPIO_PIN_0
#define RL_W2_1_CTL_GPIO_Port GPIOE
#define RL_W2_2_CTL_Pin GPIO_PIN_1
#define RL_W2_2_CTL_GPIO_Port GPIOE
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

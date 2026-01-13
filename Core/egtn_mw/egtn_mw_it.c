/*
 * egtn_mw_it.c
 *
 *  Created on: 2025. 7. 31.
 *      Author: USER
 */

#include "egtn_mw_it.h"

static uint8_t evon_it_rx01 = 0;
static uint8_t evon_it_rx03 = 0;
static uint8_t evon_it_rx04 = 0;
static uint8_t evon_it_rx05 = 0;
static uint8_t evon_it_rx09 = 0;

#if ((_LEAKAGE_CALC_LPF_FILTER_) == 1)
static s_LIB_LPF leakage_calc;
#define _LEAKAGE_LPF_TIMEINTERVAL_ (2)
#define _LEAKAGE_LPF_TAU_ (100)
#endif

void EGTN_MW_IT_init()
{
	HAL_UART_Receive_IT(&huart1, &evon_it_rx01, 1);
	HAL_UART_Receive_IT(&huart3, &evon_it_rx03, 1);
	HAL_UART_Receive_IT(&huart4, &evon_it_rx04, 1);
	HAL_UART_Receive_IT(&huart5, &evon_it_rx05, 1);
	HAL_UART_Receive_IT(&huart9, &evon_it_rx09, 1);

	//HAL_TIM_Base_Stop_IT(&htim2);
	//HAL_TIM_Base_Stop_IT(&htim6);
	//HAL_Delay(10);
	HAL_TIM_Base_Start_IT(&htim6);
	//HAL_Delay(10);

#if ((_LEAKAGE_CALC_LPF_FILTER_) == 1)
	EGTN_LIB_LPF_init(&leakage_calc, _LEAKAGE_LPF_TIMEINTERVAL_, _LEAKAGE_LPF_TAU_);
#endif
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		//__disable_irq();
		HAL_UART_Receive_IT(&huart1, &evon_it_rx01, 1);
		//EGTN_MW_TX700_ISR(evon_it_rx01);

		EGTN_APP_PC_COMM_push_ringbuffer(evon_it_rx01);
		//__enable_irq();
	}

	if(huart->Instance == USART3)
	{
		HAL_UART_Receive_IT(&huart3, &evon_it_rx03, 1);
		//EGTN_APP_DM_push_ringbuffer(evon_it_rx02);
	}

	if(huart->Instance == UART4)
	{
		HAL_UART_Receive_IT(&huart4, &evon_it_rx04, 1);
		//EGTN_APP_RFID_push_ringbuffer(evon_it_rx03);

		//EGTN_APP_PC_COMM_push_ringbuffer(evon_it_rx04);
	}

	if(huart->Instance == UART5)
	{
		HAL_UART_Receive_IT(&huart5, &evon_it_rx05, 1);
		//EGTN_APP_SYSTEMCTL_push_ringbuffer(evon_it_rx05);

		EGTN_APP_DM_push_ringbuffer(evon_it_rx05);
	}

	if(huart->Instance == UART9)
	{
		HAL_UART_Receive_IT(&huart9, &evon_it_rx09, 1);
		//EGTN_APP_SYSTEMCTL_push_ringbuffer(evon_it_rx05);
		EGTN_APP_EVSECOMM_push_ringbuffer(evon_it_rx09);
	}
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim == &htim6)
	{
		EGTN_LIB_USERDELAY_tickcount();
	}
}

/*
 * evon_mw_uart.c
 *
 *  Created on: Apr 8, 2022
 *      Author: EVERON
 */

#include <egtn_mw_uart.h>


void EGTN_MW_UART_tx01(uint8_t* tx_b, size_t tx_cnt)
{
	HAL_UART_Transmit(&huart1, tx_b, tx_cnt, 1000);
}

void EGTN_MW_UART_tx03(uint8_t* tx_b, uint8_t tx_cnt)
{
	HAL_GPIO_WritePin(U3_EN_GPIO_Port, U3_EN_Pin, GPIO_PIN_SET);
	HAL_UART_Transmit(&huart3, tx_b, tx_cnt, 1000);
	HAL_GPIO_WritePin(U3_EN_GPIO_Port, U3_EN_Pin, GPIO_PIN_RESET);
}

void EGTN_MW_UART_tx04(uint8_t* tx_b, uint8_t tx_cnt)
{
	HAL_UART_Transmit(&huart4, tx_b, tx_cnt, 1000);
}

void EGTN_MW_UART_tx05(uint8_t* tx_b, uint8_t tx_cnt)
{
	HAL_GPIO_WritePin(U5_EN_GPIO_Port, U5_EN_Pin, GPIO_PIN_SET);
	HAL_UART_Transmit(&huart5, tx_b, tx_cnt, 1000);
	HAL_GPIO_WritePin(U5_EN_GPIO_Port, U5_EN_Pin, GPIO_PIN_RESET);
}

void EGTN_MW_UART_tx09(uint8_t* tx_b, uint8_t tx_cnt)
{
	HAL_UART_Transmit(&huart9, tx_b, tx_cnt, 1000);
}

/*
 * evon_mw_uart.h
 *
 *  Created on: Apr 8, 2022
 *      Author: EVERON
 */

#ifndef EGTN_MW_INC_EGTN_MW_UART_H_
#define EGTN_MW_INC_EGTN_MW_UART_H_

#include "main.h"
#include "usart.h"

void EGTN_MW_UART_tx01(uint8_t* tx_b, size_t tx_cnt);
void EGTN_MW_UART_tx03(uint8_t* tx_b, uint8_t tx_cnt);
void EGTN_MW_UART_tx04(uint8_t* tx_b, uint8_t tx_cnt);
void EGTN_MW_UART_tx05(uint8_t* tx_b, uint8_t tx_cnt);
void EGTN_MW_UART_tx09(uint8_t* tx_b, uint8_t tx_cnt);


#endif /* EGTN_MW_INC_EGTN_MW_UART_H_ */

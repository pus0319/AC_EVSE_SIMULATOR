/*
 * egtn_mw_can.h
 *
 *  Created on: Feb 28, 2022
 *      Author: hyeok
 */

#ifndef EGTN_MW_INC_EGTN_MW_CAN_H_
#define EGTN_MW_INC_EGTN_MW_CAN_H_

#include "can.h"
//#include <egtn_app_pm.h>
//#include <egtn_app_secc.h>

#define CAN_PM_DLC 0x08

void EGTN_MW_CAN_secc01Start();
void EGTN_MW_CAN_secc01Stop();
void EGTN_MW_CAN_secc01SndData(uint32_t extCanId, uint8_t* tx_b);
void EGTN_MW_CAN_secc02Start();
void EGTN_MW_CAN_secc02Stop();
void EGTN_MW_CAN_secc02SndData(uint32_t extCanId, uint8_t* tx_b);
void EGTN_MW_CAN_pmStart();
void EGTN_MW_CAN_pmStop();
void EGTN_MW_CAN_pmSndMsg(uint32_t extCanId, uint8_t* tx_b);

#endif /* EGTN_MW_INC_EGTN_MW_CAN_H_ */

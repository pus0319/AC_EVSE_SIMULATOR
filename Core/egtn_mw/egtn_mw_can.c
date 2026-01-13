/*
 * egtn_mw_can.c
 *
 *  Created on: Feb 28, 2022
 *      Author: hyeok
 */

#include <egtn_mw_can.h>


CAN_RxHeaderTypeDef secc01CanRxHeader;
CAN_TxHeaderTypeDef secc01CanTxHeader;
CAN_FilterTypeDef secc01CanFilter;
uint32_t secc01CanTxMailBox;
uint8_t secc01CanRxData[CAN_PM_DLC];


void EGTN_MW_CAN_secc01Start() {
	secc01CanTxHeader.StdId = 0; 			//Todo 삭제 해도 될것으로 판단됨
	secc01CanTxHeader.IDE = CAN_ID_EXT;
	secc01CanTxHeader.RTR = CAN_RTR_DATA;
	secc01CanTxHeader.DLC = CAN_PM_DLC;
	secc01CanTxHeader.ExtId = 0;				//Todo ID를 초기화는 작업임, 굳이 필요 없을듯

	secc01CanRxHeader.IDE = CAN_ID_EXT;
	secc01CanRxHeader.RTR = CAN_RTR_DATA;
	secc01CanRxHeader.DLC = CAN_PM_DLC;

	secc01CanFilter.FilterMaskIdHigh = 0;	//Todo 일단 현재는 ID 필터는 생략함
	secc01CanFilter.FilterIdHigh = 0;
	secc01CanFilter.FilterMaskIdLow = 0;	//Todo 일단 현재는 ID 필터는 생략함
	secc01CanFilter.FilterIdLow = 0;

	secc01CanFilter.FilterFIFOAssignment = CAN_FilterFIFO0;
	secc01CanFilter.FilterBank = 0;
	secc01CanFilter.FilterMode = CAN_FILTERMODE_IDMASK;
	secc01CanFilter.FilterScale = CAN_FILTERSCALE_32BIT;
	secc01CanFilter.FilterActivation = ENABLE;
	//can_def.canFilter.SlaveStartFilterBank = 0; //Todo 기능이 뭔지 확인해야함

	if (HAL_CAN_ConfigFilter(&hcan1, &secc01CanFilter) == HAL_OK)
	{
		HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
		HAL_CAN_Start(&hcan1);
	}

}

void EGTN_MW_CAN_secc01Stop() {
	HAL_CAN_DeactivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
	HAL_CAN_Stop(&hcan1);
}

void EGTN_MW_CAN_secc01SndData(uint32_t extCanId, uint8_t* tx_b) {
	secc01CanTxHeader.ExtId = extCanId;
	secc01CanTxMailBox = HAL_CAN_GetTxMailboxesFreeLevel(&hcan1);
	HAL_CAN_AddTxMessage(&hcan1, &secc01CanTxHeader, tx_b, &secc01CanTxMailBox);
}

//Interrupt Call Back
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	//SECC #1
	if(hcan->Instance == CAN1) {
		if (HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &secc01CanRxHeader, secc01CanRxData) == HAL_OK) {
#if 0
			EGTN_APP_SECC01_memcpy(secc01CanRxHeader.ExtId, secc01CanRxData);
#endif
		}
	}
}

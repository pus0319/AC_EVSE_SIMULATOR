/*
 * egtn_app_sys.h
 *
 *  Created on: Jul 31, 2025
 *      Author: USER
 */

#ifndef EGTN_APP_EGTN_APP_SYS_H_
#define EGTN_APP_EGTN_APP_SYS_H_

#include "main.h"
#include "iwdg.h"
#include "gpio.h"

#include "egtn_mw_cp_cal.h"
#include "egtn_mw_pp_cal.h"
#include "egtn_mw_it.h"
#include "egtn_mw_ntc.h"
#include "egtn_mw_serialflash.h"
#include "egtn_mw_uart.h"
#include "egtn_lib_logging.h"
#include "egtn_lib_userdelay.h"
#include "egtn_lib_u8queue.h"

typedef enum EOUTCTL
{
	RL_SH_ON,
	RL_CC_ON,
	RL_PP_ON,
	RL_W1_ON,
	RL_W2_1_ON,
	RL_W2_2_ON,
	RL_W3_1_ON,
	RL_W3_2_ON,
	RL_W4_1_ON,
	RL_W4_2_ON,
	RL_W5_1_ON,
	RL_W5_2_ON,
	RL_W6_ON,
	RL_W7_ON,
	RL_W8_ON,
	RL_W9_ON,
	RL_AL1_ON,
	ACIN_MC1_ON,
	ACIN_MC2_ON,
	SET_MP_ON,
	SET_METERING_ON,
	SET_AC_EVSE_RESET_ON,
	EVCC_PWR_ON,
	EVCC_IO_OUT_ON,
	RL_SH_OFF,
	RL_CC_OFF,
	RL_PP_OFF,
	RL_W1_OFF,
	RL_W2_1_OFF,
	RL_W2_2_OFF,
	RL_W3_1_OFF,
	RL_W3_2_OFF,
	RL_W4_1_OFF,
	RL_W4_2_OFF,
	RL_W5_1_OFF,
	RL_W5_2_OFF,
	RL_W6_OFF,
	RL_W7_OFF,
	RL_W8_OFF,
	RL_W9_OFF,
	RL_AL1_OFF,
	ACIN_MC1_OFF,
	ACIN_MC2_OFF,
	SET_MP_OFF,
	SET_METERING_OFF,
	SET_AC_EVSE_RESET_OFF,
	EVCC_PWR_OFF,
	EVCC_IO_OUT_OFF,
	OUTCTL_DELAY_100MSEC,
	OUTCTL_DELAY_200MSEC,
	OUTCTL_DELAY_300MSEC,
	OUTCTL_DELAY_500MSEC,
	OUTCTL_DELAY_1000MSEC,
	OUTCTL_DELAY_2000MSEC,
	OUTCTL_DELAY_5000MSEC,
	EOUTCTL_MAX
}eOUTCTL;
typedef enum EINCTL
{
	AC_INVER_DET,
	AC_REVER_DET,
	EVCC_IO_IN,
	EVCC_IO_OUT_AUX,
	ACIN_WD,
	EMG,
	SW1_2_3_4,
	SW5_6_7_8,
	SW9_10_SH_CC,
	SW_ACLEAK_SETJIG_ACPWRIN,
	EINCTL_MAX
}eINCTL;

typedef struct
{
	void (*foutctl)();
}sOUTCTL_TASK;

typedef struct
{
	uint8_t (*finctl)();
}sINCTL_TASK;

#define SYS_OUTCTL_RING_BUFFER_SIZE 200
#define __SYS_DEBUG__		0

uint8_t EGTN_APP_SYS_inctl_read(eINCTL binctl);
uint8_t EGTN_APP_SYS_outctl_write(eOUTCTL boutctl);

void EGTN_APP_SYS_go_to_reboot();

void EGTN_APP_SYS_startup();
void EGTN_APP_SYS_process();

#endif /* EGTN_APP_EGTN_APP_SYS_H_ */

/*
 * egtn_mw_it.h
 *
 *  Created on: 2025. 7. 31.
 *      Author: USER
 */

#ifndef EGTN_MW_EGTN_MW_IT_H_
#define EGTN_MW_EGTN_MW_IT_H_

#include "tim.h"
#include "egtn_mw_uart.h"
#include "egtn_mw_ntc.h"
#include "egtn_mw_cp_cal.h"
#include "egtn_mw_can.h"
#include "egtn_lib_LPF.h"
#include "egtn_lib_userdelay.h"

#include "app_pc_comm/egtn_app_pc_comm.h"
#include "app_dm_comm/egtn_app_dm_comm.h"
#include "app_evse_comm/egtn_app_evse_comm.h"

void EGTN_MW_IT_init();

#endif /* EGTN_MW_EGTN_MW_IT_H_ */

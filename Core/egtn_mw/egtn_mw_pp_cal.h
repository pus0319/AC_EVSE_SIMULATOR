/*
 * egtn_mw_pp_cal.h
 *
 *  Created on: Sep 4, 2025
 *      Author: USER
 */

#ifndef EGTN_MW_EGTN_MW_PP_CAL_H_
#define EGTN_MW_EGTN_MW_PP_CAL_H_

#include "main.h"
#include "adc.h"
#include "dma.h"
#include "gpio.h"
#include "tim.h"

#include "egtn_lib_debouncecheck.h"
#include "egtn_lib_userdelay.h"
#include "egtn_lib_logging.h"

#include "egtn_mw_cp_cal.h"

typedef enum
{
    PP_DEFAULT = 0,
    PP_NOT_CONNECTED,
	PP_BUTTON_PRESSED,
	PP_CONNECTED,
    PP_ERR,
    MAX_PP_State
} PP_StateDef;

typedef struct
{
	uint32_t cal_flag;

	uint32_t r_divide_up;
	uint32_t r_dicide_dn;

	PP_StateDef	stat;
	uint32_t stat_dist_voltage;
	uint32_t stat_not_connected_x10;
	uint32_t stat_Button_Pressed_x10;
	uint32_t stat_Connected_x10;

	int32_t voltage_x10;

}sPP;

void EGTN_MW_PP_CAL_init();
void EGTN_MW_PP_CAL_set();
void EGTN_MW_PP_CAL_reset();
int32_t EGTN_MW_PP_CAL_get_voltage_x10();
PP_StateDef EGTN_MW_PP_CAL_get_stat();
void EGTN_MW_PP_CAL_main();

#endif /* EGTN_MW_EGTN_MW_PP_CAL_H_ */

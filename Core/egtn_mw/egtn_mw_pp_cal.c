/*
 * egtn_mw_pp_cal.c
 *
 *  Created on: Sep 4, 2025
 *      Author: USER
 */

#include "egtn_mw_pp_cal.h"

static sPP PP;

void EGTN_MW_PP_CAL_init()
{
	PP.cal_flag = 0;

	PP.r_divide_up = 3000;
	PP.r_dicide_dn = 2200;

	PP.stat = PP_DEFAULT;
	PP.stat_dist_voltage = 2;
	PP.stat_not_connected_x10 = 45;
	PP.stat_Button_Pressed_x10 = 30;
	PP.stat_Connected_x10 = 15;

	PP.voltage_x10 = 0;

	EGTN_MW_PP_CAL_set();
}

void EGTN_MW_PP_CAL_set()
{
	PP.cal_flag = 1;
}

void EGTN_MW_PP_CAL_reset()
{
	PP.cal_flag = 0;
}

void EGTN_MW_PP_CAL_cal_voltage()
{
	uint16_t temp_adc = 0;
	double temp_adc_f = 0;
	double temp_adc_voltage = 0;
	int16_t temp_adc_voltage_x10 = 0;
	int32_t temp_pp_voltage_x10 = 0;

	if(0 == PP.cal_flag)	return;

	temp_adc = gADCData[ADC_PP_INDEX_];
	temp_adc_f = (double)temp_adc;

	temp_adc_voltage = (temp_adc_f / 4096.0f) * 3.3f;
	temp_adc_voltage_x10 = (int16_t)(temp_adc_voltage * 10);

	temp_pp_voltage_x10 = (temp_adc_voltage_x10 * (PP.r_divide_up + PP.r_dicide_dn)) / PP.r_dicide_dn;

	PP.voltage_x10 = temp_pp_voltage_x10;
}

int32_t EGTN_MW_PP_CAL_get_voltage_x10()
{
	return PP.voltage_x10;
}

PP_StateDef EGTN_MW_PP_CAL_get_stat()
{
	return PP.stat;
}

void EGTN_MW_PP_CAL_state()
{
	if((PP.voltage_x10 >= (PP.stat_not_connected_x10 - PP.stat_dist_voltage)
			&& (PP.voltage_x10 <= (PP.stat_not_connected_x10 + PP.stat_dist_voltage))))
	{
		PP.stat = PP_NOT_CONNECTED;
	}

	else if((PP.voltage_x10 >= (PP.stat_Button_Pressed_x10 - PP.stat_dist_voltage)
			&& (PP.voltage_x10 <= (PP.stat_Button_Pressed_x10 + PP.stat_dist_voltage))))
	{
		PP.stat = PP_BUTTON_PRESSED;
	}

	else if((PP.voltage_x10 >= (PP.stat_Connected_x10 - PP.stat_dist_voltage)
			&& (PP.voltage_x10 <= (PP.stat_Connected_x10 + PP.stat_dist_voltage))))
	{
		PP.stat = PP_CONNECTED;
	}
	else
	{
		PP.stat = PP_ERR;
	}
}

void EGTN_MW_PP_CAL_main()
{
	EGTN_MW_PP_CAL_cal_voltage();
	EGTN_MW_PP_CAL_state();
}

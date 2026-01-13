/*
 * egtn_mw_cp_cal.c
 *
 *  Created on: 2025. 7. 31.
 *      Author: USER
 */

#include "egtn_mw_cp_cal.h"

static sCP CP;

__IO uint16_t gADCData[MAX_ADC_CH] = {0,};

static gUserDelay gTimeout_pwm_not_exist;
static gUserDelay gDelay_cp_cal_state;

void EGTN_MW_CP_CAL_init()
{
	//HAL_ADC_Start(&hadc1);
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)gADCData, MAX_ADC_CH);

	CP.State = default0;
	EGTN_LIB_DEBOUNCECHECK_init(CP.DebounceCheckBuf, CP_ADC_DEBOUNCECHECKBUF_LENGTH);

	CP.H.ave_Volt = 0;
	CP.H.sum_Volt = 0;
	CP.H.val_Volt = 0;

	CP.L.ave_Volt = 0;
	CP.L.sum_Volt = 0;
	CP.L.val_Volt = 0;

	CP.H.val_ADC = 0;
	CP.H.sum_ADC = 0;
	CP.H.ave_ADC = 0;
	CP.H.ave_cnt = 0;
	CP.H.complete_ADC = 0;

	CP.L.val_ADC = 0;
	CP.L.sum_ADC = 0;
	CP.L.ave_ADC = 0;
	CP.L.ave_cnt = 0;
	CP.L.complete_ADC = 0;

    CP.State_bk = CP.State;

	HAL_TIM_IC_Start_IT(&htim2,TIM_CHANNEL_1);
	HAL_TIM_IC_Start_IT(&htim2,TIM_CHANNEL_2);

	EGTN_LIB_USERDELAY_set(&gTimeout_pwm_not_exist,2000);
	EGTN_LIB_USERDELAY_set(&gDelay_cp_cal_state,10);
}

double EGTN_MW_CP_CAL_get_h_final_voltage()
{
	return CP.H.ave_Volt;
}
double EGTN_MW_CP_CAL_get_l_final_voltage()
{
	return CP.L.ave_Volt;
}
double EGTN_MW_CP_CAL_get_duty()
{
	return CP.PWM_Duty;
}

CP_StateDef EGTN_MW_CP_CAL_get_cp_state()
{
	return CP.State;
}

uint8_t EGTN_MW_CP_CAL_get_cp_stat()
{
	uint8_t ret_value = 0;

	if((DC_12V == CP.State) || (PWM_12V == CP.State))
	{
		ret_value = 1;
	}
	else if((DC_9V == CP.State) || (PWM_9V == CP.State))
	{
		ret_value = 2;
	}
	else if((DC_6V == CP.State) || (PWM_6V == CP.State))
	{
		ret_value = 3;
	}
	else if((DC_N12V == CP.State))
	{
		ret_value = 6;
	}
	else
	{
		ret_value = 0;
	}

	return ret_value;
}

/* KC 61851-1 Table A.5  */
/*
 * -1 : 15118 series (digital communication)
 *  0 : Not admit
 */
int32_t EGTN_MW_CP_CAL_duty_to_ampe(double duty)
{
	double temp_duty = duty;
	double temp_ampe_f = (0.0F);
	int32_t temp_ampe = 0;

	if(temp_duty < (3.0F))
	{
		temp_ampe = 0;
	}
	else if((temp_duty >= (3.0F)) && (temp_duty <= (7.0F)))
	{
		temp_ampe = -1;
	}
	else if((temp_duty > (7.0F)) && (temp_duty <= (8.0F)))
	{
		temp_ampe = 0;
	}
	else if((temp_duty > (8.0F)) && (temp_duty < (10.0F)))
	{
		temp_ampe = 6;
	}
	else if((temp_duty >= (10.0F)) && (temp_duty <= (85.0F)))
	{
		temp_ampe_f = temp_duty * (0.6F);
		temp_ampe = (int32_t)temp_ampe_f;
	}
	else if((temp_duty > (85.0F)) && (temp_duty <= (96.0F)))
	{
		temp_ampe_f = (temp_duty - (64.0F)) * (2.5F);
		temp_ampe = (int32_t)temp_ampe_f;
	}
	else if((temp_duty > (96.0F)) && (temp_duty <= (97.0F)))
	{
		temp_ampe = 80;
	}
	else if((temp_duty > (97.0F)) && (temp_duty <= (100.0F)))
	{
		temp_ampe = 0;
	}
	else
	{
		temp_ampe = 0;
	}

	return temp_ampe;
}


uint8_t EGTN_MW_CP_CAL_print_cp_state()
{
	if(CP.State != CP.State_bk)
	{
		switch(CP.State)
		{
			case default0 :
				printf("@@@@ CP_CAL_State : default0 @@@@ \r\n");
			break;

			case DC_12V :
				printf("@@@@ CP_CAL_State : DC_12V @@@@ \r\n");
			break;

			case DC_9V :
				printf("@@@@ CP_CAL_State : DC_9V @@@@ \r\n");
			break;

			case DC_6V :
				printf("@@@@ CP_CAL_State : DC_6V @@@@ \r\n");
			break;

			case PWM_12V :
				printf("@@@@ CP_CAL_State : PWM_12V @@@@ \r\n");
			break;

			case PWM_9V :
				printf("@@@@ CP_CAL_State : PWM_9V @@@@ \r\n");
			break;

			case PWM_6V :
				printf("@@@@ CP_CAL_State : PWM_6V @@@@ \r\n");
			break;

			case DC_N12V :
				printf("@@@@ CP_CAL_State : DC_N12V @@@@ \r\n");
			break;

			case Err_PWMH :
			case Err_DC :
				printf("@@@@ CP_CAL_State : Err_H : %d / 100 @@@@ \r\n", ((int)EGTN_MW_CP_CAL_get_h_final_voltage() * 100));
			break;

			case Err_PWML :
				printf("@@@@ CP_CAL_State : Err_L : %d / 100 @@@@ \r\n", ((int)EGTN_MW_CP_CAL_get_l_final_voltage() * 100));
			break;

		}

		CP.State_bk = CP.State;
	}

	return EGTN_TRUE;
}

uint8_t EGTN_MW_CP_CAL_H_average_adc(uint16_t adcvalue)
{
	//#1. section H or L (CP_CAL_MCU_VOLT_C to adc value)
	//#2. cal ave adc value
	uint8_t ret_value = EGTN_CONTINUE;



	//if((0 == CP.duty_cal_step) || (1 == CP.duty_cal_step))
	//if((1 == CP.duty_cal_step))
	if(((adcvalue < 1613) && (htim2.Instance->CNT > 25) && (htim2.Instance->CNT < 40) && (1 == CP.duty_cal_exist)))
	{
		if(CP.H.complete_ADC == 0)
		{
			CP.H.val_ADC = adcvalue;
			CP.H.sum_ADC += CP.H.val_ADC;
			CP.H.ave_cnt++;
			if(CP.H.ave_cnt >= CP_ADC_AVE_BUF_LENGTH)
			{
				CP.H.ave_ADC = CP.H.sum_ADC / CP.H.ave_cnt;

				CP.H.sum_ADC = 0;
				CP.H.ave_cnt = 0;

				CP.H.complete_ADC = 1;

				ret_value = EGTN_TRUE;
			}
			else
			{
				ret_value = EGTN_CONTINUE;
			}
		}
		else
		{
			ret_value = EGTN_FALSE;
		}
	}

	if(0)
	{
		CP.H.complete_ADC = 0;
		CP.H.sum_ADC = 0;
		CP.H.val_ADC = 0;
		CP.H.ave_ADC = 0;
		CP.H.ave_cnt = 0;
	}

	return ret_value;
}

uint8_t EGTN_MW_CP_CAL_L_average_adc(uint16_t adcvalue)
{
	//#1. section H or L (CP_CAL_MCU_VOLT_C to adc value)
	//#2. cal ave adc value
	uint8_t ret_value = EGTN_CONTINUE;

	//if((0 == CP.duty_cal_step) || (2 == CP.duty_cal_step))
	//if((2 == CP.duty_cal_step))
	if((adcvalue > 2110) && (htim2.Instance->CNT > 925) && (htim2.Instance->CNT < 940) && (1 == CP.duty_cal_exist))
	{
		if(CP.L.complete_ADC == 0)
		{
			CP.L.val_ADC = adcvalue;
			CP.L.sum_ADC += CP.L.val_ADC;
			CP.L.ave_cnt++;
			if(CP.L.ave_cnt >= CP_ADC_AVE_BUF_LENGTH)
			{
				CP.L.ave_ADC = CP.L.sum_ADC / CP.L.ave_cnt;

				CP.L.sum_ADC = 0;
				CP.L.ave_cnt = 0;

				CP.L.complete_ADC = 1;

				ret_value = EGTN_TRUE;
			}
			else
			{
				ret_value = EGTN_CONTINUE;
			}
		}
		else
		{
			ret_value = EGTN_FALSE;
		}
	}
#if 0
	else
	{
		CP.L.complete_ADC = 0;
		CP.L.sum_ADC = 0;
		CP.L.val_ADC = 0;
		CP.L.ave_ADC = 0;
		CP.L.ave_cnt = 0;
	}
#endif

	return ret_value;
}

uint8_t EGTN_MW_CP_CAL_average_adc()
{
	uint8_t ret_value = EGTN_CONTINUE;
	//uint32_t duty_h_c = (CP.duty_cal_H_width_final / 2);
	uint32_t duty_h_c = CP.duty_cal_H_width_final;
	//uint32_t duty_l_c = CP.duty_cal_H_width_final + ((CP.duty_cal_L_width_final - CP.duty_cal_H_width_final) / 2);
	uint32_t duty_l_c = CP.duty_cal_L_width_final;
	uint32_t duty_cnt = htim2.Instance->CNT;
	uint16_t adcvalue = 0;

	if(1 == CP.duty_cal_finish_flag)
	{
		//if(((duty_h_c - 30) <= duty_cnt) && ((duty_h_c + 30) >= duty_cnt))	// H_adc
		if(((10) <= duty_cnt) && ((duty_h_c - 10) >= duty_cnt))	// H_adc
		{
			adcvalue = gADCData[ADC_CP_INDEX_];

			if(CP.H.complete_ADC == 0)
			{
				CP.H.val_ADC = adcvalue;
				CP.H.sum_ADC += CP.H.val_ADC;
				CP.H.ave_cnt++;
				if(CP.H.ave_cnt >= CP_ADC_AVE_BUF_LENGTH)
				{
					CP.H.ave_ADC = CP.H.sum_ADC / CP.H.ave_cnt;

					CP.H.sum_ADC = 0;
					CP.H.ave_cnt = 0;

					//printf("-----------------CP_H_complete_ADC\r\n");
					CP.H.complete_ADC = 1;

					ret_value = EGTN_TRUE;
				}
				else
				{
					ret_value = EGTN_CONTINUE;
				}
			}
			else
			{
				ret_value = EGTN_FALSE;
			}
		}

		if(((duty_h_c + 10) <= duty_cnt) && ((duty_l_c - 10) >= duty_cnt))	// L_adc
		{
			adcvalue = gADCData[ADC_CP_INDEX_];

			if(CP.L.complete_ADC == 0)
			{
				CP.L.val_ADC = adcvalue;
				CP.L.sum_ADC += CP.L.val_ADC;
				CP.L.ave_cnt++;
				if(CP.L.ave_cnt >= CP_ADC_AVE_BUF_LENGTH)
				{
					CP.L.ave_ADC = CP.L.sum_ADC / CP.L.ave_cnt;

					CP.L.sum_ADC = 0;
					CP.L.ave_cnt = 0;

					//printf("-----------------CP_L_complete_ADC\r\n");
					CP.L.complete_ADC = 1;

					ret_value = EGTN_TRUE;
				}
				else
				{
					ret_value = EGTN_CONTINUE;
				}
			}
			else
			{
				ret_value = EGTN_FALSE;
			}
		}
	}
	else
	{
		ret_value = EGTN_FALSE;
	}

	return ret_value;
}

uint8_t CP_CAL_H_is_complete_ADC()
{
	uint8_t ret_value = EGTN_CONTINUE;

	if(CP.H.complete_ADC == 1)
	{
		ret_value = EGTN_TRUE;
	}

	return ret_value;
}
uint8_t CP_CAL_L_is_complete_ADC()
{
	uint8_t ret_value = EGTN_CONTINUE;

	if(CP.L.complete_ADC == 1)
	{
		ret_value = EGTN_TRUE;
	}

	return ret_value;
}

void CP_CAL_H_reset_complete_ADC()
{
	CP.H.complete_ADC = 0;
}
void CP_CAL_L_reset_complete_ADC()
{
	CP.L.complete_ADC = 0;
}

uint8_t EGTN_MW_CP_CAL_H_adc_to_voltage()
{
	uint8_t ret_value = EGTN_CONTINUE;
	uint8_t cp_h_section_complete_adc = CP_CAL_H_is_complete_ADC();

	double temp_CP_ave_ADC = 0;
	double temp_CP_mcu_volt = 0;
	double temp_CP_ratio_volt = 0;
	double temp_CP_divid_volt = 0;
	int32_t temp_CP_H = 0;

	if(EGTN_TRUE == cp_h_section_complete_adc)
	{
		temp_CP_ave_ADC = (double)CP.H.ave_ADC;

		temp_CP_mcu_volt = (CP_CAL_MCU_VOLT_C - ((temp_CP_ave_ADC / ADC_SAMPLING_BIT) * ADC_VREF));
		temp_CP_ratio_volt = (temp_CP_mcu_volt * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL_GAIN);
		temp_CP_divid_volt = (temp_CP_ratio_volt * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL_GAIN);

		temp_CP_H = (int32_t)(temp_CP_divid_volt * 1000);

		//printf("temp_CP_H : %ld \r\n", temp_CP_H);

		if(temp_CP_divid_volt > 1.5F)
		{
			CP.H.val_Volt = temp_CP_divid_volt;
			CP.H.ave_Volt = CP.H.val_Volt;
		}
		else
		{
			//TODO CP_H_Voltage is exist. must to count is over, CP_H_Voltage is 0
		}

		CP_CAL_H_reset_complete_ADC();

		ret_value = EGTN_TRUE;
	}


	if(0)	// TODO 250731_duty for init voltage value
	{
		//EGTN_LIB_DEBOUNCECHECK_init(CP.DebounceCheckBuf, CP_ADC_DEBOUNCECHECKBUF_LENGTH);

		//CP.State = default0;

		CP.H.val_Volt = 0;
		CP.H.sum_Volt = 0;
		CP.H.ave_Volt = 0;

		//CP.L.val_Volt = 0;
		//CP.L.sum_Volt = 0;
		//CP.L.ave_Volt = 0;
	}

	return ret_value;
}

uint8_t EGTN_MW_CP_CAL_L_adc_to_voltage()
{
	uint8_t ret_value = EGTN_CONTINUE;
	uint8_t cp_l_section_complete_adc = CP_CAL_L_is_complete_ADC();

	double temp_CP_ave_ADC = 0;
	double temp_CP_mcu_volt = 0;
	double temp_CP_ratio_volt = 0;
	double temp_CP_divid_volt = 0;
	int32_t temp_CP_L = 0;

	if(EGTN_TRUE == cp_l_section_complete_adc)
	{
		temp_CP_ave_ADC = (double)CP.L.ave_ADC;

		temp_CP_mcu_volt = (CP_CAL_MCU_VOLT_C - ((temp_CP_ave_ADC / ADC_SAMPLING_BIT) * ADC_VREF));
		temp_CP_ratio_volt = (temp_CP_mcu_volt * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL_GAIN);
		temp_CP_divid_volt = (temp_CP_ratio_volt * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL_GAIN);

		temp_CP_L = (int32_t)(temp_CP_divid_volt * 1000);

		//printf("temp_CP_L : %ld \r\n", temp_CP_L);

		if(temp_CP_divid_volt < -1.5F)
		{
			CP.L.val_Volt = temp_CP_divid_volt;
			CP.L.ave_Volt = CP.L.val_Volt;
		}
		else
		{
			//TODO CP_H_Voltage is exist. must to count is over, CP_H_Voltage is 0
		}

		CP_CAL_L_reset_complete_ADC();

		ret_value = EGTN_TRUE;
	}


	if(0)	// TODO 250731_duty for init voltage value
	{
		//EGTN_LIB_DEBOUNCECHECK_init(CP.DebounceCheckBuf, CP_ADC_DEBOUNCECHECKBUF_LENGTH);

		//CP.State = default0;

		//CP.H.val_Volt = 0;
		//CP.H.sum_Volt = 0;
		//CP.H.ave_Volt = 0;

		CP.L.val_Volt = 0;
		CP.L.sum_Volt = 0;
		CP.L.ave_Volt = 0;
	}

	return ret_value;
}

void EGTN_MW_CP_CAL_adc_to_voltage()
{
	double temp_CP_ave_ADC = 0;
	double temp_CP_mcu_volt = 0;
	double temp_CP_ratio_volt = 0;
	double temp_CP_divid_volt = 0;

	switch(CP.duty_cal_exist)
	{
		case 0 :
			temp_CP_ave_ADC = gADCData[ADC_CP_INDEX_];

			temp_CP_mcu_volt = (CP_CAL_MCU_VOLT_C - ((temp_CP_ave_ADC / ADC_SAMPLING_BIT) * ADC_VREF));
			temp_CP_ratio_volt = (temp_CP_mcu_volt * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL_GAIN);
			temp_CP_divid_volt = (temp_CP_ratio_volt * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL_GAIN);

			if(temp_CP_divid_volt > 1.5F)
			{
				CP.H.val_Volt = temp_CP_divid_volt;
				CP.H.ave_Volt = CP.H.val_Volt;
				CP.L.ave_Volt = 0;
			}
			else if(temp_CP_divid_volt < -1.5F)
			{
				CP.L.val_Volt = temp_CP_divid_volt;
				CP.L.ave_Volt = CP.L.val_Volt;
				CP.H.ave_Volt = 0;
			}
			else
			{
				CP.H.ave_Volt = 0;
				CP.L.ave_Volt = 0;
			}

		break;
		case 1 :
			if(1 == CP.H.complete_ADC)
			{
				temp_CP_ave_ADC = 0;
				temp_CP_mcu_volt = 0;
				temp_CP_ratio_volt = 0;
				temp_CP_divid_volt = 0;

				temp_CP_ave_ADC = (double)CP.H.ave_ADC;

				temp_CP_mcu_volt = (CP_CAL_MCU_VOLT_C - ((temp_CP_ave_ADC / ADC_SAMPLING_BIT) * ADC_VREF));
				temp_CP_ratio_volt = (temp_CP_mcu_volt * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL_GAIN);
				temp_CP_divid_volt = (temp_CP_ratio_volt * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL_GAIN);

				if(temp_CP_divid_volt > 1.5F)
				{
					CP.H.val_Volt = temp_CP_divid_volt;
					CP.H.ave_Volt = CP.H.val_Volt;
				}
				else
				{
					//TODO CP_H_Voltage is exist. must to count is over, CP_H_Voltage is 0
				}

				CP.H.complete_ADC = 0;
			}

			if(1 == CP.L.complete_ADC)
			{
				temp_CP_ave_ADC = 0;
				temp_CP_mcu_volt = 0;
				temp_CP_ratio_volt = 0;
				temp_CP_divid_volt = 0;

				temp_CP_ave_ADC = (double)CP.L.ave_ADC;

				temp_CP_mcu_volt = (CP_CAL_MCU_VOLT_C - ((temp_CP_ave_ADC / ADC_SAMPLING_BIT) * ADC_VREF));
				temp_CP_ratio_volt = (temp_CP_mcu_volt * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL * CP_CAL_MCU_VOLT_RATIO_RECIPROCAL_GAIN);
				temp_CP_divid_volt = (temp_CP_ratio_volt * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL * CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL_GAIN);

				if(temp_CP_divid_volt < -1.5F)
				{
					CP.L.val_Volt = temp_CP_divid_volt;
					CP.L.ave_Volt = CP.L.val_Volt;
				}
				else
				{
					//TODO CP_L_Voltage is exist. must to count is over, CP_H_Voltage is 0
				}

				CP.L.complete_ADC = 0;
			}
		break;
	}
}

#if 0
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(CP_DUTY_MCU_Pin == GPIO_Pin)
	{
		if(GPIO_PIN_RESET == HAL_GPIO_ReadPin(CP_DUTY_MCU_GPIO_Port, CP_DUTY_MCU_Pin))
		{
			//set H starttick
			CP.duty_cal_H_starttick = CP.duty_cal_tick;

			if(0 == CP.duty_cal_step)
			{
				CP.duty_cal_step = 1;
			}
			else if(2 == CP.duty_cal_step)
			{
				//cal L width final
				CP.duty_cal_L_width_final = CP.duty_cal_L_width;
				CP.duty_cal_step = 1;

				//duty cal 1cycle ok
				CP.duty_cal_isfinish = 1;
			}
		}
		else
		{
			//set L starttick
			CP.duty_cal_L_starttick = CP.duty_cal_tick;

			if(1 == CP.duty_cal_step)
			{
				//cal H width final
				CP.duty_cal_H_width_final = CP.duty_cal_H_width;
				CP.duty_cal_step = 2;
			}
		}
	}
}
void EGTN_MW_CP_CAL_duty_tick()
{
	CP.duty_cal_tick++;

	switch(CP.duty_cal_step)
	{
		case 0 :
			CP.duty_cal_H_width = 0;
			CP.duty_cal_H_width_final = 0;
			CP.duty_cal_L_width = 0;
			CP.duty_cal_L_width_final = 0;
			CP.duty_cal_period = 0;
		break;
		case 1 :
			CP.duty_cal_H_endtick = CP.duty_cal_tick;

			if(CP.duty_cal_H_endtick >= CP.duty_cal_H_starttick)
			{
				CP.duty_cal_H_width = (CP.duty_cal_H_endtick - CP.duty_cal_H_starttick);
			}
			else
			{
				CP.duty_cal_H_width = 0xFFFFFFFF - CP.duty_cal_H_starttick + 1 + CP.duty_cal_H_endtick;
			}
		break;
		case 2 :
			CP.duty_cal_L_endtick = CP.duty_cal_tick;

			if(CP.duty_cal_L_endtick >= CP.duty_cal_L_starttick)
			{
				CP.duty_cal_L_width = (CP.duty_cal_L_endtick - CP.duty_cal_L_starttick);
			}
			else
			{
				CP.duty_cal_L_width = 0xFFFFFFFF - CP.duty_cal_L_starttick + 1 + CP.duty_cal_L_endtick;
			}
		break;
	}
}
#endif

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	double duty_cal_period_f = 0;
	double duty_cal_H_width_final_f = 0;

	if(htim == &htim2)
	{
		if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)//falling edge_positive duty
		{
			if(0 == CP.duty_cal_step)
			{
				htim->Instance->CNT = 0;
			}
			else if(2 == CP.duty_cal_step)
			{
				CP.duty_cal_L_width_final = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);

				CP.duty_cal_period = CP.duty_cal_L_width_final;
				duty_cal_period_f = (double)CP.duty_cal_period;
				duty_cal_H_width_final_f = (double)CP.duty_cal_H_width_final;

				CP.PWM_frq = (1000000.0F / duty_cal_period_f);
				CP.PWM_Duty = (duty_cal_H_width_final_f / duty_cal_period_f) * 100.0F;

				CP.duty_cal_finish_flag = 1;

				htim->Instance->CNT = 0;
			}
			CP.duty_cal_step = 1;
		}
		if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)//rising edge_nagative duty
		{
			if(1 == CP.duty_cal_step)
			{
				CP.duty_cal_H_width_final = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
			}
			CP.duty_cal_step = 2;
		}
	}
}

#if 0
void EGTN_MW_CP_CAL_is_pwm_existed()
{
	double temp_h_final_volt = EGTN_MW_CP_CAL_get_h_final_voltage();
	double temp_l_final_volt = EGTN_MW_CP_CAL_get_l_final_voltage();

	if(htim2.Instance->CNT > 2000000)
	{
		htim2.Instance->CNT = 0;
		CP.duty_cal_step = 0;
		CP.duty_cal_H_width_final = 0;
		CP.duty_cal_L_width_final = 0;
		CP.PWM_frq = 0;

		if(0 == CP.duty_cal_step)
		{
			CP.PWM_Duty = 100;		//TODO 250801_is DC_12V
		}
		else if(1 == CP.duty_cal_step)		//falling edge_positive duty
		{
			CP.PWM_Duty = 100;		//TODO 250801_is DC_12V
			printf("pwm_duty_is DC_+12V \r\n");
		}
		else if(2 == CP.duty_cal_step)   //rising edge_nagative duty
		{
			CP.PWM_Duty = 100;		//TODO 250801_is DC-12V FAULT
			printf("pwm_duty_is DC_-12V \r\n");
		}
	}

	if((temp_h_final_volt < 2.0F) || (temp_l_final_volt > -2.0F))
	//if(0)
	{
		if(1 == CP.duty_cal_exist)
		{
			CP.duty_cal_exist = 0;
			printf("###################pwm_duty_is_NOT_exist\r\n");
		}

		CP.duty_cal_step = 0;
		CP.duty_cal_H_width_final = 0;
		CP.duty_cal_L_width_final = 0;
		CP.PWM_frq = 0;
		CP.PWM_Duty = 0;
	}
	else
	{
		if(0 == CP.duty_cal_exist)
		{
			CP.duty_cal_exist = 1;
			printf("####################pwm_duty_is_exist\r\n");
		}
	}

#if 1
	static uint8_t testtick = 0;

	if(testtick > 100)
	{
		testtick = 0;

		printf("CNT : %ld \r\n", htim2.Instance->CNT);
		printf("duty_cal_L_width : %ld \r\n", CP.duty_cal_L_width_final);
		printf("duty_cal_H_width : %ld \r\n", CP.duty_cal_H_width_final);
		printf("PWM_frq : %ld \r\n", (int32_t)CP.PWM_frq);
		printf("PWM_Duty : %ld \r\n", (int32_t)CP.PWM_Duty);
		printf("CP_H : %ld \r\n", (int32_t)(temp_h_final_volt*1000));
		printf("CP_L : %ld \r\n", (int32_t)(temp_l_final_volt*1000));

	}
	else
	{
		testtick++;
	}
#endif
}

#else

//TODO 250801 histerays comparator must to
void EGTN_MW_CP_CAL_pwm_existed()
{
	if((CP.PWM_frq > 800) && (CP.PWM_frq < 1200))
	{
		if(0 == CP.duty_cal_exist)
		{
			CP.duty_cal_exist = 1;
			//printf("####################pwm_duty_is_exist\r\n");
		}
		EGTN_LIB_USERDELAY_stop(&gTimeout_pwm_not_exist);
	}
	else
	{
		EGTN_LIB_USERDELAY_start(&gTimeout_pwm_not_exist, DELAY_RENEW_OFF);

		if(1 == EGTN_LIB_USERDELAY_isfired(&gTimeout_pwm_not_exist))
		{
			EGTN_LIB_USERDELAY_stop(&gTimeout_pwm_not_exist);

			//printf("###################duty is not effect..init parameter\r\n");

			CP.duty_cal_step = 0;
			CP.duty_cal_H_width_final = 0;
			CP.duty_cal_L_width_final = 0;
			CP.PWM_frq = 0;
			CP.PWM_Duty = 100;
			CP.H.ave_Volt = 0;
			CP.L.ave_Volt = 0;
		}

		if(1 == CP.duty_cal_exist)
		{
			CP.duty_cal_exist = 0;
			//printf("###################frq is not effect..pwm_duty_is_NOT_exist\r\n");
		}
	}

	if(htim2.Instance->CNT > 2000)
	{
		htim2.Instance->CNT = 0;

		if(1 == CP.duty_cal_exist)
		{
			CP.duty_cal_exist = 0;
			//printf("###################pwm is not effect..pwm_duty_is_NOT_exist\r\n");
		}

		CP.duty_cal_step = 0;
		CP.duty_cal_H_width_final = 0;
		CP.duty_cal_L_width_final = 0;
		CP.PWM_frq = 0;
		CP.PWM_Duty = 100;
	}
}
#endif

#if 0
uint8_t EGTN_MW_CP_CAL_pwm_to_duty()
{
	uint8_t ret_value = EGTN_CONTINUE;
	double duty_cal_period_f = 0;
	double duty_cal_H_width_final_f = 0;


	if(1 == CP.duty_cal_finish_flag)
	{
		CP.duty_cal_finish_flag = 0;

		CP.duty_cal_period = CP.duty_cal_H_width_final + CP.duty_cal_L_width_final;
		duty_cal_period_f = (double)CP.duty_cal_period;
		duty_cal_H_width_final_f = (double)CP.duty_cal_H_width_final;

		CP.PWM_frq = 1000000.0F / duty_cal_period_f;
		CP.PWM_Duty = (duty_cal_H_width_final_f / duty_cal_period_f) * 100.0F;

		ret_value = EGTN_TRUE;
	}

	if(CP.duty_cal_H_width > 2000)
	{
		//TODO 250731_is not pwm signal. default
		CP.duty_cal_step = 0;
		CP.PWM_Duty = 100;

		ret_value = EGTN_TRUE;
	}
	if(CP.duty_cal_L_width > 2000)
	{
		//TODO 250731_-12V
		CP.duty_cal_step = 0;
		//CP.PWM_Duty = 100;

		ret_value = EGTN_TRUE;
	}

	return ret_value;
}
#endif

#if 0
uint8_t EGTN_MW_CP_CAL_state()
{
	double temp_pwm_duty = EGTN_MW_CP_CAL_get_duty();
	double temp_h_final_volt = EGTN_MW_CP_CAL_get_h_final_voltage();
	double temp_l_final_volt = EGTN_MW_CP_CAL_get_l_final_voltage();

	EGTN_LIB_DEBOUNCECHECK_shift(CP.DebounceCheckBuf, CP_ADC_DEBOUNCECHECKBUF_LENGTH);

	if(temp_pwm_duty > 0)
	{
		if(temp_h_final_volt >= CP_CAL_P12V_MINIMUM)
		{
			if(temp_pwm_duty != 100)	EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, PWM_12V);
			else						EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, DC_12V);
		}
		else if(temp_h_final_volt >= CP_CAL_P9V_MINIMUM)
		{
			if(temp_pwm_duty != 100)	EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, PWM_9V);
			else						EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, DC_9V);
		}
		else if(temp_h_final_volt >= CP_CAL_P6V_MINIMUM)
		{
			if(temp_pwm_duty != 100)	EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, PWM_6V);
			else						EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, DC_6V);
		}
		else
		{
			if(temp_pwm_duty != 100)	EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, Err_PWMH);
			else						EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, Err_DC);
		}

		if(temp_l_final_volt > CP_CAL_N12V_MINIMUM)
		{
			if(temp_pwm_duty != 100)	EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, Err_PWML);
		}

	}

	if(EGTN_TRUE == EGTN_LIB_DEBOUNCECHECK_compare(CP.DebounceCheckBuf, CP_ADC_DEBOUNCECHECKBUF_LENGTH, 0))
	{
		CP.State = CP.DebounceCheckBuf[CP_ADC_VALUE_INDEX];
#if ((__CP_DEBUG__)==1)
		EGTN_MW_CP_CAL_print_cp_state();
#endif
		return EGTN_TRUE;
	}

	return EGTN_CONTINUE;
}
#else
void EGTN_MW_CP_CAL_state()
{
	//double temp_pwm_duty = EGTN_MW_CP_CAL_get_duty();
	double temp_h_final_volt = EGTN_MW_CP_CAL_get_h_final_voltage();
	double temp_l_final_volt = EGTN_MW_CP_CAL_get_l_final_voltage();

	EGTN_LIB_DEBOUNCECHECK_shift(CP.DebounceCheckBuf, CP_ADC_DEBOUNCECHECKBUF_LENGTH);

	switch(CP.duty_cal_exist)
	{
		case 0 :
			if(temp_h_final_volt >= CP_CAL_P12V_MINIMUM)
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, DC_12V);
				//CP.State = DC_12V;
			}
			else if(temp_h_final_volt >= CP_CAL_P9V_MINIMUM)
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, DC_9V);
				//CP.State = DC_9V;
			}
			else if(temp_h_final_volt >= CP_CAL_P6V_MINIMUM)
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, DC_6V);
				//CP.State = DC_6V;
			}
			else if(temp_h_final_volt <= CP_CAL_N12V_MINIMUM)
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, DC_N12V);
				//CP.State = DC_N12V;
			}
			else
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, default0);
				//CP.State = default0;
			}

		break;
		case 1 :
			if(temp_h_final_volt >= CP_CAL_P12V_MINIMUM)
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, PWM_12V);
				//CP.State = PWM_12V;
			}
			else if(temp_h_final_volt >= CP_CAL_P9V_MINIMUM)
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, PWM_9V);
				//CP.State = PWM_9V;
			}
			else if(temp_h_final_volt >= CP_CAL_P6V_MINIMUM)
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, PWM_6V);
				//CP.State = PWM_6V;
			}
			else
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, Err_PWMH);
				//CP.State = Err_PWMH;
			}

			if(temp_l_final_volt > CP_CAL_N12V_MINIMUM)
			{
				EGTN_LIB_DEBOUNCECHECK_push(CP.DebounceCheckBuf, Err_PWML);
				//CP.State = Err_PWML;
			}
		break;
	}

	if(EGTN_TRUE == EGTN_LIB_DEBOUNCECHECK_compare(CP.DebounceCheckBuf, CP_ADC_DEBOUNCECHECKBUF_LENGTH, 0))
	{
		CP.State = CP.DebounceCheckBuf[CP_ADC_VALUE_INDEX];
#if ((__CP_DEBUG__)==1)
		EGTN_MW_CP_CAL_print_cp_state();
#endif
	}
}
#endif

void EGTN_MW_CP_CAL_print()
{
	double temp_h_final_volt = EGTN_MW_CP_CAL_get_h_final_voltage();
	double temp_l_final_volt = EGTN_MW_CP_CAL_get_l_final_voltage();

	printf("Duty Cal Exist : %ld \r\n", CP.duty_cal_exist);
	printf("CNT : %ld \r\n", htim2.Instance->CNT);
	printf("duty_cal_L_width : %ld \r\n", CP.duty_cal_L_width_final);
	printf("duty_cal_H_width : %ld \r\n", CP.duty_cal_H_width_final);
	printf("PWM_frq : %ld \r\n", (int32_t)CP.PWM_frq);
	printf("PWM_Duty : %ld \r\n", (int32_t)CP.PWM_Duty);
	printf("CP_H : %ld \r\n", (int32_t)(temp_h_final_volt*1000));
	printf("CP_L : %ld \r\n", (int32_t)(temp_l_final_volt*1000));
}

#if 0
void EGTN_MW_CP_CAL_main()
{
	static uint8_t cal_h_voltage_flag = 0;
	static uint8_t cal_l_voltage_flag = 0;
	static uint8_t cal_duty_flag = 0;

	double duty_cal_period_f = 0;
	double duty_cal_H_width_final_f = 0;

	if(EGTN_TRUE == EGTN_MW_CP_CAL_H_average_adc(gADCData[ADC_CP_INDEX_]))
	{
		EGTN_MW_CP_CAL_H_adc_to_voltage();
		cal_h_voltage_flag = EGTN_TRUE;
	}
	if(EGTN_TRUE == EGTN_MW_CP_CAL_L_average_adc(gADCData[ADC_CP_INDEX_]))
	{
		EGTN_MW_CP_CAL_L_adc_to_voltage();
		cal_l_voltage_flag = EGTN_TRUE;
	}

	if(1 == CP.duty_cal_finish_flag)
	{
		CP.duty_cal_finish_flag = 0;

		//CP.duty_cal_period = CP.duty_cal_L_width_final;
		//duty_cal_period_f = (double)CP.duty_cal_period;
		//duty_cal_H_width_final_f = (double)CP.duty_cal_H_width_final;

		//CP.PWM_frq = (1000000.0F / duty_cal_period_f);
		//CP.PWM_Duty = (duty_cal_H_width_final_f / duty_cal_period_f) * 100.0F;

		cal_duty_flag = EGTN_TRUE;
	}

	if(((EGTN_TRUE == cal_h_voltage_flag) && (EGTN_TRUE == cal_l_voltage_flag)) || (EGTN_TRUE == cal_duty_flag))
	{
		EGTN_MW_CP_CAL_state();
	}
}
#else
void EGTN_MW_CP_CAL_main()
{
	EGTN_MW_CP_CAL_pwm_existed();

	switch(CP.duty_cal_exist)
	{
		case 0 :

		break;
		case 1 :
			if(1 == CP.duty_cal_finish_flag)
			{
				EGTN_MW_CP_CAL_average_adc();

				if((1 == CP.H.complete_ADC) && (1 == CP.L.complete_ADC))
				{
					CP.duty_cal_finish_flag = 0;
				}

			}
		break;
	}

	EGTN_MW_CP_CAL_adc_to_voltage();

	EGTN_LIB_USERDELAY_start(&gDelay_cp_cal_state, DELAY_RENEW_OFF);
	if(1 == EGTN_LIB_USERDELAY_isfired(&gDelay_cp_cal_state))
	{
		EGTN_LIB_USERDELAY_stop(&gDelay_cp_cal_state);
		EGTN_MW_CP_CAL_state();
	}

}
#endif



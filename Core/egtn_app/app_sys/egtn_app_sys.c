/*
 * egtn_app_sys.c
 *
 *  Created on: Jul 31, 2025
 *      Author: USER
 */


#include "egtn_app_sys.h"

static uint8_t sys_outctl_ring_buffer[SYS_OUTCTL_RING_BUFFER_SIZE];
static s_EGTN_LIB_QUEUE sys_outctl_queue = {sys_outctl_ring_buffer, SYS_OUTCTL_RING_BUFFER_SIZE, 0, 0, 0};

static gUserDelay gDelay_sys_periodic_loop_time;
static gUserDelay gDelay_outctl;
static uint8_t outctl_delay_flag;

void sys_outctl_RL_SH_ON()
{
	HAL_GPIO_WritePin(RL_SH_CTL_GPIO_Port, RL_SH_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_SH_ON\r\n");
#endif
}
void sys_outctl_RL_CC_ON()
{
	HAL_GPIO_WritePin(RL_CC_CTL_GPIO_Port, RL_CC_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_CC_ON\r\n");
#endif
}
void sys_outctl_RL_PP_ON()
{
	HAL_GPIO_WritePin(RL_PP_CTL_GPIO_Port, RL_PP_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_PP_ON\r\n");
#endif
}
void sys_outctl_RL_W1_ON()
{
	HAL_GPIO_WritePin(RL_W1_CTL_GPIO_Port, RL_W1_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W1_ON\r\n");
#endif
}
void sys_outctl_RL_W2_1_ON()
{
	HAL_GPIO_WritePin(RL_W2_1_CTL_GPIO_Port, RL_W2_1_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W2_1_ON\r\n");
#endif
}
void sys_outctl_RL_W2_2_ON()
{
	HAL_GPIO_WritePin(RL_W2_2_CTL_GPIO_Port, RL_W2_2_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W2_2_ON\r\n");
#endif
}
void sys_outctl_RL_W3_1_ON()
{
	HAL_GPIO_WritePin(RL_W3_1_CTL_GPIO_Port, RL_W3_1_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W3_1_ON\r\n");
#endif
}
void sys_outctl_RL_W3_2_ON()
{
	HAL_GPIO_WritePin(RL_W3_2_CTL_GPIO_Port, RL_W3_2_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W3_2_ON\r\n");
#endif
}
void sys_outctl_RL_W4_1_ON()
{
	HAL_GPIO_WritePin(RL_W4_1_CTL_GPIO_Port, RL_W4_1_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W4_1_ON\r\n");
#endif
}
void sys_outctl_RL_W4_2_ON()
{
	HAL_GPIO_WritePin(RL_W4_2_CTL_GPIO_Port, RL_W4_2_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W4_2_ON\r\n");
#endif
}
void sys_outctl_RL_W5_1_ON()
{
	HAL_GPIO_WritePin(RL_W5_1_CTL_GPIO_Port, RL_W5_1_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W5_1_ON\r\n");
#endif
}
void sys_outctl_RL_W5_2_ON()
{
	HAL_GPIO_WritePin(RL_W5_2_CTL_GPIO_Port, RL_W5_2_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W5_2_ON\r\n");
#endif
}
void sys_outctl_RL_W6_ON()
{
	HAL_GPIO_WritePin(RL_W6_CTL_GPIO_Port, RL_W6_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W6_ON\r\n");
#endif
}
void sys_outctl_RL_W7_ON()
{
	HAL_GPIO_WritePin(RL_W7_CTL_GPIO_Port, RL_W7_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W7_ON\r\n");
#endif
}
void sys_outctl_RL_W8_ON()
{
	HAL_GPIO_WritePin(RL_W8_CTL_GPIO_Port, RL_W8_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W8_ON\r\n");
#endif
}
void sys_outctl_RL_W9_ON()
{
	HAL_GPIO_WritePin(RL_W9_CTL_GPIO_Port, RL_W9_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W9_ON\r\n");
#endif
}
void sys_outctl_RL_AL1_ON()
{
	HAL_GPIO_WritePin(RL_AL1_CTL_GPIO_Port, RL_AL1_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_AL1_ON\r\n");
#endif
}
void sys_outctl_ACIN_MC1_ON()
{
	HAL_GPIO_WritePin(ACIN_MC1_GPIO_Port, ACIN_MC1_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("ACIN_MC1_ON\r\n");
#endif
}
void sys_outctl_ACIN_MC2_ON()
{
	HAL_GPIO_WritePin(ACIN_MC2_GPIO_Port, ACIN_MC2_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("ACIN_MC2_ON\r\n");
#endif
}
void sys_outctl_SET_MP_ON()
{
	HAL_GPIO_WritePin(SET_MP_CTL_GPIO_Port, SET_MP_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("SET_MP_ON\r\n");
#endif
}
void sys_outctl_SET_METERING_ON()
{
	HAL_GPIO_WritePin(SET_METERING_CTL_GPIO_Port, SET_METERING_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("SET_METERING_ON\r\n");
#endif
}
void sys_outctl_SET_AC_EVSE_RESET_ON()
{
	HAL_GPIO_WritePin(SET_RESET_CTL_GPIO_Port, SET_RESET_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("SET_AC_EVSE_RESET_ON\r\n");
#endif
}
void sys_outctl_EVCC_PWR_ON()
{
	HAL_GPIO_WritePin(EVCC_PWR_CTL_GPIO_Port, EVCC_PWR_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("EVCC_PWR_ON\r\n");
#endif
}
void sys_outctl_EVCC_IO_OUT_ON()
{
	HAL_GPIO_WritePin(IO_OUT_CTL_GPIO_Port, IO_OUT_CTL_Pin, GPIO_PIN_SET);
#if ((__SYS_DEBUG__)==1)
	printf("EVCC_IO_OUT_ON\r\n");
#endif
}
void sys_outctl_RL_SH_OFF()
{
	HAL_GPIO_WritePin(RL_SH_CTL_GPIO_Port, RL_SH_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_SH_OFF\r\n");
#endif
}
void sys_outctl_RL_CC_OFF()
{
	HAL_GPIO_WritePin(RL_CC_CTL_GPIO_Port, RL_CC_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_CC_OFF\r\n");
#endif
}
void sys_outctl_RL_PP_OFF()
{
	HAL_GPIO_WritePin(RL_PP_CTL_GPIO_Port, RL_PP_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_PP_OFF\r\n");
#endif
}
void sys_outctl_RL_W1_OFF()
{
	HAL_GPIO_WritePin(RL_W1_CTL_GPIO_Port, RL_W1_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W1_OFF\r\n");
#endif
}
void sys_outctl_RL_W2_1_OFF()
{
	HAL_GPIO_WritePin(RL_W2_1_CTL_GPIO_Port, RL_W2_1_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W2_1_OFF\r\n");
#endif
}
void sys_outctl_RL_W2_2_OFF()
{
	HAL_GPIO_WritePin(RL_W2_2_CTL_GPIO_Port, RL_W2_2_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W2_2_OFF\r\n");
#endif
}
void sys_outctl_RL_W3_1_OFF()
{
	HAL_GPIO_WritePin(RL_W3_1_CTL_GPIO_Port, RL_W3_1_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W3_1_OFF\r\n");
#endif
}
void sys_outctl_RL_W3_2_OFF()
{
	HAL_GPIO_WritePin(RL_W3_2_CTL_GPIO_Port, RL_W3_2_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W3_2_OFF\r\n");
#endif
}
void sys_outctl_RL_W4_1_OFF()
{
	HAL_GPIO_WritePin(RL_W4_1_CTL_GPIO_Port, RL_W4_1_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W4_1_OFF\r\n");
#endif
}
void sys_outctl_RL_W4_2_OFF()
{
	HAL_GPIO_WritePin(RL_W4_2_CTL_GPIO_Port, RL_W4_2_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W4_2_OFF\r\n");
#endif
}
void sys_outctl_RL_W5_1_OFF()
{
	HAL_GPIO_WritePin(RL_W5_1_CTL_GPIO_Port, RL_W5_1_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W5_1_OFF\r\n");
#endif
}
void sys_outctl_RL_W5_2_OFF()
{
	HAL_GPIO_WritePin(RL_W5_2_CTL_GPIO_Port, RL_W5_2_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W5_2_OFF\r\n");
#endif
}
void sys_outctl_RL_W6_OFF()
{
	HAL_GPIO_WritePin(RL_W6_CTL_GPIO_Port, RL_W6_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W6_OFF\r\n");
#endif
}
void sys_outctl_RL_W7_OFF()
{
	HAL_GPIO_WritePin(RL_W7_CTL_GPIO_Port, RL_W7_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W7_OFF\r\n");
#endif
}
void sys_outctl_RL_W8_OFF()
{
	HAL_GPIO_WritePin(RL_W8_CTL_GPIO_Port, RL_W8_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W8_OFF\r\n");
#endif
}
void sys_outctl_RL_W9_OFF()
{
	HAL_GPIO_WritePin(RL_W9_CTL_GPIO_Port, RL_W9_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_W9_OFF\r\n");
#endif
}
void sys_outctl_RL_AL1_OFF()
{
	HAL_GPIO_WritePin(RL_AL1_CTL_GPIO_Port, RL_AL1_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("RL_AL1_OFF\r\n");
#endif
}
void sys_outctl_ACIN_MC1_OFF()
{
	HAL_GPIO_WritePin(ACIN_MC1_GPIO_Port, ACIN_MC1_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("ACIN_MC1_OFF\r\n");
#endif
}
void sys_outctl_ACIN_MC2_OFF()
{
	HAL_GPIO_WritePin(ACIN_MC2_GPIO_Port, ACIN_MC2_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("ACIN_MC2_OFF\r\n");
#endif
}
void sys_outctl_SET_MP_OFF()
{
	HAL_GPIO_WritePin(SET_MP_CTL_GPIO_Port, SET_MP_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("SET_MP_OFF\r\n");
#endif
}
void sys_outctl_SET_METERING_OFF()
{
	HAL_GPIO_WritePin(SET_METERING_CTL_GPIO_Port, SET_METERING_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("SET_METERING_OFF\r\n");
#endif
}
void sys_outctl_SET_AC_EVSE_RESET_OFF()
{
	HAL_GPIO_WritePin(SET_RESET_CTL_GPIO_Port, SET_RESET_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("SET_AC_EVSE_RESET_OFF\r\n");
#endif
}
void sys_outctl_EVCC_PWR_OFF()
{
	HAL_GPIO_WritePin(EVCC_PWR_CTL_GPIO_Port, EVCC_PWR_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("EVCC_PWR_OFF\r\n");
#endif
}
void sys_outctl_EVCC_IO_OUT_OFF()
{
	HAL_GPIO_WritePin(IO_OUT_CTL_GPIO_Port, IO_OUT_CTL_Pin, GPIO_PIN_RESET);
#if ((__SYS_DEBUG__)==1)
	printf("EVCC_IO_OUT_OFF\r\n");
#endif
}

void sys_outctl_OUTCTL_DELAY_100MSEC()
{
	if(0 == outctl_delay_flag)
	{
		EGTN_LIB_USERDELAY_set(&gDelay_outctl,100);
		EGTN_LIB_USERDELAY_start(&gDelay_outctl,DELAY_RENEW_OFF);
		outctl_delay_flag = 1;
	}
}
void sys_outctl_OUTCTL_DELAY_200MSEC()
{
	if(0 == outctl_delay_flag)
	{
		EGTN_LIB_USERDELAY_set(&gDelay_outctl,200);
		EGTN_LIB_USERDELAY_start(&gDelay_outctl,DELAY_RENEW_OFF);
		outctl_delay_flag = 1;
	}
}
void sys_outctl_OUTCTL_DELAY_300MSEC()
{
	if(0 == outctl_delay_flag)
	{
		EGTN_LIB_USERDELAY_set(&gDelay_outctl,300);
		EGTN_LIB_USERDELAY_start(&gDelay_outctl,DELAY_RENEW_OFF);
		outctl_delay_flag = 1;
	}
}
void sys_outctl_OUTCTL_DELAY_500MSEC()
{
	if(0 == outctl_delay_flag)
	{
		EGTN_LIB_USERDELAY_set(&gDelay_outctl,500);
		EGTN_LIB_USERDELAY_start(&gDelay_outctl,DELAY_RENEW_OFF);
		outctl_delay_flag = 1;
	}
}
void sys_outctl_OUTCTL_DELAY_1000MSEC()
{
	if(0 == outctl_delay_flag)
	{
		EGTN_LIB_USERDELAY_set(&gDelay_outctl,1000);
		EGTN_LIB_USERDELAY_start(&gDelay_outctl,DELAY_RENEW_OFF);
		outctl_delay_flag = 1;
	}
}
void sys_outctl_OUTCTL_DELAY_2000MSEC()
{
	if(0 == outctl_delay_flag)
	{
		EGTN_LIB_USERDELAY_set(&gDelay_outctl,2000);
		EGTN_LIB_USERDELAY_start(&gDelay_outctl,DELAY_RENEW_OFF);
		outctl_delay_flag = 1;
	}
}
void sys_outctl_OUTCTL_DELAY_5000MSEC()
{
	if(0 == outctl_delay_flag)
	{
		EGTN_LIB_USERDELAY_set(&gDelay_outctl,5000);
		EGTN_LIB_USERDELAY_start(&gDelay_outctl,DELAY_RENEW_OFF);
		outctl_delay_flag = 1;
	}
}

static sOUTCTL_TASK sys_outctl_task[EOUTCTL_MAX] =
{
		{sys_outctl_RL_SH_ON},
		{sys_outctl_RL_CC_ON},
		{sys_outctl_RL_PP_ON},
		{sys_outctl_RL_W1_ON},
		{sys_outctl_RL_W2_1_ON},
		{sys_outctl_RL_W2_2_ON},
		{sys_outctl_RL_W3_1_ON},
		{sys_outctl_RL_W3_2_ON},
		{sys_outctl_RL_W4_1_ON},
		{sys_outctl_RL_W4_2_ON},
		{sys_outctl_RL_W5_1_ON},
		{sys_outctl_RL_W5_2_ON},
		{sys_outctl_RL_W6_ON},
		{sys_outctl_RL_W7_ON},
		{sys_outctl_RL_W8_ON},
		{sys_outctl_RL_W9_ON},
		{sys_outctl_RL_AL1_ON},
		{sys_outctl_ACIN_MC1_ON},
		{sys_outctl_ACIN_MC2_ON},
		{sys_outctl_SET_MP_ON},
		{sys_outctl_SET_METERING_ON},
		{sys_outctl_SET_AC_EVSE_RESET_ON},
		{sys_outctl_EVCC_PWR_ON},
		{sys_outctl_EVCC_IO_OUT_ON},
		{sys_outctl_RL_SH_OFF},
		{sys_outctl_RL_CC_OFF},
		{sys_outctl_RL_PP_OFF},
		{sys_outctl_RL_W1_OFF},
		{sys_outctl_RL_W2_1_OFF},
		{sys_outctl_RL_W2_2_OFF},
		{sys_outctl_RL_W3_1_OFF},
		{sys_outctl_RL_W3_2_OFF},
		{sys_outctl_RL_W4_1_OFF},
		{sys_outctl_RL_W4_2_OFF},
		{sys_outctl_RL_W5_1_OFF},
		{sys_outctl_RL_W5_2_OFF},
		{sys_outctl_RL_W6_OFF},
		{sys_outctl_RL_W7_OFF},
		{sys_outctl_RL_W8_OFF},
		{sys_outctl_RL_W9_OFF},
		{sys_outctl_RL_AL1_OFF},
		{sys_outctl_ACIN_MC1_OFF},
		{sys_outctl_ACIN_MC2_OFF},
		{sys_outctl_SET_MP_OFF},
		{sys_outctl_SET_METERING_OFF},
		{sys_outctl_SET_AC_EVSE_RESET_OFF},
		{sys_outctl_EVCC_PWR_OFF},
		{sys_outctl_EVCC_IO_OUT_OFF},
		{sys_outctl_OUTCTL_DELAY_100MSEC},
		{sys_outctl_OUTCTL_DELAY_200MSEC},
		{sys_outctl_OUTCTL_DELAY_300MSEC},
		{sys_outctl_OUTCTL_DELAY_500MSEC},
		{sys_outctl_OUTCTL_DELAY_1000MSEC},
		{sys_outctl_OUTCTL_DELAY_2000MSEC},
		{sys_outctl_OUTCTL_DELAY_5000MSEC}
};

uint8_t EGTN_APP_SYS_outctl_write(eOUTCTL boutctl)
{
	uint8_t ret_value = EGTN_FALSE;
	eOUTCTL temp_outctlindex = boutctl;

	if((0 > temp_outctlindex) && (EOUTCTL_MAX < temp_outctlindex))
	{
		EGTN_LIB_LOGGING_print_file_line("!!!! outctl_push_index Not Supported");
	}
	else
	{
		EGTN_LIB_U8QUEUE_push_ring(&sys_outctl_queue, temp_outctlindex);
		ret_value = EGTN_TRUE;
	}

	return ret_value;
}

uint8_t sys_inctl_AC_INVER_DET()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(AC_INVER_DET_GPIO_Port, AC_INVER_DET_Pin))
	{
		ret_value = 1;
	}
	else
	{
		ret_value = 0;
	}

	return ret_value;
}
uint8_t sys_inctl_AC_REVER_DET()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(AC_REVER_DET_GPIO_Port, AC_REVER_DET_Pin))
	{
		ret_value = 1;
	}
	else
	{
		ret_value = 0;
	}

	return ret_value;
}
uint8_t sys_inctl_EVCC_IO_IN()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(IO_IN_CTL_GPIO_Port, IO_IN_CTL_Pin))
	{
		ret_value = 0;
	}
	else
	{
		ret_value = 1;
	}

	return ret_value;
}
uint8_t sys_inctl_EVCC_IO_OUT_AUX()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(IO_OUT_AUX_GPIO_Port, IO_OUT_AUX_Pin))
	{
		ret_value = 1;
	}
	else
	{
		ret_value = 0;
	}

	return ret_value;
}
uint8_t sys_inctl_ACIN_WD()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(ACIN_WD1_GPIO_Port, ACIN_WD1_Pin))
	{
		ret_value = 1;
	}
	else
	{
		ret_value = 0;
	}

	return ret_value;
}
uint8_t sys_inctl_EMG()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(I_EMG_GPIO_Port, I_EMG_Pin))
	{
		ret_value = 0;
	}
	else
	{
		ret_value = 1;
	}

	return ret_value;
}


uint8_t sys_inctl_SW1_2_3_4()
{
	uint8_t ret_value = 0;


	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W1_CTL_GPIO_Port, RL_W1_CTL_Pin))
	{
		ret_value |= 0x02;
	}
	else
	{
		ret_value |= 0x01;
	}

	if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(RL_W2_1_CTL_GPIO_Port, RL_W2_1_CTL_Pin))
	 & (GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W2_2_CTL_GPIO_Port, RL_W2_2_CTL_Pin)))
	{
		ret_value |= 0x08;
	}
	else if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(RL_W2_1_CTL_GPIO_Port, RL_W2_1_CTL_Pin))
		  & (GPIO_PIN_RESET == HAL_GPIO_ReadPin(RL_W2_2_CTL_GPIO_Port, RL_W2_2_CTL_Pin)))
	{
		ret_value |= 0x04;
	}
	else
	{
		ret_value |= 0x0C;
	}

	if((GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W3_1_CTL_GPIO_Port, RL_W3_1_CTL_Pin)))
	{
		ret_value |= 0x20;
	}
	else if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(RL_W3_1_CTL_GPIO_Port, RL_W3_1_CTL_Pin))
		  & (GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W3_2_CTL_GPIO_Port, RL_W3_2_CTL_Pin)))
	{
		ret_value |= 0x10;
	}
	else
	{
		ret_value |= 0x30;
	}

	if((GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W4_1_CTL_GPIO_Port, RL_W4_1_CTL_Pin)))
	{
		ret_value |= 0x80;
	}
	else if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(RL_W4_1_CTL_GPIO_Port, RL_W4_1_CTL_Pin))
		  & (GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W4_2_CTL_GPIO_Port, RL_W4_2_CTL_Pin)))
	{
		ret_value |= 0x40;
	}
	else
	{
		ret_value |= 0xC0;
	}

	return ret_value;
}

uint8_t sys_inctl_SW5_6_7_8()
{
	uint8_t ret_value = 0;

	if((GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W5_1_CTL_GPIO_Port, RL_W5_1_CTL_Pin)))
	{
		ret_value |= 0x02;
	}
	else if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(RL_W5_1_CTL_GPIO_Port, RL_W5_1_CTL_Pin))
		  & (GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W5_2_CTL_GPIO_Port, RL_W5_2_CTL_Pin)))
	{
		ret_value |= 0x01;
	}
	else
	{
		ret_value |= 0x03;
	}

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W6_CTL_GPIO_Port, RL_W6_CTL_Pin))
	{
		ret_value |= 0x80;
	}
	else
	{
		ret_value |= 0x40;
	}

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W7_CTL_GPIO_Port, RL_W7_CTL_Pin))
	{
		ret_value |= 0x10;
	}
	else
	{
		ret_value |= 0x20;
	}

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W8_CTL_GPIO_Port, RL_W8_CTL_Pin))
	{
		ret_value |= 0x80;
	}
	else
	{
		ret_value |= 0x40;
	}

	return ret_value;
}

uint8_t sys_inctl_SW9_10_SH_CC()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W9_CTL_GPIO_Port, RL_W9_CTL_Pin))
	{
		ret_value |= 0x01;
	}
	else
	{
		ret_value |= 0x02;
	}

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_PP_CTL_GPIO_Port, RL_PP_CTL_Pin))
	{
		ret_value |= 0x04;
	}
	else
	{
		ret_value |= 0x08;
	}

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_SH_CTL_GPIO_Port, RL_SH_CTL_Pin))
	{
		ret_value |= 0x20;
	}
	else
	{
		ret_value |= 0x10;
	}

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_CC_CTL_GPIO_Port, RL_CC_CTL_Pin))
	{
		ret_value |= 0x40;
	}
	else
	{
		ret_value |= 0x80;
	}

	return ret_value;
}

uint8_t sys_inctl_SW_ACLEAK_SETJIG_ACPWRIN()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_AL1_CTL_GPIO_Port, RL_AL1_CTL_Pin))
	{
		ret_value |= 0x01;
	}
	else
	{
		ret_value |= 0x02;
	}

	//TODO SETJIG input
	ret_value |= 0x0C;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(ACIN_WD1_GPIO_Port, ACIN_WD1_Pin))
	{
		ret_value |= 0x10;
	}
	else
	{
		ret_value |= 0x20;
	}

	ret_value |= 0xC0;

	return ret_value;
}

static sINCTL_TASK sys_inctl_task[EINCTL_MAX] =
{
		{sys_inctl_AC_INVER_DET},
		{sys_inctl_AC_REVER_DET},
		{sys_inctl_EVCC_IO_IN},
		{sys_inctl_EVCC_IO_OUT_AUX},
		{sys_inctl_ACIN_WD},
		{sys_inctl_EMG},
		{sys_inctl_SW1_2_3_4},
		{sys_inctl_SW5_6_7_8},
		{sys_inctl_SW9_10_SH_CC},
		{sys_inctl_SW_ACLEAK_SETJIG_ACPWRIN},
};

uint8_t EGTN_APP_SYS_inctl_read(eINCTL binctl)
{
	uint8_t ret_value = 0xff;
	eINCTL temp_inctlindex = binctl;

	if((0 > temp_inctlindex) && (EINCTL_MAX < temp_inctlindex))
	{
		EGTN_LIB_LOGGING_print_file_line("!!!! inctl_push_index Not Supported");
	}
	else
	{
		ret_value = (sys_inctl_task[temp_inctlindex].finctl)();
	}

	return ret_value;
}

void EGTN_APP_SYS_go_to_reboot()
{
    HAL_Delay(500);
    NVIC_SystemReset();
}

void EGTN_APP_SYS_startup()
{
	EGTN_LIB_USERDELAY_set(&gDelay_sys_periodic_loop_time,5);
}

void EGTN_APP_SYS_OUTCTL_process()
{
	uint16_t outctllen = 0;
	eOUTCTL outctlindex = 0;
	uint16_t i = 0;

	if(1 == outctl_delay_flag)
	{
		if(1 == EGTN_LIB_USERDELAY_isfired(&gDelay_outctl))
		{
			EGTN_LIB_USERDELAY_stop(&gDelay_outctl);
			outctl_delay_flag = 0;

			printf("OUTCTL_Delay_finish\r\n");
		}
	}


	if(0 == outctl_delay_flag)
	{
		outctllen = EGTN_LIB_U8QUEUE_comLen(&sys_outctl_queue);

		if(outctllen > 0)
		{
			for(i=0;i<outctllen;i++)
			{
				outctlindex = EGTN_LIB_U8QUEUE_get_byte(&sys_outctl_queue);

				(sys_outctl_task[outctlindex].foutctl)();

				if(1 == outctl_delay_flag)
				{
					break;
				}
			}
		}
	}
}

void EGTN_APP_SYS_main()
{
	EGTN_APP_SYS_OUTCTL_process();
}

void EGTN_APP_SYS_process()
{
	static uint16_t tick = 0;

	EGTN_LIB_USERDELAY_start(&gDelay_sys_periodic_loop_time, DELAY_RENEW_OFF);

    if(EGTN_LIB_USERDELAY_isfired(&gDelay_sys_periodic_loop_time))
    {
    	EGTN_APP_SYS_main();
#if ((__CP_CAL_DEBUG__) == 1)
    	if(tick > 200)
    	{
    		tick = 0;
        	EGTN_MW_CP_CAL_print();
    	}
    	else
    	{
    		tick++;
    	}
#endif
    	EGTN_MW_NTC_loop();

    	EGTN_MW_PP_CAL_main();

    	HAL_IWDG_Refresh(&hiwdg);

	  	EGTN_LIB_USERDELAY_start(&gDelay_sys_periodic_loop_time, DELAY_RENEW_ON);
    }

    EGTN_MW_CP_CAL_main();
}

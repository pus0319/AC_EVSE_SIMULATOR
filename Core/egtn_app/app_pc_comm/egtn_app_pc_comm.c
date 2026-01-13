/*
 * egtn_app_pc_comm.c
 *
 *  Created on: Jul 31, 2025
 *      Author: USER
 */

#include "egtn_app_pc_comm.h"

static uint8_t pc_comm_ring_buffer[PC_COMM_RING_BUFFER_SIZE];
static s_EGTN_LIB_QUEUE pc_comm_queue = {pc_comm_ring_buffer, PC_COMM_RING_BUFFER_SIZE, 0, 0, 0};

static sPC_COMM_INFO pc_comm_info =
{
		0,			//uint8_t found_frame;
		0,			//uint8_t frame_interpret_flag;
		{'\0', },	//uint8_t rx_buf[PC_COMM_RX_BUFFER_SIZE];
		0,			//uint16_t rx_cnt;
		{'\0', },	//uint8_t rx_cmd[PC_COMM_RX_CMD_MAX_LENGTH];
		{'\0', },	//uint8_t rx_data[PC_COMM_RX_DATA_MAX_LENGTH];

		{'\0', },	//uint8_t tx_buf[PC_COMM_TX_BUFFER_SIZE];
		0,			//uint16_t tx_cnt;
		0,			//uint8_t tx_flag;
		0			//uint8_t resv_flag;
};

void cmd_set_start_frame(ePC_COMM_CMD_LIST blist);
void cmd_set_end_frame(ePC_COMM_CMD_LIST blist);

void cmd_in_simul_info(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : RQ CMD IN OK\r\n");
}
void cmd_out_simul_info(uint8_t* data)	//TODO : change parameter : -> ac_evse_simulator.~~~~
{
	//int i=0;

	uint8_t tempbuf[100] = {'\0', };
	//uint32_t temp_u32_t = 0x00000000;
	uint16_t temp_u16_t = 0x0000;
	int16_t temp_16_t = 0x0000;
	uint8_t temp_u8_t = 0x00;

	//uint32_t temp_cksum_total = 0x00000000;

	const char* simul_version = AC_EVSE_SIMUL_VERSION;

	uint8_t dm_value_buf[20] = {0, };
	uint32_t temp_vrms = 0;
	uint32_t temp_irms = 0;

	double cp_h_final_volt = 0;
	double cp_l_final_volt = 0;

	//EGTN_LIB_LOGGING_printf("PC COMM : RQ CMD OUT struct...\r\n");

#if 1	// TODO 250806 is test value

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_INFO);

	memcpy(&(pc_comm_info.tx_buf[pc_comm_info.tx_cnt]), simul_version, sizeof(char) * strlen(AC_EVSE_SIMUL_VERSION));
	pc_comm_info.tx_cnt += strlen(AC_EVSE_SIMUL_VERSION);

	if(1 == EGTN_APP_DM_get_value(dm_value_buf))
	{
		temp_vrms = ((((uint32_t)dm_value_buf[4] << 8) & 0x0000FF00) + (((uint32_t)dm_value_buf[5]) & 0x000000FF));
		temp_irms = ((((uint32_t)dm_value_buf[6] << 24) & 0xFF000000) + (((uint32_t)dm_value_buf[7] << 16) & 0x00FF0000) + (((uint32_t)dm_value_buf[8] << 8) & 0x0000FF00) + (((uint32_t)dm_value_buf[9]) & 0x000000FF));
	}
	else
	{
		temp_vrms = 0;
		temp_irms = 0;
	}

	temp_u16_t = temp_vrms / 10;
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u16_t = temp_irms / 10;
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u16_t = EGTN_MW_NTC_get_temp() * 10;
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u8_t = EGTN_APP_SYS_inctl_read(SW1_2_3_4);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = EGTN_APP_SYS_inctl_read(SW5_6_7_8);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = EGTN_APP_SYS_inctl_read(SW9_10_SH_CC);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = EGTN_APP_SYS_inctl_read(SW_ACLEAK_SETJIG_ACPWRIN);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0xFF;	//ctl state #5
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0xFF;	//ctl state #6
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0xFF;	//ctl state #7
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0xFF;	//ctl state #8
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0x00;	//alarm_warning #1
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0x00;	//alarm_warning #2
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0x00;	//alarm_warning #3
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0x00;	//alarm_warning #4
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0x00;	//alarm_warning #5
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0x00;	//alarm_warning #6
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0x00;	//alarm_warning #7
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = 0x00;	//alarm_warning #8
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	cp_h_final_volt = EGTN_MW_CP_CAL_get_h_final_voltage();
	cp_l_final_volt = EGTN_MW_CP_CAL_get_l_final_voltage();

	temp_u16_t = (uint16_t)(cp_h_final_volt * 10);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_16_t = (int16_t)(cp_l_final_volt * 10);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u16_t = ((uint16_t)EGTN_MW_CP_CAL_get_duty());
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u16_t = EGTN_MW_CP_CAL_get_cp_stat();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u8_t = EGTN_APP_AESIMUL_get_cpif_fault();	// cp fault stat
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = EGTN_APP_AESIMUL_get_cp_hsts();	// cp hsts
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_16_t = (int16_t)EGTN_MW_PP_CAL_get_voltage_x10();	// pp voltage
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u8_t = EGTN_APP_AESIMUL_get_cable_type();		// cable type
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_16_t = EGTN_APP_AESIMUL_get_setjig_stat();		// setjig stat
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_16_t = EGTN_APP_AESIMUL_get_simul_act();		// simul act
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_16_t = EGTN_APP_AESIMUL_get_simul_stat();		// simul stat
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

#if 0
	temp_u8_t = EGTN_APP_AESIMUL_get_simul_test_total_quantity();		// total_quantity
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = EGTN_APP_AESIMUL_get_simul_test_current_quantity();		// current_quantity
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
#else
	temp_16_t = EGTN_APP_AESIMUL_get_simul_test_total_quantity();		// total_quantity
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_16_t = EGTN_APP_AESIMUL_get_simul_test_current_quantity();		// current_quantity
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

#endif

	temp_16_t = EGTN_APP_AESIMUL_get_simul_fault_code();		// simul error code
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_INFO);

#endif

	//EGTN_LIB_LOGGING_printf("PC COMM : RQ CMD OUT struct OK\r\n");
}

void cmd_in_connect_evse_info(uint8_t* in_data)
{

}
void cmd_out_connect_evse_info(uint8_t* data)	//TODO : change parameter : -> ac_evse_simulator.~~~~
{
	uint8_t tempbuf[100] = {'\0', };
	uint32_t temp_u32_t = 0x00000000;
	uint16_t temp_u16_t = 0x0000;
	uint8_t temp_u8_t = 0x00;

	cmd_set_start_frame(PC_COMM_CMD_CNT_EVSE_INFO);

	memset(&(pc_comm_info.tx_buf[pc_comm_info.tx_cnt]),'\0',15);
	memcpy(&(pc_comm_info.tx_buf[pc_comm_info.tx_cnt]), EGTN_APP_AESIMUL_get_ac_evse_connected_evse_model(), sizeof(char) * strlen(EGTN_APP_AESIMUL_get_ac_evse_connected_evse_model()));
	pc_comm_info.tx_cnt += 15;

	memcpy(&(pc_comm_info.tx_buf[pc_comm_info.tx_cnt]), "G0010101", sizeof(char) * 8);
	pc_comm_info.tx_cnt += 8;

	temp_u16_t = EGTN_APP_AESIMUL_get_ac_evse_connected_out_voltage();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u16_t = EGTN_APP_AESIMUL_get_ac_evse_connected_out_current();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u16_t = EGTN_APP_AESIMUL_get_ac_evse_connected_internal_temp();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u32_t = EGTN_APP_AESIMUL_get_ac_evse_connected_active_energy();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u32_to_u8one(temp_u32_t, 3), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u32_to_u8one(temp_u32_t, 2), &tempbuf[2]);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u32_to_u8one(temp_u32_t, 1), &tempbuf[4]);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u32_to_u8one(temp_u32_t, 0), &tempbuf[6]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[4];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[5];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[6];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[7];

	temp_u16_t = EGTN_APP_AESIMUL_get_ac_evse_connected_cp_state();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u16_t = EGTN_APP_AESIMUL_get_ac_evse_connected_max_current();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u8_t = EGTN_APP_AESIMUL_get_ac_evse_connected_alarm_fault1();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u8_t = EGTN_APP_AESIMUL_get_ac_evse_connected_alarm_fault2();
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	cmd_set_end_frame(PC_COMM_CMD_CNT_EVSE_INFO);
}

void cmd_in_force_instop(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQF001 CMD IN OK\r\n");

	//TODO 250806 force instop mothed need
	EGTN_APP_AESIMUL_set_new_mode(SIMUL_MODE_STANDBY);
}

void cmd_in_simul_reset(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQF000 CMD IN OK\r\n");
	printf("force system reset_.... go to reset \r\n");
    HAL_Delay(500);
    NVIC_SystemReset();
}

void cmd_in_set_manual_mode(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0000 CMD IN OK\r\n");
	EGTN_APP_AESIMUL_set_new_mode(SIMUL_MODE_MANUAL);
}

void cmd_in_manual_all_default(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0001 CMD IN OK\r\n");

	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		//TODO 250806 cp stat, cp short, cp pe, cp diode, cp hsts, pp, leakage, evse input
	}
	else
	{

	}
}

void cmd_in_manual_cp_a(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0100 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_A);
	}
}

void cmd_in_manual_cp_b_basic(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0101 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_B_BASIC);
	}
}
void cmd_in_manual_cp_b_high(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0102 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_B_HIGH);
	}
}
void cmd_in_manual_cp_b_low(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0103 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_B_LOW);
	}
}
void cmd_in_manual_cp_c_basic(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0104 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_C_BASIC);
	}
}
void cmd_in_manual_cp_c_high(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0105 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_C_HIGH);
	}
}
void cmd_in_manual_cp_c_low(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0106 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_C_LOW);
	}
}
void cmd_in_manual_cp_d_basic(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0107 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_D_BASIC);
	}
}
void cmd_in_manual_cp_d_high(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0108 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_D_HIGH);
	}
}
void cmd_in_manual_cp_d_low(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_D_LOW);
	}
}
void cmd_in_manual_cp_sh_open(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_sh_ctl(EGTN_OFF);
	}
}
void cmd_in_manual_cp_sh_close(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_sh_ctl(EGTN_ON);
	}
}
void cmd_in_manual_cp_pe_open(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_pe_ctl(EGTN_ON);
	}
}
void cmd_in_manual_cp_pe_close(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_pe_ctl(EGTN_OFF);
	}
}
void cmd_in_manual_cp_diode_open(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_diode_ctl(EGTN_OFF);
	}
}
void cmd_in_manual_cp_diode_close(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_diode_ctl(EGTN_ON);
	}
}
void cmd_in_manual_cp_hsts_r1300(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_hsts_ctl(SIMUL_CP_HSTS_R1300);
	}
}
void cmd_in_manual_cp_hsts_r270(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cp_hsts_ctl(SIMUL_CP_HSTS_R270);
	}
}
void cmd_in_manual_cable_type_a_b(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cable_type(SIMUL_CABLE_TYPE_A_B);
	}
}
void cmd_in_manual_cable_type_c(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_cable_type(SIMUL_CABLE_TYPE_C);
	}
}
void cmd_in_manual_pp_enable(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_pp_ctl(EGTN_ON);
	}
}
void cmd_in_manual_pp_disable(uint8_t* in_data)
{
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_pp_ctl(EGTN_OFF);
	}
}
void cmd_in_manual_leakage_disable(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0300 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_DISABLE);
	}
}
void cmd_in_manual_leakage_0p3sec(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0301 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_0P3SEC);
	}
}
void cmd_in_manual_leakage_0p5sec(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0302 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_0P5SEC);
	}
}
void cmd_in_manual_leakage_0p7sec(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0303 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_0P7SEC);
	}
}
void cmd_in_manual_leakage_1p0sec(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0304 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_1P0SEC);
	}
}
void cmd_in_manual_evse_input_on(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0400 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_evse_input_ctl(EGTN_ON);
	}
}
void cmd_in_manual_evse_input_off(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ0401 CMD IN OK\r\n");
	if(SIMUL_MODE_MANUAL == EGTN_APP_AESIMUL_get_mode())
	{
		EGTN_APP_AESIMUL_set_evse_input_ctl(EGTN_OFF);
	}
}
void cmd_in_set_auto_mode(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_mode(SIMUL_MODE_AUTO);
}
void cmd_in_auto_pwr_in_test_start(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_auto_test_start(SIMUL_AUTO_PWR_IN_TEST);
}
void cmd_in_auto_pwr_in_test_pause(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_PAUSE);
}
void cmd_in_auto_pwr_in_test_exit_pwron(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON);
}
void cmd_in_auto_pwr_in_test_exit_pwroff(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_OFF);
}
void cmd_in_auto_pwr_in_test_timeout_60sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC);
}
void cmd_in_auto_pwr_in_test_timeout_120sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC);
}
void cmd_in_auto_pwr_in_test_timeout_180sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC);
}
void cmd_in_auto_pwr_in_test_stop(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_FORCE_FINISH);
}
void cmd_in_auto_pwr_in_test_parameter_req(uint8_t* in_data)
{

}
void cmd_out_auto_pwr_in_test_parameter_req(uint8_t* data)
{
	uint8_t tempbuf[100] = {'\0', };
	uint8_t	temp_u8_t = 0x00;
	int16_t temp_u16_t = 0x0000;

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_PARAMETER_REQ);

	temp_u8_t = (uint8_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u16_t = (uint16_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_PARAMETER_REQ);
}
void cmd_in_auto_pwr_in_test_producer_order_req(uint8_t* in_data)
{

}
void cmd_out_auto_pwr_in_test_producer_order_req(uint8_t* data)
{
	uint8_t tempbuf[100] = {'\0', };
	uint16_t temp_u16_t = 0x0000;

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_PRODUCER_ORDER_REQ);

	temp_u16_t = EGTN_APP_AESIMUL_get_simul_test_action_order(SIMUL_AUTO_PWR_IN_TEST);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_PRODUCER_ORDER_REQ);
}
void cmd_in_auto_basic_test_start(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_auto_test_start(SIMUL_AUTO_BASIC_TEST);
}
void cmd_in_auto_basic_test_pause(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_PAUSE);
}
void cmd_in_auto_basic_test_exit_pwron(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON);
}
void cmd_in_auto_basic_test_exit_pwroff(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_OFF);
}
void cmd_in_auto_basic_test_timeout_60sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC);
}
void cmd_in_auto_basic_test_timeout_120sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC);
}
void cmd_in_auto_basic_test_timeout_180sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC);
}
void cmd_in_auto_basic_test_stop(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_FORCE_FINISH);
}
void cmd_in_auto_basic_test_parameter_req(uint8_t* in_data)
{

}
void cmd_out_auto_basic_test_parameter_req(uint8_t* data)
{
	uint8_t tempbuf[100] = {'\0', };
	uint8_t	temp_u8_t = 0x00;
	int16_t temp_u16_t = 0x0000;

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_PARAMETER_REQ);

	temp_u8_t = (uint8_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u16_t = (uint16_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_PARAMETER_REQ);
}
void cmd_in_auto_basic_test_producer_order_req(uint8_t* in_data)
{
	//EGTN_LIB_LOGGING_printf("PC COMM : SQ1290 CMD IN OK\r\n");
}

void cmd_out_auto_basic_test_producer_order_req(uint8_t* data)
{
	uint8_t tempbuf[100] = {'\0', };
	uint16_t temp_u16_t = 0x0000;

	//EGTN_LIB_LOGGING_printf("PC COMM : SQ1290 CMD OUT..\r\n");

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_PRODUCER_ORDER_REQ);

	temp_u16_t = EGTN_APP_AESIMUL_get_simul_test_action_order(SIMUL_AUTO_BASIC_TEST);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_PRODUCER_ORDER_REQ);

	//EGTN_LIB_LOGGING_printf("PC COMM : SQ1290 CMD IN OK\r\n");
}
void cmd_in_auto_leakage_c_test_start(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_auto_test_start(SIMUL_AUTO_LEAKAGE_C_TEST);
}
void cmd_in_auto_leakage_c_test_pause(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_PAUSE);
}
void cmd_in_auto_leakage_c_test_exit_pwron(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON);
}
void cmd_in_auto_leakage_c_test_exit_pwroff(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_OFF);
}
void cmd_in_auto_leakage_c_test_timeout_60sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC);
}
void cmd_in_auto_leakage_c_test_timeout_120sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC);
}
void cmd_in_auto_leakage_c_test_timeout_180sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC);
}
void cmd_in_auto_leakage_c_test_l_0p3sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_leakage_ctl(SIMUL_LEAKAGE_CTL_0P3SEC);
}
void cmd_in_auto_leakage_c_test_l_0p5sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_leakage_ctl(SIMUL_LEAKAGE_CTL_0P5SEC);
}
void cmd_in_auto_leakage_c_test_l_0p7sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_leakage_ctl(SIMUL_LEAKAGE_CTL_0P7SEC);
}
void cmd_in_auto_leakage_c_test_l_1p0sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_leakage_ctl(SIMUL_LEAKAGE_CTL_1P0SEC);
}
void cmd_in_auto_leakage_c_test_stop(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_FORCE_FINISH);
}
void cmd_in_auto_leakage_c_test_parameter_req(uint8_t* in_data)
{

}
void cmd_out_auto_leakage_c_test_parameter_req(uint8_t* data)
{
	uint8_t tempbuf[100] = {'\0', };
	uint8_t	temp_u8_t = 0x00;
	int16_t temp_u16_t = 0x0000;

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_PARAMETER_REQ);

	temp_u8_t = (uint8_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u16_t = (uint16_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	temp_u16_t = (uint16_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_LEAKAGE_CTL);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_PARAMETER_REQ);
}
void cmd_in_auto_leakage_c_test_producer_order_req(uint8_t* in_data)
{

}
void cmd_out_auto_leakage_c_test_producer_order_req(uint8_t* data)
{
	uint8_t tempbuf[100] = {'\0', };
	uint16_t temp_u16_t = 0x0000;

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_PRODUCER_ORDER_REQ);

	temp_u16_t = EGTN_APP_AESIMUL_get_simul_test_action_order(SIMUL_AUTO_LEAKAGE_C_TEST);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_PRODUCER_ORDER_REQ);
}

void cmd_in_auto_option_test_start(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_auto_test_start(SIMUL_AUTO_OPTION_TEST);
}
void cmd_in_auto_option_test_pause(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_PAUSE);
}
void cmd_in_auto_option_test_exit_pwron(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON);
}
void cmd_in_auto_option_test_exit_pwroff(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_OFF);
}
void cmd_in_auto_option_test_timeout_60sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC);
}
void cmd_in_auto_option_test_timeout_120sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC);
}
void cmd_in_auto_option_test_timeout_180sec(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC);
}
void cmd_in_auto_option_test_stop(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_FORCE_FINISH);
}
void cmd_in_auto_option_test_parameter_req(uint8_t* in_data)
{

}
void cmd_out_auto_option_test_parameter_req(uint8_t* data)
{
	uint8_t tempbuf[100] = {'\0', };
	uint8_t	temp_u8_t = 0x00;
	int16_t temp_u16_t = 0x0000;

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_PARAMETER_REQ);

	temp_u8_t = (uint8_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(temp_u8_t, tempbuf);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];

	temp_u16_t = (uint16_t)EGTN_APP_AESIMUL_get_simul_test_parameter(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_PARAMETER_REQ);
}
void cmd_in_auto_option_test_producer_order_req(uint8_t* in_data)
{

}
void cmd_out_auto_option_test_producer_order_req(uint8_t* data)
{
	uint8_t tempbuf[100] = {'\0', };
	uint16_t temp_u16_t = 0x0000;

	cmd_set_start_frame(PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_PRODUCER_ORDER_REQ);

	temp_u16_t = EGTN_APP_AESIMUL_get_simul_test_action_order(SIMUL_AUTO_OPTION_TEST);
	memset(tempbuf,'\0',100);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 1), tempbuf);
	EGTN_LIB_BYTE_TO_HEXASCII(EGTN_LIB_BITOP_ext_u16_to_u8one(temp_u16_t, 0), &tempbuf[2]);
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[0];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[1];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[2];
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = tempbuf[3];

	cmd_set_end_frame(PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_PRODUCER_ORDER_REQ);
}

void cmd_in_auto_total_test_start(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_auto_total_test_start();
}
void cmd_in_auto_total_test_pause(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_PAUSE);
}
void cmd_in_auto_total_test_stop(uint8_t* in_data)
{
	EGTN_APP_AESIMUL_auto_total_test_stop();
	EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_FORCE_FINISH);

}

sPC_COMM_CMD_TASK pc_comm_cmd_task_list[PC_COMM_CMD_LIST_END] =
{
	{"RQ",1,cmd_in_simul_info,cmd_out_simul_info},	//PC_COMM_CMD_SIMUL_INFO
	{"RE",1,cmd_in_connect_evse_info,cmd_out_connect_evse_info},	//PC_COMM_CMD_CNT_EVSE_INFO
	{"RC",0,NULL,NULL},	//PC_COMM_CMD_CNT_EVSE_CSMS_INFO
	{"SQF001",0,cmd_in_force_instop,NULL},	//PC_COMM_CMD_FORCE_INSTOP
	{"SQF000",0,cmd_in_simul_reset,NULL},	//PC_COMM_CMD_SIMUL_RESET
	{"SQF100",0,NULL,NULL},	//PC_COMM_CMD_SIMUL_INTERNAL_TEST_START
	{"SQF101",0,NULL,NULL},	//PC_COMM_CMD_SIMUL_INTERNAL_TEST_PAUSE
	{"SQF199",0,NULL,NULL},	//PC_COMM_CMD_SIMUL_INTERNAL_TEST_STOP
	{"SQ0000",0,cmd_in_set_manual_mode,NULL},	//PC_COMM_CMD_SIMUL_SET_MANUAL_MODE
	{"SQ0001",0,cmd_in_manual_all_default,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_ALL_DEFAULT
	{"SQ0100",0,cmd_in_manual_cp_a,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_A
	{"SQ0101",0,cmd_in_manual_cp_b_basic,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_B_BASIC
	{"SQ0102",0,cmd_in_manual_cp_b_high,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_B_HIGH
	{"SQ0103",0,cmd_in_manual_cp_b_low,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_B_LOW
	{"SQ0104",0,cmd_in_manual_cp_c_basic,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_C_BASIC
	{"SQ0105",0,cmd_in_manual_cp_c_high,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_C_HIGH
	{"SQ0106",0,cmd_in_manual_cp_c_low,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_C_LOW
	{"SQ0107",0,cmd_in_manual_cp_d_basic,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_D_BASIC
	{"SQ0108",0,cmd_in_manual_cp_d_high,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_D_HIGH
	{"SQ0109",0,cmd_in_manual_cp_d_low,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_D_LOW
	{"SQ0110",0,cmd_in_manual_cp_sh_open,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_SH_OPEN
	{"SQ0111",0,cmd_in_manual_cp_sh_close,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_SH_CLOSE
	{"SQ0112",0,cmd_in_manual_cp_pe_open,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_PE_OPEN
	{"SQ0113",0,cmd_in_manual_cp_pe_close,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_PE_CLOSE
	{"SQ0114",0,cmd_in_manual_cp_diode_open,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_DIODE_OPEN
	{"SQ0115",0,cmd_in_manual_cp_diode_close,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_DIODE_CLOSE
	{"SQ0120",0,cmd_in_manual_cp_hsts_r1300,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_HSTS_R1300
	{"SQ0121",0,cmd_in_manual_cp_hsts_r270,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CP_HSTS_R270
	{"SQ0130",0,cmd_in_manual_cable_type_a_b,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CABLE_TYPE_A_B
	{"SQ0131",0,cmd_in_manual_cable_type_c,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_CABLE_TYPE_C
	{"SQ0200",0,cmd_in_manual_pp_enable,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_PP_ENABLE
	{"SQ0201",0,cmd_in_manual_pp_disable,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_PP_DISABLE
	{"SQ0300",0,cmd_in_manual_leakage_disable,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_LEAKAGE_DISABLE
	{"SQ0301",0,cmd_in_manual_leakage_0p3sec,NULL},	//PC_COMM_CMD_SIMUL_MANUAL_LEAKAGE_0P3SEC
	{"SQ0302",0,cmd_in_manual_leakage_0p5sec,NULL}, //PC_COMM_CMD_SIMUL_MANUAL_LEAKAGE_0P5SEC
	{"SQ0303",0,cmd_in_manual_leakage_0p7sec,NULL}, //PC_COMM_CMD_SIMUL_MANUAL_LEAKAGE_0P7SEC
	{"SQ0304",0,cmd_in_manual_leakage_1p0sec,NULL}, //PC_COMM_CMD_SIMUL_MANUAL_LEAKAGE_1P0SEC
	{"SQ0400",0,cmd_in_manual_evse_input_on,NULL}, //PC_COMM_CMD_SIMUL_MANUAL_EVSE_INPUT_ON
	{"SQ0401",0,cmd_in_manual_evse_input_off,NULL}, //PC_COMM_CMD_SIMUL_MANUAL_EVSE_INPUT_OFF
	{"SQ1000",0,cmd_in_set_auto_mode,NULL}, //PC_COMM_CMD_SIMUL_SET_AUTO_MODE
	{"SQ1100",0,cmd_in_auto_pwr_in_test_start,NULL}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_START
	{"SQ1101",0,cmd_in_auto_pwr_in_test_pause,NULL}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_PAUSE
	{"SQ1110",0,cmd_in_auto_pwr_in_test_exit_pwron,NULL}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_EXIT_PWRON
	{"SQ1111",0,cmd_in_auto_pwr_in_test_exit_pwroff,NULL}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_EXIT_PWROFF
	{"SQ1180",0,cmd_in_auto_pwr_in_test_timeout_60sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_TIMEOUT_60SEC
	{"SQ1181",0,cmd_in_auto_pwr_in_test_timeout_120sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_TIMEOUT_120SEC
	{"SQ1182",0,cmd_in_auto_pwr_in_test_timeout_180sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_TIMEOUT_180SEC
	{"SQ1199",0,cmd_in_auto_pwr_in_test_stop,NULL}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_STOP
	{"SQ1198",1,cmd_in_auto_pwr_in_test_parameter_req,cmd_out_auto_pwr_in_test_parameter_req}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_PARAMETER_REQ
	{"SQ1190",1,cmd_in_auto_pwr_in_test_producer_order_req,cmd_out_auto_pwr_in_test_producer_order_req}, //PC_COMM_CMD_SIMUL_AUTO_PWR_IN_TEST_PRODUCER_ORDER_REQ
	{"SQ1200",0,cmd_in_auto_basic_test_start,NULL}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_START
	{"SQ1201",0,cmd_in_auto_basic_test_pause,NULL}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_PAUSE
	{"SQ1210",0,cmd_in_auto_basic_test_exit_pwron,NULL}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_EXIT_PWRON
	{"SQ1211",0,cmd_in_auto_basic_test_exit_pwroff,NULL}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_EXIT_PWROFF
	{"SQ1280",0,cmd_in_auto_basic_test_timeout_60sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_TIMEOUT_60SEC
	{"SQ1281",0,cmd_in_auto_basic_test_timeout_120sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_TIMEOUT_120SEC
	{"SQ1282",0,cmd_in_auto_basic_test_timeout_180sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_TIMEOUT_180SEC
	{"SQ1299",0,cmd_in_auto_basic_test_stop,NULL}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_STOP
	{"SQ1298",1,cmd_in_auto_basic_test_parameter_req,cmd_out_auto_basic_test_parameter_req}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_PARAMETER_REQ
	{"SQ1290",1,cmd_in_auto_basic_test_producer_order_req,cmd_out_auto_basic_test_producer_order_req}, //PC_COMM_CMD_SIMUL_AUTO_BASIC_TEST_PRODUCER_ORDER_REQ
	{"SQ1300",0,cmd_in_auto_leakage_c_test_start,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_START
	{"SQ1301",0,cmd_in_auto_leakage_c_test_pause,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_PAUSE
	{"SQ1310",0,cmd_in_auto_leakage_c_test_exit_pwron,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_EXIT_PWRON
	{"SQ1311",0,cmd_in_auto_leakage_c_test_exit_pwroff,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_EXIT_PWROFF
	{"SQ1380",0,cmd_in_auto_leakage_c_test_timeout_60sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_TIMEOUT_60SEC
	{"SQ1381",0,cmd_in_auto_leakage_c_test_timeout_120sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_TIMEOUT_120SEC
	{"SQ1382",0,cmd_in_auto_leakage_c_test_timeout_180sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_TIMEOUT_180SEC
	{"SQ1383",0,cmd_in_auto_leakage_c_test_l_0p3sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_L_0P3SEC
	{"SQ1384",0,cmd_in_auto_leakage_c_test_l_0p5sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_L_0P5SEC
	{"SQ1385",0,cmd_in_auto_leakage_c_test_l_0p7sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_L_0P7SEC
	{"SQ1386",0,cmd_in_auto_leakage_c_test_l_1p0sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_L_1P0SEC
	{"SQ1399",0,cmd_in_auto_leakage_c_test_stop,NULL}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_STOP
	{"SQ1398",1,cmd_in_auto_leakage_c_test_parameter_req,cmd_out_auto_leakage_c_test_parameter_req}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_PARAMETER_REQ
	{"SQ1390",1,cmd_in_auto_leakage_c_test_producer_order_req,cmd_out_auto_leakage_c_test_producer_order_req}, //PC_COMM_CMD_SIMUL_AUTO_LEAKAGE_C_TEST_PRODUCER_ORDER_REQ
	{"SQ1400",0,cmd_in_auto_option_test_start,NULL}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_START
	{"SQ1401",0,cmd_in_auto_option_test_pause,NULL}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_PAUSE
	{"SQ1410",0,cmd_in_auto_option_test_exit_pwron,NULL}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_EXIT_PWRON
	{"SQ1411",0,cmd_in_auto_option_test_exit_pwroff,NULL}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_EXIT_PWROFF
	{"SQ1480",0,cmd_in_auto_option_test_timeout_60sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_TIMEOUT_60SEC
	{"SQ1481",0,cmd_in_auto_option_test_timeout_120sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_TIMEOUT_120SEC
	{"SQ1482",0,cmd_in_auto_option_test_timeout_180sec,NULL}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_TIMEOUT_180SEC
	{"SQ1499",0,cmd_in_auto_option_test_stop,NULL}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_STOP
	{"SQ1498",1,cmd_in_auto_option_test_parameter_req,cmd_out_auto_option_test_parameter_req}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_PARAMETER_REQ
	{"SQ1490",1,cmd_in_auto_option_test_producer_order_req,cmd_out_auto_option_test_producer_order_req}, //PC_COMM_CMD_SIMUL_AUTO_OPTION_TEST_PRODUCER_ORDER_REQ
	{"SQ1500",0,cmd_in_auto_total_test_start,NULL},//PC_COMM_CMD_SUMIL_AUTO_TOTAL_TEST_START,
	{"SQ1501",0,cmd_in_auto_total_test_pause,NULL},//PC_COMM_CMD_SUMIL_AUTO_TOTAL_TEST_PAUSE,
	{"SQ1599",0,cmd_in_auto_total_test_stop,NULL}//PC_COMM_CMD_SUMIL_AUTO_TOTAL_TEST_STOP,
};

void cmd_set_start_frame(ePC_COMM_CMD_LIST blist)
{
	if(PC_COMM_CMD_LIST_END <= blist)	return;

	pc_comm_info.tx_cnt = 0;
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = PC_COMM_PROTOCOL_STX;

	memcpy(&(pc_comm_info.tx_buf[pc_comm_info.tx_cnt]), pc_comm_cmd_task_list[blist].cmd, sizeof(char) * strlen(AC_EVSE_SIMUL_VERSION));
	pc_comm_info.tx_cnt += strlen(pc_comm_cmd_task_list[blist].cmd);
}
void cmd_set_end_frame(ePC_COMM_CMD_LIST blist)
{
	int i = 0;
	int frame_cmd_start_index = 1;
	int frame_data_end_index = 0;

	uint32_t temp_cksum_total = 0x00000000;

	if(PC_COMM_CMD_LIST_END <= blist)	return;

	frame_data_end_index = frame_cmd_start_index + strlen(pc_comm_cmd_task_list[blist].cmd) + pc_comm_info.tx_cnt;

	for(i=frame_cmd_start_index ; i<frame_data_end_index ; i++)
	{
		temp_cksum_total = temp_cksum_total + pc_comm_info.tx_buf[i];
	}

	temp_cksum_total = temp_cksum_total % 256;

	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = PC_COMM_PROTOCOL_ETX;
	pc_comm_info.tx_buf[pc_comm_info.tx_cnt++] = (uint8_t)temp_cksum_total;

	pc_comm_info.tx_flag = 1;
}

static gUserDelay gDelay_pc_comm_periodic_loop_time;

void app_pc_comm_framesearch()
{
	uint16_t rxlen = 0;
	uint8_t rxdata = 0x00;
	uint16_t rxdata_current_pointer = 0;
	uint16_t stx_pointer = 0;
	//uint16_t etx_pointer = 0;

	ePC_COMM_PROTOCOL_SEARCH_STEP search_step = PC_COMM_PROTOCOL_SEARCH_STEP_STANDBY;

	uint32_t cksum_data_total = 0x00000000;
	uint32_t cksum_cal_data = 000;
	uint8_t chsum_rx_data = 0x00;

	uint16_t i = 0;
	uint16_t j = 0;

	rxlen = EGTN_LIB_U8QUEUE_comLen(&pc_comm_queue);

	if(PC_COMM_PROTOCOL_SEARCH_MIN_LENGTH > rxlen)
	{
		return;
	}

	for(i=0;i<rxlen;i++)
	{
		rxdata_current_pointer = pc_comm_queue.action_pointer;

		rxdata = EGTN_LIB_U8QUEUE_get_byte(&pc_comm_queue);

		switch(search_step)
		{
			case PC_COMM_PROTOCOL_SEARCH_STEP_STANDBY :
				if(PC_COMM_PROTOCOL_STX == rxdata)
				{
					search_step = PC_COMM_PROTOCOL_SEARCH_STEP_STX_EXIST;
					stx_pointer = rxdata_current_pointer;
					pc_comm_info.rx_cnt = 1;
					cksum_data_total = 0;
				}
			break;
			case PC_COMM_PROTOCOL_SEARCH_STEP_STX_EXIST :
				if(PC_COMM_PROTOCOL_ETX == rxdata)
				{
					search_step = PC_COMM_PROTOCOL_SEARCH_STEP_ETX_EXIST;
					//etx_pointer = rxdata_current_pointer;
					pc_comm_info.rx_cnt++;
				}
				else
				{
					cksum_data_total += (uint32_t)rxdata;
					pc_comm_info.rx_cnt++;
				}
			break;
			case PC_COMM_PROTOCOL_SEARCH_STEP_ETX_EXIST :
				search_step = PC_COMM_PROTOCOL_SEARCH_STEP_CKSUM_EXIST;
				chsum_rx_data = rxdata;
				pc_comm_info.rx_cnt++;
			break;
			default :

			break;
		}
	}

	if((PC_COMM_PROTOCOL_SEARCH_STEP_STANDBY < search_step) && (PC_COMM_PROTOCOL_SEARCH_STEP_CKSUM_EXIST > search_step))
	{
		//EGTN_LIB_LOGGING_printf("PC COMM : Frame Search fail : %d \r\n",search_step);

		pc_comm_queue.action_pointer = stx_pointer;
		pc_comm_info.rx_cnt = 0;
	}

	if(PC_COMM_PROTOCOL_SEARCH_STEP_CKSUM_EXIST == search_step)
	{
		cksum_cal_data = (cksum_data_total % 256);

		if(chsum_rx_data == (uint8_t)cksum_cal_data)
		{
			search_step = PC_COMM_PROTOCOL_SEARCH_STEP_CKSUM_OK;
		}
		else
		{
			//EGTN_LIB_LOGGING_printf("PC COMM : cksum fail__ rx : 0x%02x __ cal : 0x%02x\r\n",chsum_rx_data, (uint8_t)cksum_cal_data);
		}
	}

	if(PC_COMM_PROTOCOL_SEARCH_STEP_CKSUM_OK == search_step)
	{
		//EGTN_LIB_LOGGING_printf("PC COMM : Frame Search OK. length : %d\r\n", pc_comm_info.rx_cnt);

		pc_comm_queue.action_pointer = stx_pointer;

		for(j=0;j<pc_comm_info.rx_cnt;j++)
		{
			pc_comm_info.rx_buf[j] = EGTN_LIB_U8QUEUE_get_byte(&pc_comm_queue);
		}

		pc_comm_info.found_frame = 1;
	}
}

void app_pc_comm_frameinterpret()
{
	uint8_t is_cmd1_R = 0;
	uint8_t is_cmd1_S = 0;
	uint8_t cmd_length = 0;
	uint8_t data_length = 0;

	if(0 == pc_comm_info.found_frame)	return;

	pc_comm_info.found_frame = 0;

	if('R' == pc_comm_info.rx_buf[PC_COMM_PROTOCOL_INDEX_CMD_START])
	{
		is_cmd1_R = 1;
	}
	else if('S' == pc_comm_info.rx_buf[PC_COMM_PROTOCOL_INDEX_CMD_START])
	{
		is_cmd1_S = 1;
	}

	if(1 == is_cmd1_R)
	{
		cmd_length = 2;
		data_length = 0;
	}
	else if(1 == is_cmd1_S)
	{
		cmd_length = 6;
		data_length = 0;
	}

	if(0 < cmd_length)
	{
		memset(pc_comm_info.rx_cmd,'\0',(sizeof(uint8_t) * PC_COMM_RX_CMD_MAX_LENGTH));
		memcpy(pc_comm_info.rx_cmd, &(pc_comm_info.rx_buf[PC_COMM_PROTOCOL_INDEX_CMD_START]), cmd_length);

		//EGTN_LIB_LOGGING_printf("PC COMM : interpert__rx_cmd : %s\r\n", pc_comm_info.rx_cmd);

		pc_comm_info.frame_interpret_flag = 1;

		if(0 < data_length)
		{
			memset(pc_comm_info.rx_data,'\0',(sizeof(uint8_t) * PC_COMM_RX_DATA_MAX_LENGTH));
			memcpy(pc_comm_info.rx_data, &(pc_comm_info.rx_buf[PC_COMM_PROTOCOL_INDEX_CMD_START + cmd_length]), data_length);

			//EGTN_LIB_LOGGING_printf("PC COMM : interpert__rx_data : %s\r\n", pc_comm_info.rx_data);
		}

		memset(pc_comm_info.rx_buf,'\0',(sizeof(uint8_t) * PC_COMM_RX_BUFFER_SIZE));
		pc_comm_info.rx_cnt = 0;
	}
	else
	{
		//EGTN_LIB_LOGGING_printf("PC COMM : is not interpert cmd \r\n");
	}
}

void app_pc_comm_frameprocess()
{
	int i = 0;

	if(0 == pc_comm_info.frame_interpret_flag)	return;

	pc_comm_info.frame_interpret_flag = 0;

	//EGTN_LIB_LOGGING_printf("PC COMM : frame_processing \r\n");

	for(i=0;i<PC_COMM_CMD_LIST_END;i++)
	{
		if(0 == strcmp(pc_comm_cmd_task_list[i].cmd, (const char*)(pc_comm_info.rx_cmd)))
		{
			if(NULL != pc_comm_cmd_task_list[i].cmd_in_task)
			{
				(pc_comm_cmd_task_list[i].cmd_in_task)(pc_comm_info.rx_data);
			}
			else
			{
				//EGTN_LIB_LOGGING_printf("PC COMM : %s is not defined in task function \r\n", pc_comm_cmd_task_list[i].cmd);
			}

			if(1 == pc_comm_cmd_task_list[i].is_reply)
			{
				if(NULL != pc_comm_cmd_task_list[i].cmd_out_task)
				{
					(pc_comm_cmd_task_list[i].cmd_out_task)(NULL);
				}
				else
				{
					//EGTN_LIB_LOGGING_printf("PC COMM : %s is not defined out task function \r\n", pc_comm_cmd_task_list[i].cmd);
				}
			}
		}
	}

	if(PC_COMM_CMD_LIST_END == i)
	{
		//EGTN_LIB_LOGGING_printf("PC COMM : cmd is not effected \r\n");
	}
}

void app_pc_comm_send(uint8_t* data, uint16_t cnt)
{
	EGTN_MW_UART_tx01(data, cnt);
	//EGTN_MW_UART_tx04(data, cnt);
}

void app_pc_comm_rply()
{
	int i=0;

	if(0 == pc_comm_info.tx_flag)	return;

	pc_comm_info.tx_flag = 0;
#if 0
	printf("PC_COMM_TX : ");

	for(i=0;i<pc_comm_info.tx_cnt;i++)
	{
		printf("%02x ",pc_comm_info.tx_buf[i]);
	}
	printf(" \r\n");
#endif
	app_pc_comm_send(pc_comm_info.tx_buf, pc_comm_info.tx_cnt);

	memset(pc_comm_info.tx_buf,'\0',(sizeof(uint8_t) * PC_COMM_TX_BUFFER_SIZE));
	pc_comm_info.tx_cnt = 0;
}



void EGTN_APP_PC_COMM_push_ringbuffer(uint8_t comdt)
{
	EGTN_LIB_U8QUEUE_push_ring(&pc_comm_queue, comdt);
}

void EGTN_APP_PC_COMM_startup()
{
	EGTN_LIB_USERDELAY_set(&gDelay_pc_comm_periodic_loop_time,100);
}

void EGTN_APP_PC_COMM_main()
{
	app_pc_comm_framesearch();

	app_pc_comm_frameinterpret();

	app_pc_comm_frameprocess();

	app_pc_comm_rply();
}

void EGTN_APP_PC_COMM_process()
{
	EGTN_LIB_USERDELAY_start(&gDelay_pc_comm_periodic_loop_time, DELAY_RENEW_OFF);

    if(EGTN_LIB_USERDELAY_isfired(&gDelay_pc_comm_periodic_loop_time))
    {
    	EGTN_APP_PC_COMM_main();

	  	EGTN_LIB_USERDELAY_start(&gDelay_pc_comm_periodic_loop_time, DELAY_RENEW_ON);
    }
}

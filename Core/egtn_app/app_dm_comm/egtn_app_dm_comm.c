/*
 * egtn_app_pm_comm.c
 *
 *  Created on: 2025. 9. 2.
 *      Author: USER
 */

#include "AC_EVSE_SIMULATOR_config.h"
#include <app_dm_comm/egtn_app_dm_comm.h>
#include <ac_evse_simul/egtn_app_ac_evse_simul.h>
#include <app_pc_comm/egtn_app_pc_comm.h>
#include <app_sys/egtn_app_sys.h>

static uint8_t dm_ring_buffer[DM_RING_BUFFER_SIZE] = {'\0', };
//static s_EGTN_LIB_QUEUE dm_queue = {dm_ring_buffer, DM_RING_BUFFER_SIZE, 0, DM_RING_BUFFER_SIZE, 0};
static s_EGTN_LIB_QUEUE dm_queue = {dm_ring_buffer, DM_RING_BUFFER_SIZE, 0, 0, 0};
static s_EGTN_APP_DM dm_app =
{
		0,
		0,
		{0, },
		{0, },
		0,
		0,
		0,
		0,
		DM_Init,
		{0}
};

static gUserDelay gDelay_dm_comm_timeout;
static gUserDelay gTimeout_dm_comm_fault;
static gUserDelay gDelay_dm_comm_periodic_loop_time;


//static uint8_t dm_config_data_func = 0;
static volatile uint8_t dm_config_data_buf[10];
static volatile uint8_t dm_config_data_len = 0;
static volatile uint8_t dm_config_data_rly = 0;

static uint8_t dm_config_rly_from_device = 0;

static uint8_t dm_waring_count = 0;

uint16_t wCRCTable[] = {
0X0000, 0XC0C1, 0XC181, 0X0140, 0XC301, 0X03C0, 0X0280, 0XC241,
0XC601, 0X06C0, 0X0780, 0XC741, 0X0500, 0XC5C1, 0XC481, 0X0440,
0XCC01, 0X0CC0, 0X0D80, 0XCD41, 0X0F00, 0XCFC1, 0XCE81, 0X0E40,
0X0A00, 0XCAC1, 0XCB81, 0X0B40, 0XC901, 0X09C0, 0X0880, 0XC841,
0XD801, 0X18C0, 0X1980, 0XD941, 0X1B00, 0XDBC1, 0XDA81, 0X1A40,
0X1E00, 0XDEC1, 0XDF81, 0X1F40, 0XDD01, 0X1DC0, 0X1C80, 0XDC41,
0X1400, 0XD4C1, 0XD581, 0X1540, 0XD701, 0X17C0, 0X1680, 0XD641,
0XD201, 0X12C0, 0X1380, 0XD341, 0X1100, 0XD1C1, 0XD081, 0X1040,
0XF001, 0X30C0, 0X3180, 0XF141, 0X3300, 0XF3C1, 0XF281, 0X3240,
0X3600, 0XF6C1, 0XF781, 0X3740, 0XF501, 0X35C0, 0X3480, 0XF441,
0X3C00, 0XFCC1, 0XFD81, 0X3D40, 0XFF01, 0X3FC0, 0X3E80, 0XFE41,
0XFA01, 0X3AC0, 0X3B80, 0XFB41, 0X3900, 0XF9C1, 0XF881, 0X3840,
0X2800, 0XE8C1, 0XE981, 0X2940, 0XEB01, 0X2BC0, 0X2A80, 0XEA41,
0XEE01, 0X2EC0, 0X2F80, 0XEF41, 0X2D00, 0XEDC1, 0XEC81, 0X2C40,
0XE401, 0X24C0, 0X2580, 0XE541, 0X2700, 0XE7C1, 0XE681, 0X2640,
0X2200, 0XE2C1, 0XE381, 0X2340, 0XE101, 0X21C0, 0X2080, 0XE041,
0XA001, 0X60C0, 0X6180, 0XA141, 0X6300, 0XA3C1, 0XA281, 0X6240,
0X6600, 0XA6C1, 0XA781, 0X6740, 0XA501, 0X65C0, 0X6480, 0XA441,
0X6C00, 0XACC1, 0XAD81, 0X6D40, 0XAF01, 0X6FC0, 0X6E80, 0XAE41,
0XAA01, 0X6AC0, 0X6B80, 0XAB41, 0X6900, 0XA9C1, 0XA881, 0X6840,
0X7800, 0XB8C1, 0XB981, 0X7940, 0XBB01, 0X7BC0, 0X7A80, 0XBA41,
0XBE01, 0X7EC0, 0X7F80, 0XBF41, 0X7D00, 0XBDC1, 0XBC81, 0X7C40,
0XB401, 0X74C0, 0X7580, 0XB541, 0X7700, 0XB7C1, 0XB681, 0X7640,
0X7200, 0XB2C1, 0XB381, 0X7340, 0XB101, 0X71C0, 0X7080, 0XB041,
0X5000, 0X90C1, 0X9181, 0X5140, 0X9301, 0X53C0, 0X5280, 0X9241,
0X9601, 0X56C0, 0X5780, 0X9741, 0X5500, 0X95C1, 0X9481, 0X5440,
0X9C01, 0X5CC0, 0X5D80, 0X9D41, 0X5F00, 0X9FC1, 0X9E81, 0X5E40,
0X5A00, 0X9AC1, 0X9B81, 0X5B40, 0X9901, 0X59C0, 0X5880, 0X9841,
0X8801, 0X48C0, 0X4980, 0X8941, 0X4B00, 0X8BC1, 0X8A81, 0X4A40,
0X4E00, 0X8EC1, 0X8F81, 0X4F40, 0X8D01, 0X4DC0, 0X4C80, 0X8C41,
0X4400, 0X84C1, 0X8581, 0X4540, 0X8701, 0X47C0, 0X4680, 0X8641,
0X8201, 0X42C0, 0X4380, 0X8341, 0X4100, 0X81C1, 0X8081, 0X4040 };

void dm_comPut(uint8_t *data, uint8_t cnt)
{
	EGTN_MW_UART_tx05(data, cnt);
}

uint16_t modbus_crc16(uint8_t *nData, uint8_t length)
{
    uint8_t nTemp;
    uint16_t wCRCWord = 0xFFFF;

    while (length--){
      nTemp = *nData++ ^ wCRCWord;
      wCRCWord >>= 8;
      wCRCWord ^= wCRCTable[nTemp];
    }
    return wCRCWord;
}

void EGTN_APP_DM_modbusframesearch()
{
	uint8_t uch = 0xff, ucl = 0xff, bh = 0x00, bl = 0x00;
	uint16_t mclen, callen, i;
	uint16_t bsave_pointer;
	uint8_t crc_calc[100];
	uint16_t crc_data = 0;
	uint8_t temp_stx = 0;
	uint8_t temp_etx = 0;
	uint8_t temp_addr = 0;
	uint8_t temp_cmd = 0;
	uint8_t temp_length = 0;
	//static uint8_t frame_index_cnt;

	mclen =  EGTN_LIB_U8QUEUE_comLen(&dm_queue);

	if((dm_app.found_frame == 1) || (mclen < 8))
	{
		return;
	}

	//backup pointer
	bsave_pointer = dm_queue.action_pointer;

	//STX check
	temp_stx = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu(); // STX

	if(temp_stx == DM_STX)
	{

	}
	else
	{
		return;
	}

	//ADDR check
	temp_addr = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu(); // ADDR
	if((temp_addr == DM_SLAVE_ID))
	{

	}
	else
	{
		return;
	}

	//CMD check
	temp_cmd = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu(); // CMD
	if(temp_cmd == DM_WRITE_COMMAND)
	{
		callen = 10;
	}
	else if(temp_cmd == DM_READ_COMMAND)
	{
		temp_length = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu(); // number of Reg LSB

		callen = temp_length + 7;
	}
	else if((temp_cmd == 0xF1) || (temp_cmd == 0x90))
	{
		//printf("ab\r\n");
		callen = 8;
	}
	else
	{
		return;
	}

	//mclen check before CRC check
	if(callen > mclen)
	{
		dm_queue.action_pointer = bsave_pointer; //Restore Pointer
		return;
	}

	for (i = 0; i < callen - 4; i++)
	{
		if(temp_cmd == DM_WRITE_COMMAND)
		{
			if(i == 0)		crc_calc[i] = temp_addr;
			else if(i == 1)	crc_calc[i] = temp_cmd;
			else			crc_calc[i] = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu();
		}
		else if(temp_cmd == DM_READ_COMMAND)
		{
			if(i == 0)		crc_calc[i] = temp_addr;
			else if(i == 1)	crc_calc[i] = temp_cmd;
			else if(i == 2)	crc_calc[i] = temp_length;
			else			crc_calc[i] = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu();
		}
		else if((temp_cmd == 0xF1) || (temp_cmd == 0x90))
		{
			crc_calc[i] = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu();
		}
	}

	if((temp_cmd != 0xF1) && (temp_cmd != 0x90))
	{
		bl = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu();
		bh = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu();

		crc_data = modbus_crc16(crc_calc, callen-4);
		ucl = crc_data;
		uch = crc_data >> 8;
	}

	temp_etx = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);//UI_COMM_mb_get_byte_rtu(); // ETX
	if(temp_etx != DM_ETX)
	{
		return;
	}



	if(((bh == uch) && (bl == ucl)) || (temp_cmd == 0xF1) || (temp_cmd == 0x90))
	{
		//EGTN_LIB_LOGGING_printf("DM modbus search frame ok\r\n");
		dm_queue.action_pointer = bsave_pointer; //Restore Pointer
		dm_app.found_frame = 1;
		//printf("bc\r\n");
	}
	else
	{
		return;
	}
}

void dm_read_word()
{
	uint8_t ln;
	uint16_t temp;
	ln = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);

	ln = ln / 2;

	for (uint8_t i = 0; i < ln; i++)
	{
		temp = EGTN_LIB_U8QUEUE_get_word(&dm_queue);
		//printf("%04x ",temp);
		dm_app.dm_rx_buf[i] = temp;
	}
	dm_config_rly_from_device = 1;
	//printf("\r\n");
}

void dm_write_reply()
{
	uint8_t reg_num_msb;
	uint8_t reg_num_lsb;
	uint8_t reg_value_msb;
	uint8_t reg_value_lsb;

	reg_num_msb = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);
	reg_num_lsb = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);
	reg_value_msb = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);
	reg_value_lsb = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);

	printf("dm_write_reply_num_msb : %x \r\n", reg_num_msb);
	printf("dm_write_reply_num_lsb : %x \r\n", reg_num_lsb);
	printf("dm_write_reply_value_msb : %x \r\n", reg_value_msb);
	printf("dm_write_reply_value_lsb : %x \r\n", reg_value_lsb);

	dm_config_rly_from_device = 1;

}

void dm_read_reg()
{
	uint16_t temp;

	for (uint8_t i = 0; i < 2; i++)
	{
		temp = EGTN_LIB_U8QUEUE_get_word(&dm_queue);
		//printf("%04x \r\n",temp);
		dm_app.dm_rx_buf[i+20] = temp;
	}

	dm_config_rly_from_device = 1;
	//printf("\r\n");
}

void dm_rx_buf_clear(void)
{
	for (uint8_t i = 0; i < DM_ENUM_TOTAL_COUNT; i++)
	{
		dm_app.dm_rx_buf[i] = 0x0000;
	}
}


void dm_main_processing()
{
	uint8_t stx,etx,fc,sladr;
	uint8_t uch = 0xff, ucl = 0xff;
	uint8_t dummy = 0;

	uint16_t temp1 = 0;
	uint16_t temp2 = 0;

	stx = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);
	sladr = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);
	fc = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);

	//printf("fc : 0x%02x \r\n",fc);

	switch(fc){
		case 1:
		case 2:
			break;
		case 3:
		case 4:
			dm_read_word();
			break;
		case 5:
			break;
		case 6:
			dm_write_reply();
			break;
		case 15:
		case 16:
			break;

		case 0xF1 :
			dm_read_reg();
			break;

		case 0x90 :
			temp1 = EGTN_LIB_U8QUEUE_get_word(&dm_queue);
			temp2 = EGTN_LIB_U8QUEUE_get_word(&dm_queue);

			if((temp1 == 0x0000) && (temp2 == 0x0000))
			{
				dm_app.reg.reset_flag = 1;
				printf("@@@@ [ DM BOOT OK ] @@@@ \r\n");
			}
			else
			{
				//printf("@@@@ [ DM BOOT ??? ] @@@@ \r\n");
			}
			break;
		default:
			EGTN_LIB_U8QUEUE_comFlush(&dm_queue);
			return;
	}

	if((fc != 0xF1) && (fc != 0x90))
	{
		ucl = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);
		uch = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);
	}

	etx = EGTN_LIB_U8QUEUE_get_byte(&dm_queue);

	//dummy
	dummy = ucl+uch+stx+etx+fc+sladr;
	dummy += dummy;
}

void EGTN_APP_DM_push_ringbuffer(uint8_t comdt)
{
	EGTN_LIB_U8QUEUE_push_ring(&dm_queue, comdt);
}

void EGTN_APP_DM_located_in_timer()
{
	if(dm_app.found_frame){

		EGTN_LIB_USERDELAY_stop(&gTimeout_dm_comm_fault);

		dm_queue.blank_check = 0;
		dm_app.interval_counter++;
		if(dm_app.interval_counter > RETURN_INTERVAL){
			dm_app.interval_counter = 0;
			dm_main_processing();
			dm_app.found_frame = 0;
		}
	}

	if(1 == dm_app.reg.value_comm_flag)
	{
		if(dm_queue.blank_check < 0xffff) dm_queue.blank_check++;

		if(dm_queue.blank_check > 50)	{
			EGTN_LIB_U8QUEUE_comFlush(&dm_queue);
			printf("@@@@@@@@DM_QUEUE_FLUSH \r\n");
			dm_queue.blank_check = 0;
		}
	}


	if(EGTN_LIB_USERDELAY_isfired(&gTimeout_dm_comm_fault))
	{
		//dm_comm_fault_set
		if(0 == dm_app.reg.waring_flag)
		{
			dm_app.reg.waring_flag = 1;
			dm_app.reg.reset_flag = 0;
			dm_app.reg.value_comm_flag = 0;
			dm_app.reg.reboot_comm_flag = 1;
			printf("@@@@@@@@DM_waring flag \r\n");
		}

		if(1 == dm_app.reg.fault_flag)
		{
			//EGTN_APP_CHARGSERV_dm_fault_set();
		}
	}
	else
	{

		if(1 == EGTN_APP_DM_is_reset_complete())
		{
			dm_app.reg.reboot_comm_flag = 0;
			printf("@@@@@@@@DM_reboot_complete \r\n");
		}

		//dm_comm_fault_reset
		if(1 == dm_app.reg.waring_flag)
		{
			printf("@@@@@@@@DM_waring flag clear \r\n");
			dm_app.reg.waring_flag = 0;
			EGTN_APP_DM_set_value_comm(1);
			dm_waring_count=0;
		}
		if(1 == dm_app.reg.fault_flag)
		{
			dm_app.reg.fault_flag = 0;
			printf("@@@@@@@@DM_fault flag clear \r\n");
			dm_waring_count = 0;
			//EGTN_APP_CHARGSERV_dm_fault_reset();
		}
	}
}

void EGTN_APP_DM_req(uint16_t cmd, uint16_t addr, uint16_t value)
{
	uint16_t crc_data = 0;
	uint16_t set_cmd = cmd;
	uint16_t set_addr = addr;
	uint16_t value_register = value;

	dm_app.dm_tx_cnt = 0; //cnt init

	if(set_cmd != 0xF1)
	{
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = DM_STX;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = DM_SLAVE_ID;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = set_cmd;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = set_addr >> 8;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = set_addr;

		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = value_register >> 8;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = value_register;

		crc_data = modbus_crc16(&dm_app.dm_tx_buf[1], (dm_app.dm_tx_cnt - 1));

		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = crc_data;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = crc_data >> 8;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = DM_ETX;
	}
	else
	{
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = DM_STX;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = DM_SLAVE_ID;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = set_cmd;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = set_addr >> 8;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = set_addr;

		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = 0x00;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = 0x00;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = 0x00;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = 0x00;
		dm_app.dm_tx_buf[dm_app.dm_tx_cnt++] = DM_ETX;
		//printf("ll\r\n");
	}

	EGTN_LIB_USERDELAY_start(&gTimeout_dm_comm_fault, DELAY_RENEW_OFF);

	dm_comPut(dm_app.dm_tx_buf, dm_app.dm_tx_cnt);
}

uint8_t DM_set_state(eDM_State cstate)
{
	dm_app.state = cstate;
	return EGTN_TRUE;
}

eDM_State DM_get_current_state()
{
	return dm_app.state;
}

void DM_config_write_command_loop()
{
#if 0	//220516 PES : Todo

	uint8_t i;
	static uint8_t step = 0;
	uint16_t temp_addr_h = 0x0000;
	uint16_t temp_addr_l = 0x0000;

	//if(EGTN_ON != DM_read_reg_bit(DMAPP_CONFIG_WRITE_SET))	return;
	if(0 == dm_app.reg.config_write_request)	return;

	//printf("dmwritecommandloop : 0x%02x \r\n",dm_app.write_command_func);

	switch(dm_app.write_command_func)
	{
		case CONFIG_FUNC_DM_COMM_CTL :
			if(dm_config_data_buf[1] == '0')
			{
				dm_app.reg.value_comm_flag = 0;
			}
			else
			{
				dm_app.reg.value_comm_flag = 1;
			}

			step = 3;

		break;

		case CONFIG_FUNC_VRMS_GAIN :
		case CONFIG_FUNC_VRMS_OFFSET :
		case CONFIG_FUNC_IRMS_GAIN :
		case CONFIG_FUNC_IRMS_OFFSET :
		case CONFIG_FUNC_AW_GAIN :
		//case CONFIG_FUNC_AWATT_GAIN :		// No effect
		//case CONFIG_FUNC_DM_VERSION :
		case CONFIG_FUNC_DM_SN_MSB4BYTES :
		case CONFIG_FUNC_DM_SN_LSB4BYTES :

			if(dm_app.write_command_func == CONFIG_FUNC_VRMS_GAIN)
			{
				temp_addr_h = 210;
				temp_addr_l = 211;
			}
			else if(dm_app.write_command_func == CONFIG_FUNC_VRMS_OFFSET)
			{
				temp_addr_h = 212;
				temp_addr_l = 213;
			}
			else if(dm_app.write_command_func == CONFIG_FUNC_IRMS_GAIN)
			{
				temp_addr_h = 214;
				temp_addr_l = 215;
			}
			else if(dm_app.write_command_func == CONFIG_FUNC_IRMS_OFFSET)
			{
				temp_addr_h = 216;
				temp_addr_l = 217;
			}
			else if(dm_app.write_command_func == CONFIG_FUNC_AW_GAIN)
			{
				temp_addr_h = 218;
				temp_addr_l = 219;
			}
//			else if(dm_app.write_command_func == CONFIG_FUNC_DM_VERSION)
//			{
//				temp_addr_h = 210;
//				temp_addr_l = 211;
//			}
			else if(dm_app.write_command_func == CONFIG_FUNC_DM_SN_MSB4BYTES)
			{
				temp_addr_h = 233;
				temp_addr_l = 232;
			}
			else if(dm_app.write_command_func == CONFIG_FUNC_DM_SN_LSB4BYTES)
			{
				temp_addr_h = 231;
				temp_addr_l = 230;
			}
#if 0		//No effect
			else if(dm_app.write_command_func == CONFIG_FUNC_AWATT_GAIN)
			{
				temp_addr_h = 234;
				temp_addr_l = 235;
			}
#endif

			if(step == 0)
			{
				//printf("dm_000\r\n");
				dm_config_rly_from_device = 0;
				EGTN_APP_DM_req(0x06, temp_addr_h , EGTN_LIB_BITOP_combi_u8two_to_u16(dm_config_data_buf[1], dm_config_data_buf[2]));
				EGTN_LIB_USERDELAY_start(&gDelay_dm_comm_timeout, DELAY_RENEW_ON);
				step = 1;
			}
			else if(step == 1)
			{
				//printf("dm_111\r\n");
				if(dm_config_rly_from_device == 1)
				{
					dm_config_rly_from_device = 0;
					EGTN_APP_DM_req(0x06, temp_addr_l , EGTN_LIB_BITOP_combi_u8two_to_u16(dm_config_data_buf[3], dm_config_data_buf[4]));
					EGTN_LIB_USERDELAY_start(&gDelay_dm_comm_timeout, DELAY_RENEW_ON);
					step = 2;
				}

				if(1 == EGTN_LIB_USERDELAY_isfired(&gDelay_dm_comm_timeout))
				{
					step = 0;
				}
			}
			else if(step == 2)
			{
				//printf("dm_222\r\n");
				if(dm_config_rly_from_device == 1)
				{
					EGTN_LIB_USERDELAY_stop(&gDelay_dm_comm_timeout);
					dm_config_rly_from_device = 0;

					step = 3;
					return;
				}

				if(1 == EGTN_LIB_USERDELAY_isfired(&gDelay_dm_comm_timeout))
				{
					step = 0;
				}
			}

		break;

		case CONFIG_FUNC_DM_RESET :
			if((dm_config_data_buf[1] == 'R') && (dm_config_data_buf[2] == 'E') && (dm_config_data_buf[3] == 'S') && (dm_config_data_buf[4] == 'E'))
			{
				if(step == 0)
				{
					dm_config_rly_from_device = 0;
					EGTN_APP_DM_req(0x06, 400 , EGTN_LIB_BITOP_combi_u8two_to_u16(0x0F, 0x0F));
					EGTN_LIB_USERDELAY_start(&gDelay_dm_comm_timeout, DELAY_RENEW_ON);
					step = 1;
				}
				else if(step == 1)
				{
					if(dm_config_rly_from_device == 1)
					{
						EGTN_LIB_USERDELAY_stop(&gDelay_dm_comm_timeout);
						dm_config_rly_from_device = 0;

						step = 3;
						return;
					}

					if(1 == EGTN_LIB_USERDELAY_isfired(&gDelay_dm_comm_timeout))
					{
						step = 0;
					}
				}
			}
		break;

		default :

		break;
	}

	if(step == 3)
	{
		//printf("dm_333\r\n");
		//DM_write_reg_bit(DMAPP_CONFIG_WRITE_SET, EGTN_OFF);
		dm_app.reg.config_write_request = 0;
		//dm_app.write_command_func = 0;
		//DM_write_reg_bit(DMAPP_CONFIG_WRITE_REPLY, EGTN_ON);
		dm_app.reg.config_write_reply = 1;
		//DM_write_reg_bit(DMAPP_REG_MSG_TX_ENABLE, EGTN_ON);
		step = 0;
	}

#endif
}

void DM_config_read_command_loop()
{
#if 0	//220516 PES : Todo

	uint8_t i;
	static uint8_t step = 0;
	uint16_t temp_addr = 0x0000;

	//if(EGTN_ON != DM_read_reg_bit(DMAPP_CONFIG_READ_SET))	return;
	if(0 == dm_app.reg.config_read_request)	return;

	switch(dm_app.read_command_func)
	{
		case CONFIG_FUNC_VRMS_GAIN :
		case CONFIG_FUNC_IRMS_GAIN :
		case CONFIG_FUNC_AW_GAIN :
		//case CONFIG_FUNC_AWATT_GAIN :	 //No effect

			if(dm_app.read_command_func == CONFIG_FUNC_VRMS_GAIN)
			{
				temp_addr = 0x0500;
			}
			else if(dm_app.read_command_func == CONFIG_FUNC_IRMS_GAIN)
			{
				temp_addr = 0x0501;
			}
#if 0		//No effect
			else if(dm_app.read_command_func == CONFIG_FUNC_AWATT_GAIN)
			{
				temp_addr = 0x0504;
			}
#endif
			else if(dm_app.read_command_func == CONFIG_FUNC_AW_GAIN)
			{
				temp_addr = 0x0282;
			}

			if(step == 0)
			{
				//printf("dm_000\r\n");
				dm_config_rly_from_device = 0;
				EGTN_APP_DM_req(0xF1, temp_addr , 0);
				EGTN_LIB_USERDELAY_start(&gDelay_dm_comm_timeout, DELAY_RENEW_ON);
				step = 1;
			}
			else if(step == 1)
			{
				//printf("dm_111\r\n");
				if(dm_config_rly_from_device == 1)
				{
					EGTN_LIB_USERDELAY_stop(&gDelay_dm_comm_timeout);
					dm_config_rly_from_device = 0;

					step = 2;
					return;
				}

				if(1 == EGTN_LIB_USERDELAY_isfired(&gDelay_dm_comm_timeout))
				{
					step = 0;
				}
			}

		break;

		case CONFIG_FUNC_DM_SN_MSB4BYTES :
		case CONFIG_FUNC_DM_SN_LSB4BYTES :
			if(dm_app.read_command_func == CONFIG_FUNC_DM_SN_MSB4BYTES)
			{
				temp_addr = 9;
			}
			else if(dm_app.read_command_func == CONFIG_FUNC_DM_SN_LSB4BYTES)
			{
				temp_addr = 11;
			}

			if(step == 0)
			{
				dm_config_rly_from_device = 0;
				EGTN_APP_DM_req(DM_READ_COMMAND, temp_addr , 2);
				EGTN_LIB_USERDELAY_start(&gDelay_dm_comm_timeout, DELAY_RENEW_ON);
				step = 1;
			}
			else if(step == 1)
			{
				if(dm_config_rly_from_device == 1)
				{
					EGTN_LIB_USERDELAY_stop(&gDelay_dm_comm_timeout);
					dm_config_rly_from_device = 0;

					step = 2;
					return;
				}

				if(1 == EGTN_LIB_USERDELAY_isfired(&gDelay_dm_comm_timeout))
				{
					step = 0;
				}
			}

		break;

		default :

		break;
	}

	if(step == 2)
	{
		//printf("dm_222\r\n");
#if 0
		for(i = 0;i<dm_config_data_len;i++)
		{
			dm_config_data_buf[i] = 0x00;
		}
#endif
		//DM_write_reg_bit(DMAPP_CONFIG_READ_SET, EGTN_OFF);
		dm_app.reg.config_read_request = 0;
		//dm_app.read_command_func = 0;
		//DM_write_reg_bit(DMAPP_CONFIG_READ_REPLY, EGTN_ON);
		dm_app.reg.config_read_reply = 1;
		//DM_write_reg_bit(DMAPP_REG_MSG_TX_ENABLE, EGTN_ON);
		step = 0;
	}
#endif
}

void dm_check_version()
{
	eDM_State state = DM_get_current_state();
#if 0
	if((DM_Init == state) && (EGTN_OFF == dm_is_version_check))
	{

		if((0xFFFF != dm_app.dm_rx_buf[DM_VERSION])
				&& (0x0000 != dm_app.dm_rx_buf[DM_VERSION])
				&& (0x3030 != dm_app.dm_rx_buf[DM_VERSION]))
		{
			dm_is_version_check = EGTN_ON;
			//DM_write_reg_bit(DMAPP_REG_MSG_TX_ENABLE, EGTN_ON);
		}
	}
#else
	if((DM_Init == state) && (0 == dm_app.reg.init_ok))
	{

		if((0xFFFF != dm_app.dm_rx_buf[DM_FW_VERSION])
				&& (0x0000 != dm_app.dm_rx_buf[DM_FW_VERSION])
				&& (0x3030 != dm_app.dm_rx_buf[DM_FW_VERSION]))
		{
			dm_app.version = dm_app.dm_rx_buf[DM_FW_VERSION];

			dm_app.reg.init_ok = 1;
			//DM_write_reg_bit(DMAPP_REG_MSG_TX_ENABLE, EGTN_ON);
		}
	}
#endif
}

void EGTN_APP_DM_req_loop()
{
	static uint8_t tickcyclecnt = 0;
	static uint8_t sendresetitckcnt = 0;

	if(tickcyclecnt >= 5)
	{
		if(1 == dm_app.reg.reboot_comm_flag)
		{
			if(sendresetitckcnt >= 15)
			{
				printf("@@@@@@@DM_QUEUE_FLUSH_and_send_reset\r\n");
				EGTN_LIB_U8QUEUE_comFlush(&dm_queue);
				EGTN_APP_DM_req(DM_WRITE_COMMAND, 400 , EGTN_LIB_BITOP_combi_u8two_to_u16(0x0F, 0x0F));
				dm_waring_count++;

				sendresetitckcnt = 0;
			}
			else
			{
				sendresetitckcnt++;
			}
		}
		else
		{
			if(0 == dm_app.reg.init_ok)
			{
				//EGTN_LIB_LOGGING_printf("dm_read_version\r\n");
				EGTN_APP_DM_req(DM_READ_COMMAND, DM_READ_ADDR_H_TOTAL_ACTIVE_ENERGY, 9);
			}
			else
			{
				if(1 == dm_app.reg.value_comm_flag)
				{
					EGTN_APP_DM_req(DM_READ_COMMAND, DM_READ_ADDR_H_TOTAL_ACTIVE_ENERGY, 7);
				}
			}
		}

		tickcyclecnt = 0;
	}
	else
	{
		tickcyclecnt++;
	}

}

void EGTN_APP_DM_state_machine()
{
	eDM_State state = DM_get_current_state();

	switch(state)
	{
		case DM_Init :
			//if(EGTN_ON == DM_read_reg_bit(DMAPP_REG_INIT_OK))
			if(1 == dm_app.reg.init_ok)
			{
				//DM_write_reg_bit(DMAPP_REG_INIT_OK, EGTN_OFF);
				//dm_app.reg.init_ok = 0;
				EGTN_LIB_LOGGING_printf("DM_Init ok. DM Standby!\r\n");
				DM_set_state(DM_Standby);
			}
		break;

		case DM_Standby :
#if 0
			if(1 == dm_app.reg.value_request)
			{

			}
			if(1 == dm_app.reg.value_reply)
			{

			}
#endif
			if(1 == dm_app.reg.config_write_request)
			{
				//dm_config_data_len = msgrx->length;

				//for(i=0;i<dm_config_data_len;i++)
				//{
				//	dm_config_data_buf[i] = msgrx->data[i];
				//}
			}
			if(1 == dm_app.reg.config_write_reply)
			{

			}
			if(1 == dm_app.reg.config_read_request)
			{
				//dm_config_data_len = msgrx->length;

				//for(i=0;i<dm_config_data_len;i++)
				//{
				//	dm_config_data_buf[i] = msgrx->data[i];
				//}
			}
			if(1 == dm_app.reg.config_read_reply)
			{

			}

			if(1 == dm_app.reg.waring_flag)
			{
				if(dm_waring_count == 20)// 250630 PES ??? > is not active....???
				{
					if(0 == dm_app.reg.fault_flag)
					{
						printf("@@@@@@@@@@@DM_fault_flag\r\n");

						if(0)//TODO is standby mode??
						{
							printf("@@@@@@@@@@@DM_fault_: go to reboot after 5sec!\r\n");
							EGTN_APP_SYS_go_to_reboot();
						}


						dm_app.reg.fault_flag = 1;
					}
				}
			}
		break;

		default :

		break;
	}
}

void EGTN_APP_DM_get_event(void)
{
#if 0
	eDM_State state = DM_get_current_state();
	uint8_t i;

	if(EGTN_ON == EGTN_LIB_FREERTOS_message_receive(DMcommMQHandle, 0, msgrx))
	{
		switch(state)
		{
			case DM_Init :
				if((msgrx->cmd == ITC_DMAPP_STATE_CMD) && (msgrx->data[ITC_DMAPP_STATE_INDEX] == ITC_DMAPP_STATE_INIT_OK_ACK))
				{
					DM_write_reg_bit(DMAPP_REG_INIT_OK, EGTN_ON);
				}
			break;
			case DM_Standby :
				if((msgrx->cmd == ITC_DMAPP_VALUEREQ_CMD) && (msgrx->data[ITC_DMAPP_VALUEREQ_INDEX] == ITC_DMAPP_VALUEREQ_VALUE_ALL))
				{
					//printf("CHARGSERV --> DM : Value REQ \r\n");
					DM_write_reg_bit(DMAPP_REG_VALUE_REPLY, EGTN_ON);
					DM_write_reg_bit(DMAPP_REG_MSG_TX_ENABLE, EGTN_ON);
				}
				else if(msgrx->cmd == ITC_CONFIGAPP_TO_DM_WRITE_CMD)
				{
					if(EGTN_ON != DM_read_reg_bit(DMAPP_CONFIG_WRITE_SET))
					{
						DM_write_reg_bit(DMAPP_CONFIG_WRITE_SET, EGTN_ON);

						dm_config_data_len = msgrx->length;

						for(i=0;i<dm_config_data_len;i++)
						{
							dm_config_data_buf[i] = msgrx->data[i];
						}
					}
				}
				else if(msgrx->cmd == ITC_CONFIGAPP_TO_DM_READ_CMD)
				{
					if(EGTN_ON != DM_read_reg_bit(DMAPP_CONFIG_READ_SET))
					{
						DM_write_reg_bit(DMAPP_CONFIG_READ_SET, EGTN_ON);

						//printf("ok\r\n");

						dm_config_data_len = msgrx->length;

						//printf("%d\r\n",dm_config_data_len);

						for(i=0;i<dm_config_data_len;i++)
						{
							dm_config_data_buf[i] = msgrx->data[i];
						}
					}
				}
			break;
			default :

			break;
		}
	}
#endif
}

void EGTN_APP_DM_set_event(void)
{
#if 0
	eDM_State state = DM_get_current_state();
	uint8_t msg_tx_flag = EGTN_OFF;

	if(EGTN_ON == DM_read_reg_bit(DMAPP_REG_MSG_TX_ENABLE))
	{
		msg_tx_flag = EGTN_ON;

		switch(state)
		{
			case DM_Init :

				if(EGTN_ON == dm_is_version_check)
				{
					msgtx->cmd = ITC_DMAPP_STATE_CMD;
					msgtx->length = ITC_DMAPP_STATE_LENGTH;
					msgtx->data[ITC_DMAPP_STATE_INDEX] = ITC_DMAPP_STATE_INIT_OK;
					msgtx->data[ITC_DMAPP_STATE_INDEX_VERSION_MSB] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_VERSION], _FILED_MSB_);
					msgtx->data[ITC_DMAPP_STATE_INDEX_VERSION_LSB] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_VERSION], _FILED_LSB_);
					temp_mq = ChargServMQHandle;
				}
			break;

			case DM_Standby :
				if(EGTN_ON == DM_read_reg_bit(DMAPP_REG_VALUE_REPLY))
				{
					DM_write_reg_bit(DMAPP_REG_VALUE_REPLY, EGTN_OFF);

					msgtx->cmd = ITC_DMAPP_VALUE_CMD;
					msgtx->length = ITC_DMAPP_VALUE_LENGTH;
					msgtx->data[ITC_DMAPP_VALUE_INDEX_KWH_0] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_TOTAL_ACTIVE_ENERGY], _FILED_MSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_KWH_1] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_TOTAL_ACTIVE_ENERGY], _FILED_LSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_KWH_2] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_TOTAL_ACTIVE_ENERGY], _FILED_MSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_KWH_3] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_TOTAL_ACTIVE_ENERGY], _FILED_LSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_VRMS_0] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_VOLTAGE], _FILED_MSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_VRMS_1] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_VOLTAGE], _FILED_LSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_IRMS_0] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_CURRENT], _FILED_MSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_IRMS_1] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_CURRENT], _FILED_LSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_IRMS_2] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_CURRENT], _FILED_MSB_);
					msgtx->data[ITC_DMAPP_VALUE_INDEX_IRMS_3] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_CURRENT], _FILED_LSB_);
					//dm_rx_buf_clear();
					temp_mq = ChargServMQHandle;
				}
				else if(EGTN_ON == DM_read_reg_bit(DMAPP_CONFIG_WRITE_REPLY))
				{
					DM_write_reg_bit(DMAPP_CONFIG_WRITE_REPLY, EGTN_OFF);
					msgtx->cmd = ITC_CONFIGAPP_TO_DM_WRITERLY_CMD;
					msgtx->length = ITC_CONFIGAPP_TO_DM_WRITERLY_LENGTH;
					msgtx->data[ITC_CONFIGAPP_TO_DM_WRITERLY_INDEX] = ITC_CONFIGAPP_TO_DM_WRITERLY_OK;
					temp_mq = ConfigcommMQHandle;
				}
				else if(EGTN_ON == DM_read_reg_bit(DMAPP_CONFIG_READ_REPLY))
				{
					DM_write_reg_bit(DMAPP_CONFIG_READ_REPLY, EGTN_OFF);
					msgtx->cmd = ITC_CONFIGAPP_TO_DM_READRLY_CMD;
					msgtx->length = 4;
					msgtx->data[0] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_TOTAL_ACTIVE_ENERGY], _FILED_MSB_);
					msgtx->data[1] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_TOTAL_ACTIVE_ENERGY], _FILED_LSB_);
					msgtx->data[2] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_TOTAL_ACTIVE_ENERGY], _FILED_MSB_);
					msgtx->data[3] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_TOTAL_ACTIVE_ENERGY], _FILED_LSB_);
					//dm_rx_buf_clear();
					temp_mq = ConfigcommMQHandle;
				}
			break;

			default :
				msg_tx_flag = EGTN_OFF;
			break;
		}

		if(EGTN_ON == msg_tx_flag)
		{
			EGTN_LIB_FREERTOS_message_send(temp_mq, msgtx);
			DM_write_reg_bit(DMAPP_REG_MSG_TX_ENABLE, EGTN_OFF);
			DM_write_reg_bit(DMAPP_REG_MSG_TX_COMPLETE, EGTN_ON);
		}
	}
#endif
}

void EGTN_APP_DM_set_value_comm(uint8_t mode)
{
	//1 : enable
	//0 : disable
	if((1 == mode) || (0 == mode))
	{
		dm_app.reg.value_comm_flag = mode;
	}
}

void EGTN_APP_DM_set_config_write_request(uint8_t *send_data, uint8_t send_length)
{
	for(int i=0;i<send_length;i++)
	{
		dm_config_data_buf[i] = send_data[i];
	}
	dm_app.reg.config_write_request = 1;
	dm_app.write_command_func = dm_config_data_buf[0];
}
void EGTN_APP_DM_set_config_read_request(uint8_t send_data)
{
	dm_config_data_buf[0] = send_data;
	dm_app.reg.config_read_request = 1;
	dm_app.read_command_func = dm_config_data_buf[0];
}
uint8_t EGTN_APP_DM_config_write_reply(uint8_t *temp_data)
{
	uint8_t ret_value = EGTN_FALSE;

	if(1 == dm_app.reg.config_write_reply)
	{
		//printf("config_write_reply\r\n");
		dm_app.reg.config_write_reply = 0;
		*temp_data = dm_app.write_command_func;

		for(int i = 0;i<dm_config_data_len;i++)
		{
			dm_config_data_buf[i] = 0x00;
		}

		dm_app.write_command_func = 0;

		ret_value = EGTN_TRUE;
	}

	return ret_value;
}
uint8_t EGTN_APP_DM_config_read_reply(uint8_t *temp_data, uint8_t *temp_len)
{
	uint8_t ret_value = EGTN_FALSE;

	if(1 == dm_app.reg.config_read_reply)
	{
		dm_app.reg.config_read_reply = 0;

#if 0
		*temp_len = 4;

		for(int i=0;i<(*temp_len);i++)
		{
			temp_data[i] = dm_config_data_buf[i];
			dm_config_data_buf[i] = 0x00;
		}

		ret_value = EGTN_TRUE;
	}
#else
#if 0
		*temp_len = 5;

		temp_data[0] = dm_app.read_command_func;

		if((CONFIG_FUNC_DM_SN_MSB4BYTES == dm_app.read_command_func) || (CONFIG_FUNC_DM_SN_LSB4BYTES == dm_app.read_command_func))
		{
			temp_data[1] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[0], _FILED_MSB_);
			temp_data[2] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[0], _FILED_LSB_);
			temp_data[3] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[1], _FILED_MSB_);
			temp_data[4] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[1], _FILED_LSB_);
		}
		else
		{
			temp_data[1] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[20], _FILED_MSB_);
			temp_data[2] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[20], _FILED_LSB_);
			temp_data[3] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[21], _FILED_MSB_);
			temp_data[4] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[21], _FILED_LSB_);
		}

		ret_value = EGTN_TRUE;

		dm_app.read_command_func = 0;
#else
		*temp_len = 4;

		temp_data[0] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[10], _FILED_MSB_);
		temp_data[1] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[10], _FILED_LSB_);
		temp_data[2] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[11], _FILED_MSB_);
		temp_data[3] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[11], _FILED_LSB_);

		ret_value = EGTN_TRUE;
#endif
	}
#endif
	return ret_value;
}

uint8_t EGTN_APP_DM_is_init_ok()
{
	uint8_t ret_value = EGTN_FALSE;

	if(1 == dm_app.reg.init_ok)
	{
		ret_value = EGTN_TRUE;
	}

	return ret_value;
}

uint8_t EGTN_APP_DM_is_reset_complete()
{
	uint8_t ret_value = EGTN_FALSE;

	if(1 == dm_app.reg.reset_flag)
	{
		dm_app.reg.reset_flag = 0;
		ret_value = EGTN_TRUE;
	}

	return ret_value;
}

uint16_t EGTN_APP_DM_get_version()
{
	return dm_app.version;
}

uint8_t EGTN_APP_DM_get_value(uint8_t *buf)
{
	uint8_t ret_value = EGTN_FALSE;

	if(1 == dm_app.reg.value_comm_flag)
	{
		buf[0] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_TOTAL_ACTIVE_ENERGY], _FILED_MSB_);
		buf[1] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_TOTAL_ACTIVE_ENERGY], _FILED_LSB_);
		buf[2] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_TOTAL_ACTIVE_ENERGY], _FILED_MSB_);
		buf[3] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_TOTAL_ACTIVE_ENERGY], _FILED_LSB_);
		buf[4] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_VOLTAGE], _FILED_MSB_);
		buf[5] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_VOLTAGE], _FILED_LSB_);
		buf[6] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_CURRENT], _FILED_MSB_);
		buf[7] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_CURRENT], _FILED_LSB_);
		buf[8] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_CURRENT], _FILED_MSB_);
		buf[9] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_CURRENT], _FILED_LSB_);
		buf[10] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_WATT], _FILED_MSB_);
		buf[11] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_H_WATT], _FILED_LSB_);
		buf[12] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_WATT], _FILED_MSB_);
		buf[13] = EGTN_LIB_BITOP_ext_u16_to_u8one(dm_app.dm_rx_buf[DM_L_WATT], _FILED_LSB_);

		ret_value = EGTN_TRUE;
	}

	return ret_value;
}

void EGTN_APP_DM_main()
{
	EGTN_APP_DM_modbusframesearch();
	EGTN_APP_DM_located_in_timer();

	dm_check_version();

	EGTN_APP_DM_state_machine();

	//DM_config_write_command_loop();

	//DM_config_read_command_loop();

	EGTN_APP_DM_req_loop();
}

void EGTN_APP_DM_startup()
{
	EGTN_LIB_USERDELAY_set(&gDelay_dm_comm_timeout, 1200);
	EGTN_LIB_USERDELAY_set(&gDelay_dm_comm_periodic_loop_time, 100);
	EGTN_LIB_USERDELAY_set(&gTimeout_dm_comm_fault, 20000);
	DM_set_state(DM_Init);

	dm_app.dm_rx_buf[DM_FW_VERSION] = 0x3031;

	EGTN_APP_DM_set_value_comm(1);

	EGTN_LIB_LOGGING_printf("DM_Init start_check_version\r\n");
}

void EGTN_APP_DM_comm_process(void)
{
	EGTN_LIB_USERDELAY_start(&gDelay_dm_comm_periodic_loop_time, DELAY_RENEW_OFF);

    if(EGTN_LIB_USERDELAY_isfired(&gDelay_dm_comm_periodic_loop_time))
    {
    	EGTN_APP_DM_get_event();

    	EGTN_APP_DM_main();

		EGTN_APP_DM_set_event();

	  	EGTN_LIB_USERDELAY_start(&gDelay_dm_comm_periodic_loop_time, DELAY_RENEW_ON);
    }
}

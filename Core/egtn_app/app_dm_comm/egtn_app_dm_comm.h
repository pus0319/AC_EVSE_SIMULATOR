/*
 * egtn_app_pm_comm.h
 *
 *  Created on: 2025. 9. 2.
 *      Author: USER
 */

#ifndef EGTN_APP_APP_PM_COMM_EGTN_APP_PM_COMM_H_
#define EGTN_APP_APP_PM_COMM_EGTN_APP_PM_COMM_H_


#include "main.h"

#include <egtn_lib_u8queue.h>
#include <egtn_lib_bitop.h>
#include <egtn_lib_logging.h>
#include <egtn_lib_userdelay.h>
#include <egtn_mw_uart.h>

#define DM_RING_BUFFER_SIZE	100
#define DM_MAX_TX_BUFFER 	40
#define DM_SLAVE_ID 		0x01
#define DM_READ_COMMAND		0x04
#define DM_WRITE_COMMAND	0x06
#define DM_BOOTOK_COMMAND	0x90
#define DM_STX  			0x02
#define DM_ETX  			0x03

#define DM_READ_ADDR_H_TOTAL_ACTIVE_ENERGY	0x0000
//#define DM_READ_ADDR_L_TOTAL_ACTIVE_ENERGY	0x0001
//#define DM_READ_ADDR_VOLTAGE				0x0002
//#define DM_READ_ADDR_H_CURRENT				0x0003
//#define DM_READ_ADDR_L_CURRENT				0x0004
//#define DM_READ_ADDR_STATUS					0x0005
//#define DM_READ_ADDR_VERSION				0x0006

typedef enum dm_State
{
    DM_Init = 1,			//
	DM_Standby
}eDM_State;

typedef enum e_dm
{
	DM_H_TOTAL_ACTIVE_ENERGY,
	DM_L_TOTAL_ACTIVE_ENERGY,
	DM_VOLTAGE,
	DM_H_CURRENT,
	DM_L_CURRENT,
	DM_H_WATT,
	DM_L_WATT,
	DM_STATUS,
	DM_FW_VERSION,
	DM_READ_SN_CODE,
	DM_READ_SN_YEAR_MONTH,
	DM_READ_SN_1000_100DIGIT,
	DM_READ_SN_10_1DIGIT,
	DM_REG_MSB = 20,
	DM_REG_LSB,
	DM_ENUM_TOTAL_COUNT
}e_DM;

#pragma pack(push, 1)
typedef union
{
	uint16_t Raw;
	struct
	{
		uint16_t init_ok	: 1;
		uint16_t value_request : 1;
		uint16_t value_reply	: 1;
		uint16_t config_write_request : 1;
		uint16_t config_write_reply	: 1;
		uint16_t config_read_request : 1;
		uint16_t config_read_reply	: 1;
		uint16_t value_comm_flag	: 1;
		uint16_t reset_flag	: 1;
		uint16_t reboot_comm_flag	: 1;
		uint16_t waring_flag	: 1;
		uint16_t fault_flag	: 1;
		uint16_t temp5	: 1;
		uint16_t temp6	: 1;
		uint16_t temp7	: 1;
		uint16_t temp8	: 1;
	};
}s_DM_REG;
#pragma pack(pop)

typedef struct s_evon_app_dm
{
	uint16_t interval_counter;
	uint8_t found_frame;
	uint16_t dm_rx_buf[DM_ENUM_TOTAL_COUNT];
	uint8_t dm_tx_buf[DM_MAX_TX_BUFFER];
	uint16_t dm_tx_cnt;
	uint16_t version;
	uint8_t write_command_func;
	uint8_t read_command_func;
	eDM_State state;
	s_DM_REG	reg;
}s_EGTN_APP_DM;

#define DMAPP_REG_INIT_OK			(1 << 0)
#define DMAPP_REG_VALUE_REPLY		(1 << 1)
#define DMAPP_CONFIG_WRITE_SET		(1 << 2)
#define DMAPP_CONFIG_WRITE_REPLY	(1 << 3)
#define DMAPP_CONFIG_READ_SET		(1 << 4)
#define DMAPP_CONFIG_READ_REPLY		(1 << 5)
#define DMAPP_REG_MSG_TX_ENABLE		(1 << 6)
#define DMAPP_REG_MSG_TX_COMPLETE	(1 << 7)

extern uint16_t wCRCTable[];

void EGTN_APP_DM_req(uint16_t cmd, uint16_t addr, uint16_t value);
void EGTN_APP_DM_push_ringbuffer(uint8_t comdt);
void EGTN_APP_DM_modbusframesearch();
void EGTN_APP_DM_located_in_timer();
uint16_t EGTN_APP_DM_get_voltage();
uint32_t EGTN_APP_DM_get_current();
uint32_t EGTN_APP_DM_get_active_energy();

void EGTN_APP_DM_set_value_comm(uint8_t mode);
void EGTN_APP_DM_set_config_write_request(uint8_t *send_data, uint8_t send_length);
void EGTN_APP_DM_set_config_read_request(uint8_t send_data);
uint8_t EGTN_APP_DM_config_write_reply(uint8_t *temp_data);
uint8_t EGTN_APP_DM_config_read_reply(uint8_t *temp_data, uint8_t *temp_len);
uint8_t EGTN_APP_DM_is_reset_complete();
uint8_t EGTN_APP_DM_is_init_ok();
uint16_t EGTN_APP_DM_get_version();
uint8_t EGTN_APP_DM_get_value(uint8_t *buf);
void EGTN_APP_DM_startup();
void EGTN_APP_DM_comm_process();



#endif /* EGTN_APP_APP_PM_COMM_EGTN_APP_PM_COMM_H_ */

/*
 * egtn_app_evse_comm.h
 *
 *  Created on: Sep 15, 2025
 *      Author: USER
 */

#ifndef EGTN_APP_APP_EVSE_COMM_EGTN_APP_EVSE_COMM_H_
#define EGTN_APP_APP_EVSE_COMM_EGTN_APP_EVSE_COMM_H_

#include "main.h"
#include "usart.h"
#include "string.h"

#include "egtn_mw_it.h"
#include "egtn_mw_uart.h"
#include "egtn_lib_logging.h"
#include "egtn_lib_userdelay.h"
#include "egtn_lib_u8queue.h"
#include "egtn_lib_complement.h"
#include "egtn_lib_bitop.h"

#define EVSECOMM_RING_BUFFER_SIZE	50000

void EGTN_APP_EVSECOMM_logbuf_flush();
void EGTN_APP_EVSECOMM_push_ringbuffer(uint8_t comdt);
void EGTN_APP_EVSECOMM_startup();
void EGTN_APP_EVSECOMM_main();
void EGTN_APP_EVSECOMM_process();

#endif /* EGTN_APP_APP_EVSE_COMM_EGTN_APP_EVSE_COMM_H_ */

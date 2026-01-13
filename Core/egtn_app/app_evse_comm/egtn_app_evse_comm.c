#include "egtn_app_evse_comm.h"

static uint8_t evsecomm_ring_buffer[EVSECOMM_RING_BUFFER_SIZE] = {'\0', };
static s_EGTN_LIB_QUEUE evsecomm_queue = {evsecomm_ring_buffer, EVSECOMM_RING_BUFFER_SIZE, 0, 0, 0};
uint16_t evsecomm_logbuf_index = 0;
static char evsecomm_logbuf[EVSECOMM_RING_BUFFER_SIZE];
static gUserDelay gDelay_evsecomm_periodic_loop_time;

void EGTN_APP_EVSECOMM_logbuf_flush()
{
	memset(evsecomm_logbuf,'\0',EVSECOMM_RING_BUFFER_SIZE);
	evsecomm_logbuf_index = 0;
	printf("app_evsecomm_logbuf_flush______________________\r\n");
}

void app_evsecomm_logbuf_push(uint8_t value)
{
	evsecomm_logbuf[evsecomm_logbuf_index++] = value;
	if(EVSECOMM_RING_BUFFER_SIZE <= evsecomm_logbuf_index)
	{
		EGTN_APP_EVSECOMM_logbuf_flush();
	}
}

void app_evsecomm_search_evse_model()
{
	uint8_t np = 0; //  0 : ~~~~01 , 1 : ~~~~02
	uint8_t kw = 0; //  0 : ???, 1 : 7kW, 2 : 11kW
	uint8_t smart = 0;	// 0 : ??? , 1 : EGSW100703 , 2 : EGSW101103

	if(NULL != (strstr(evsecomm_logbuf,"----- AC EVSE NP--------")))
	{
		np = 1;
	}

	if(NULL != (strstr(evsecomm_logbuf,"mode : EVSE_7KW")))
	{
		kw = 1;
	}

	if(NULL != (strstr(evsecomm_logbuf,"mode : EVSE_11KW")))
	{
		kw = 2;
	}

	if(NULL != (strstr(evsecomm_logbuf,"mode : SMART_7KW")))
	{
		smart = 1;
	}

	if(NULL != (strstr(evsecomm_logbuf,"mode : SMART_11KW")))
	{
		smart = 2;
	}


	if(1 == smart)
	{
		EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(AC_MODEL_EGSW100703);
	}
	else if(2 == smart)
	{
		EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(AC_MODEL_EGSW101103);
	}
	else if((0 == np) && (1 == kw))
	{
		EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(AC_MODEL_EGSW100701);
	}
	else if((0 == np) && (2 == kw))
	{
		EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(AC_MODEL_EGSW101101);
	}
	else if((1 == np) && (1 == kw))
	{
		EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(AC_MODEL_EGSW100702);
	}
	else if((1 == np) && (2 == kw))
	{
		EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(AC_MODEL_EGSW101102);
	}
}

void app_evsecomm_framesearch()
{
#if 0	// TODO : TEST
	int i;
	uint16_t rxlen = 0;
	uint8_t rxdata = 0x00;
	//uint16_t etx_pointer = 0;

	rxlen = EGTN_LIB_U8QUEUE_comLen(&evsecomm_queue);
	//printf("rxlen : %d\r\n",rxlen);

	if(rxlen > 0)
	{
		for(i=0;i<rxlen;i++)
		{
			printf("%c",EGTN_LIB_U8QUEUE_get_byte(&evsecomm_queue));
		}
		printf("\r\n");
	}
#endif

	int i;
	uint16_t rxlen = 0;
	uint8_t rxdata = 0x00;
	//uint16_t etx_pointer = 0;

	rxlen = EGTN_LIB_U8QUEUE_comLen(&evsecomm_queue);
	//printf("rxlen : %d\r\n",rxlen);

	if(rxlen > 0)
	{
		for(i=0;i<rxlen;i++)
		{
			rxdata = EGTN_LIB_U8QUEUE_get_byte(&evsecomm_queue);
			printf("%c",rxdata);
			app_evsecomm_logbuf_push(rxdata);
		}
		printf("\r\n");
	}

}

void app_evsecomm_frameinterpret()
{

}

void app_evsecomm_frameprocess()
{
	app_evsecomm_search_evse_model();
}

void EGTN_APP_EVSECOMM_push_ringbuffer(uint8_t comdt)
{
	EGTN_LIB_U8QUEUE_push_ring(&evsecomm_queue, comdt);
}

void EGTN_APP_EVSECOMM_startup()
{
	EGTN_APP_EVSECOMM_logbuf_flush();

	EGTN_LIB_USERDELAY_set(&gDelay_evsecomm_periodic_loop_time,100);
}

void EGTN_APP_EVSECOMM_main()
{
	app_evsecomm_framesearch();

	app_evsecomm_frameinterpret();

	app_evsecomm_frameprocess();

	//app_pc_comm_rply();
}

void EGTN_APP_EVSECOMM_process()
{
	EGTN_LIB_USERDELAY_start(&gDelay_evsecomm_periodic_loop_time, DELAY_RENEW_OFF);

    if(EGTN_LIB_USERDELAY_isfired(&gDelay_evsecomm_periodic_loop_time))
    {
    	EGTN_APP_EVSECOMM_main();

	  	EGTN_LIB_USERDELAY_start(&gDelay_evsecomm_periodic_loop_time, DELAY_RENEW_ON);
    }
}

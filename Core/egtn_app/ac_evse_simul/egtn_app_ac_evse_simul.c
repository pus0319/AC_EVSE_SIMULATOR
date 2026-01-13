/*
 * egtn_app_ac_evse_simul.c
 *
 *  Created on: Jul 31, 2025
 *      Author: USER
 */

#include "egtn_app_ac_evse_simul.h"

static sAC_EVSE_SIMUL_INFO	ac_evse_simulator;
static sAC_EVSE_CONNECTED_INFO	ac_evse_connected;

SM_DEFINE(AC_EVSE_SIMUL_SM, &ac_evse_simulator);

static gUserDelay gDelay_aesimul_periodic_loop_time;
static gUserDelay gDelay_auto_test_evse_check_time;
static gUserDelay gDelay_auto_test_finish_time;
static gUserDelay gDelay_auto_test_cancel_time;
static gUserDelay gDelay_auto_leakage_delay_time;
static gUserDelay gDelay_auto_leakage_active_time;
static gUserDelay gDelay_auto_total_test_finish_delay_time;
static gUserDelay gTimeout_auto_test_fault_time;

void app_simul_auto_total_test_process();
/*
 ********************** AC_EVSE_SIMUL State func, map*********************************
 */
STATE_DECLARE(Simul_ready,NoEventData);
STATE_DECLARE(Fault_handler,NoEventData);
ENTRY_DECLARE(Fault_handler,NoEventData);
EXIT_DECLARE(Fault_handler);
STATE_DECLARE(Mode_select_handler,sSIMUL_HANDLE_INFO);
GUARD_DECLARE(Mode_select_handler,sSIMUL_HANDLE_INFO);
ENTRY_DECLARE(Mode_select_handler,sSIMUL_HANDLE_INFO);
EXIT_DECLARE(Mode_select_handler);
STATE_DECLARE(Standby_handler,NoEventData);
ENTRY_DECLARE(Standby_handler,NoEventData);
EXIT_DECLARE(Standby_handler);
STATE_DECLARE(Standby_test_select_handler,sSIMUL_HANDLE_INFO);
ENTRY_DECLARE(Standby_test_select_handler,sSIMUL_HANDLE_INFO);
EXIT_DECLARE(Standby_test_select_handler);
STATE_DECLARE(Standby_self_test_start,NoEventData);
GUARD_DECLARE(Standby_self_test_start,NoEventData);
STATE_DECLARE(Standby_self_test_1,NoEventData);
STATE_DECLARE(Standby_self_test_1_isfinished,NoEventData);
EXIT_DECLARE(Standby_self_test_1_isfinished);
STATE_DECLARE(Standby_self_test_2,NoEventData);
STATE_DECLARE(Standby_self_test_2_isfinished,NoEventData);
EXIT_DECLARE(Standby_self_test_2_isfinished);
STATE_DECLARE(Standby_self_test_3,NoEventData);
STATE_DECLARE(Standby_self_test_3_isfinished,NoEventData);
EXIT_DECLARE(Standby_self_test_3_isfinished);
STATE_DECLARE(Standby_self_test_end,NoEventData);
STATE_DECLARE(Standby_test_cancel,NoEventData);
STATE_DECLARE(Standby_test_fault,NoEventData);
STATE_DECLARE(Manual_handler,NoEventData);
ENTRY_DECLARE(Manual_handler,NoEventData);
EXIT_DECLARE(Manual_handler);
STATE_DECLARE(Auto_handler,NoEventData);
ENTRY_DECLARE(Auto_handler,NoEventData);
EXIT_DECLARE(Auto_handler);
STATE_DECLARE(Auto_test_select_handler,sSIMUL_HANDLE_INFO);
ENTRY_DECLARE(Auto_test_select_handler,sSIMUL_HANDLE_INFO);
EXIT_DECLARE(Auto_test_select_handler);
STATE_DECLARE(Auto_test_cancel,NoEventData);
STATE_DECLARE(Auto_test_fault,NoEventData);
STATE_DECLARE(Auto_test_booting,NoEventData);
STATE_DECLARE(Auto_test_booting_isfinished,NoEventData);
EXIT_DECLARE(Auto_test_booting_isfinished);
STATE_DECLARE(Auto_test_evse_check,NoEventData);
STATE_DECLARE(Auto_test_evse_check_isfinished,NoEventData);
EXIT_DECLARE(Auto_test_evse_check_isfinished);
STATE_DECLARE(Auto_test_start_charging,NoEventData);
STATE_DECLARE(Auto_test_start_charging_isfinished,NoEventData);
EXIT_DECLARE(Auto_test_start_charging_isfinished);
STATE_DECLARE(Auto_test_active_leakage,NoEventData);
STATE_DECLARE(Auto_test_active_leakage_isfinished,NoEventData);
EXIT_DECLARE(Auto_test_active_leakage_isfinished);
STATE_DECLARE(Auto_test_push_emg,NoEventData);
STATE_DECLARE(Auto_test_push_emg_isfinished,NoEventData);
EXIT_DECLARE(Auto_test_push_emg_isfinished);
STATE_DECLARE(Auto_test_pull_emg,NoEventData);
STATE_DECLARE(Auto_test_pull_emg_isfinished,NoEventData);
EXIT_DECLARE(Auto_test_pull_emg_isfinished);
STATE_DECLARE(Auto_test_stop_charging,NoEventData);
STATE_DECLARE(Auto_test_stop_charging_isfinished,NoEventData);
EXIT_DECLARE(Auto_test_stop_charging_isfinished);
STATE_DECLARE(Auto_test_evse_pwroff,NoEventData);
STATE_DECLARE(Auto_test_evse_pwroff_isfinished,NoEventData);
EXIT_DECLARE(Auto_test_evse_pwroff_isfinished);
STATE_DECLARE(Auto_pwr_in_test_start,NoEventData);
GUARD_DECLARE(Auto_pwr_in_test_start,NoEventData);
STATE_DECLARE(Auto_pwr_in_test_end,NoEventData);
STATE_DECLARE(Auto_basic_test_start,NoEventData);
GUARD_DECLARE(Auto_basic_test_start,NoEventData);
STATE_DECLARE(Auto_basic_test_end,NoEventData);
STATE_DECLARE(Auto_leakage_c_test_start,NoEventData);
GUARD_DECLARE(Auto_leakage_c_test_start,NoEventData);
STATE_DECLARE(Auto_leakage_c_test_end,NoEventData);
STATE_DECLARE(Auto_option_test_start,NoEventData);
GUARD_DECLARE(Auto_option_test_start,NoEventData);
STATE_DECLARE(Auto_option_test_end,NoEventData);

BEGIN_STATE_MAP_EX(sAC_EVSE_SIMUL_INFO)
	STATE_MAP_ENTRY_ALL_EX(ST_Simul_ready, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Fault_handler, 0, EN_Fault_handler, EX_Fault_handler)
	STATE_MAP_ENTRY_ALL_EX(ST_Mode_select_handler, GD_Mode_select_handler, EN_Mode_select_handler, EX_Mode_select_handler)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_handler, 0, EN_Standby_handler, EX_Standby_handler)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_test_select_handler, 0, EN_Standby_test_select_handler, EX_Standby_test_select_handler)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_self_test_start, GD_Standby_self_test_start, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_self_test_1, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_self_test_1_isfinished, 0, 0, EX_Standby_self_test_1_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_self_test_2, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_self_test_2_isfinished, 0, 0, EX_Standby_self_test_2_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_self_test_3, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_self_test_3_isfinished, 0, 0, EX_Standby_self_test_3_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_self_test_end, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_test_cancel, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Standby_test_fault, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Manual_handler, 0, EN_Manual_handler, EX_Manual_handler)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_handler, 0, EN_Auto_handler, EX_Auto_handler)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_select_handler, 0, EN_Auto_test_select_handler, EX_Auto_test_select_handler)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_cancel, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_fault, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_booting, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_booting_isfinished, 0, 0, EX_Auto_test_booting_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_evse_check, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_evse_check_isfinished, 0, 0, EX_Auto_test_evse_check_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_start_charging, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_start_charging_isfinished, 0, 0, EX_Auto_test_start_charging_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_active_leakage, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_active_leakage_isfinished, 0, 0, EX_Auto_test_active_leakage_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_push_emg, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_push_emg_isfinished, 0, 0, EX_Auto_test_push_emg_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_pull_emg, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_pull_emg_isfinished, 0, 0, EX_Auto_test_pull_emg_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_stop_charging, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_stop_charging_isfinished, 0, 0, EX_Auto_test_stop_charging_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_evse_pwroff, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_test_evse_pwroff_isfinished, 0, 0, EX_Auto_test_evse_pwroff_isfinished)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_pwr_in_test_start, GD_Auto_pwr_in_test_start, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_pwr_in_test_end, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_basic_test_start, GD_Auto_basic_test_start, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_basic_test_end, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_leakage_c_test_start, GD_Auto_leakage_c_test_start, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_leakage_c_test_end, 0, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_option_test_start, GD_Auto_option_test_start, 0, 0)
	STATE_MAP_ENTRY_ALL_EX(ST_Auto_option_test_end, 0, 0, 0)
END_STATE_MAP_EX(sAC_EVSE_SIMUL_INFO)
/*
 *******************************************************************************************
 */

STATE_DEFINE(Simul_ready,NoEventData)
{
	SM_PRINTF("%s ST_Simul_ready\r\n",self->name);

	//init hw parameter

	SM_PRINTF("%s ST_Simul_ready : wait Set_Simulator(mode)\r\n",self->name);
}
STATE_DEFINE(Fault_handler,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	int i = 0;

	SM_PRINTF("%s ST_Fault_handler\r\n",self->name);

	for(i=0;i<MAX_ECODE;i++)
	{
		if((ECODE_SIMUL_EMG != i) && (1 == psimulinfo->fault_list[i].occurred))
		{
			psimulinfo->fault_list[i].occurred = 0;
			SM_PRINTF("%s ST_Fault_handler : fault reset : %d\r\n",self->name, psimulinfo->fault_list[i].occurred);
		}
	}

	switch(psimulinfo->simul_current_mode)
	{
		case SIMUL_MODE_STANDBY :
			SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
		break;
		case SIMUL_MODE_MANUAL :
			SM_InternalEvent(ST_MANUAL_HANDLER,NULL);
		break;
		case SIMUL_MODE_AUTO :
			SM_InternalEvent(ST_AUTO_HANDLER,NULL);
		break;
	}

}
ENTRY_DEFINE(Fault_handler,NoEventData)
{
	SM_PRINTF("%s EN_Fault_handler\r\n",self->name);

}
EXIT_DEFINE(Fault_handler)
{
	SM_PRINTF("%s EX_Fault_handler\r\n",self->name);


	SM_PRINTF("%s EX_Fault_handler : exit fault\r\n",self->name);
}
STATE_DEFINE(Mode_select_handler,sSIMUL_HANDLE_INFO)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Mode_select_handler\r\n",self->name);

	switch(psimulinfo->simul_current_mode)
	{
		case SIMUL_MODE_STANDBY :
			SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
		break;
		case SIMUL_MODE_MANUAL :
			SM_InternalEvent(ST_MANUAL_HANDLER,NULL);
		break;
		case SIMUL_MODE_AUTO :
			SM_InternalEvent(ST_AUTO_HANDLER,NULL);
		break;
	}
}
GUARD_DEFINE(Mode_select_handler,sSIMUL_HANDLE_INFO)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint16_t mode = psimulinfo->simul_current_mode;
	int ret_value = 1;

	SM_PRINTF("%s GD_Mode_select_handler\r\n",self->name);

	if(mode < MAX_SIMUL_MODE)
	{
		switch(mode)
		{
			case SIMUL_MODE_STANDBY :
				SM_PRINTF("%s GD_Mode_select_handler : MODE_STANDBY\r\n",self->name);
			break;
			case SIMUL_MODE_MANUAL :
				SM_PRINTF("%s GD_Mode_select_handler : MODE_MANUAL\r\n",self->name);
			break;
			case SIMUL_MODE_AUTO :
				SM_PRINTF("%s GD_Mode_select_handler : MODE_AUTO\r\n",self->name);
			break;
		}
	}
	else
	{
		ret_value = 0;
	}


	if(0 == ret_value)
	{
		SM_PRINTF("%s GD_Mode_select_handler : false\r\n",self->name);
	}
	else
	{
		SM_PRINTF("%s GD_Mode_select_handler : true\r\n",self->name);
	}

	return ret_value;
}
ENTRY_DEFINE(Mode_select_handler,sSIMUL_HANDLE_INFO)
{
	uint16_t mode = pEventData->mode;

	SM_PRINTF("%s EN_Mode_select_handler\r\n",self->name);

	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	psimulinfo->simul_current_mode = mode;

}
EXIT_DEFINE(Mode_select_handler)
{
	SM_PRINTF("%s EX_Mode_select_handler\r\n",self->name);

}
STATE_DEFINE(Standby_handler,NoEventData)
{
	//SM_PRINTF("%s ST_Standby_handler\r\n",self->name);

}
ENTRY_DEFINE(Standby_handler,NoEventData)
{
	SM_PRINTF("%s EN_Standby_handler\r\n",self->name);

	SM_PRINTF("%s EN_Standby_handler : set default_ctl\r\n",self->name);

	EGTN_APP_AESIMUL_set_default_standby();
}
EXIT_DEFINE(Standby_handler)
{
	SM_PRINTF("%s EX_Standby_handler\r\n",self->name);

}
STATE_DEFINE(Standby_test_select_handler,sSIMUL_HANDLE_INFO)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint16_t testmode = pEventData->test;

	SM_PRINTF("%s ST_Standby_test_select_handler\r\n",self->name);

	switch(testmode)
	{
		case SIMUL_TEST_STANDBY_SELF_TEST :
			SM_PRINTF("%s ST_Standby_test_select_handler : SELF_TEST\r\n",self->name);

			psimulinfo->simul_current_test = testmode;

			SM_InternalEvent(ST_STANDBY_SELF_TEST_START,NULL);
		break;
		default :
			SM_PRINTF("%s ST_Standby_test_select_handler : NOT. go to Standby_handler\r\n",self->name);
			SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
		break;
	}
}
ENTRY_DEFINE(Standby_test_select_handler,sSIMUL_HANDLE_INFO)
{
	SM_PRINTF("%s EN_Standby_test_select_handler\r\n",self->name);

}
EXIT_DEFINE(Standby_test_select_handler)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s EX_Standby_test_select_handler\r\n",self->name);

	psimulinfo->simul_current_stat = SIMUL_STAT_ALIVE;
}
STATE_DEFINE(Standby_self_test_start,NoEventData)
{
	SM_PRINTF("%s ST_Standby_self_test_start\r\n",self->name);

	if(1)
	{
		SM_InternalEvent(ST_STANDBY_SELF_TEST_1,NULL);
	}
}
GUARD_DEFINE(Standby_self_test_start,NoEventData)
{
	int ret_value = 1;

	SM_PRINTF("%s GD_Standby_self_test_start\r\n",self->name);

	if(0 == ret_value)
	{
		SM_PRINTF("%s GD_Standby_self_test_start : false\r\n",self->name);
	}
	else
	{
		SM_PRINTF("%s GD_Standby_self_test_start : true\r\n",self->name);
	}

	return ret_value;
}
STATE_DEFINE(Standby_self_test_1,NoEventData)
{
	SM_PRINTF("%s ST_Standby_self_test_1\r\n",self->name);

	//testing...
}
STATE_DEFINE(Standby_self_test_1_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Standby_self_test_1_isfinished\r\n",self->name);

	//check test result...

	if(1)//test result is ok
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_TEST_STANDBY_SELF_TEST :
				SM_PRINTF("%s ST_Standby_self_test_1_isfinished__go to self_test_2\r\n",self->name);
				SM_InternalEvent(ST_STANDBY_SELF_TEST_2,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Standby_self_test_1_isfinished : NOT. go to Standby_handler\r\n",self->name);
				SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
			break;
		}
	}
}
EXIT_DEFINE(Standby_self_test_1_isfinished)
{
	SM_PRINTF("%s EX_Standby_self_test_1_isfinished\r\n",self->name);

}
STATE_DEFINE(Standby_self_test_2,NoEventData)
{
	SM_PRINTF("%s ST_Standby_self_test_2\r\n",self->name);

	//testing...
}
STATE_DEFINE(Standby_self_test_2_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Standby_self_test_2_isfinished\r\n",self->name);

	//check test result...

	if(1)//test result is ok
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_TEST_STANDBY_SELF_TEST :
				SM_PRINTF("%s ST_Standby_self_test_2_isfinished__go to self_test_2\r\n",self->name);
				SM_InternalEvent(ST_STANDBY_SELF_TEST_3,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Standby_self_test_2_isfinished : NOT. go to Standby_handler\r\n",self->name);
				SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
			break;
		}
	}
}
EXIT_DEFINE(Standby_self_test_2_isfinished)
{
	SM_PRINTF("%s EX_Standby_self_test_2_isfinished\r\n",self->name);

}
STATE_DEFINE(Standby_self_test_3,NoEventData)
{
	SM_PRINTF("%s ST_Standby_self_test_3\r\n",self->name);

	//testing...
}
STATE_DEFINE(Standby_self_test_3_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Standby_self_test_3_isfinished\r\n",self->name);

	//check test result...

	if(1)//test result is ok
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_TEST_STANDBY_SELF_TEST :
				SM_PRINTF("%s ST_Standby_self_test_3_isfinished__go to self_test_end\r\n",self->name);
				SM_InternalEvent(ST_STANDBY_SELF_TEST_END,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Standby_self_test_3_isfinished : NOT. go to Standby_handler\r\n",self->name);
				SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
			break;
		}
	}
}
EXIT_DEFINE(Standby_self_test_3_isfinished)
{
	SM_PRINTF("%s EX_Standby_self_test_3_isfinished\r\n",self->name);

}
STATE_DEFINE(Standby_self_test_end,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Standby_self_test_end\r\n",self->name);

	//check test result...

	if(1)//test result is ok
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_TEST_STANDBY_SELF_TEST :
				SM_PRINTF("%s ST_Standby_self_test_3_isfinished__go to Standby_handler\r\n",self->name);
				SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Standby_self_test_3_isfinished : NOT. go to Standby_handler\r\n",self->name);
				SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
			break;
		}
	}
}
STATE_DEFINE(Standby_test_cancel,NoEventData)
{
	SM_PRINTF("%s ST_Standby_test_cancel\r\n",self->name);

	//init test state
	if(1)
	{
		SM_InternalEvent(ST_STANDBY_HANDLER,NULL);
	}
}
STATE_DEFINE(Standby_test_fault,NoEventData)
{
	SM_PRINTF("%s ST_Standby_test_fault\r\n",self->name);

	//set fault state
	if(1)
	{
		SM_InternalEvent(ST_FAULT_HANDLER,NULL);
	}
}
STATE_DEFINE(Manual_handler,NoEventData)
{
	//SM_PRINTF("%s ST_Manual_handler\r\n",self->name);

	//manual handle process()
	//SM_PRINTF("%s ST_Manual_handler : process()\r\n",self->name);
}
ENTRY_DEFINE(Manual_handler,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s EN_Manual_handler\r\n",self->name);

	SM_PRINTF("%s EN_Manual_handler : set default + modeset : mp\r\n",self->name);

	psimulinfo->simul_new_test = SIMUL_TEST_IDLE;
	EGTN_APP_AESIMUL_set_default_manual();
}
EXIT_DEFINE(Manual_handler)
{
	SM_PRINTF("%s EX_Manual_handler\r\n",self->name);

}
STATE_DEFINE(Auto_handler,NoEventData)
{
	//SM_PRINTF("%s ST_Auto_handler\r\n",self->name);

	//auto handle process()
	//SM_PRINTF("%s ST_Auto_handler : process()\r\n",self->name);

	app_simul_auto_total_test_process();
}
ENTRY_DEFINE(Auto_handler,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s EN_Auto_handler\r\n",self->name);

	SM_PRINTF("%s EN_Auto_handler : set default_ctl\r\n",self->name);

	EGTN_APP_AESIMUL_set_default_auto();

	if(1 == ac_evse_simulator.fault_list[ECODE_SIMUL_EMG].occurred)
	{
		EGTN_APP_AESIMUL_set_evse_input_ctl(EGTN_OFF);
	}

	if(0 == ac_evse_simulator.auto_total_test_info.availability)
	{
		ac_evse_simulator.auto_pwr_in_test_info.current_quantity = 0;
		ac_evse_simulator.auto_basic_test_info.current_quantity = 0;
		ac_evse_simulator.auto_leakage_c_test_info.current_quantity = 0;
		ac_evse_simulator.auto_option_test_info.current_quantity = 0;
	}

	psimulinfo->simul_current_stat = SIMUL_STAT_STANDBY;
	psimulinfo->simul_new_test = SIMUL_TEST_IDLE;

	//psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_X;
	//psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_X;
	//psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_X;
	//psimulinfo->auto_option_test_info.action_order = OPTION_TEST_X;
}
EXIT_DEFINE(Auto_handler)
{
	SM_PRINTF("%s EX_Auto_handler\r\n",self->name);

}
STATE_DEFINE(Auto_test_select_handler,sSIMUL_HANDLE_INFO)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint16_t testmode = pEventData->test;

	SM_PRINTF("%s ST_Auto_test_select_handler\r\n",self->name);

	if(SIMUL_STAT_STANDBY == psimulinfo->simul_current_stat)
	{
		switch(testmode)
		{
			case SIMUL_AUTO_PWR_IN_TEST :
				SM_PRINTF("%s ST_Auto_test_select_handler : PWR_IN_TEST\r\n",self->name);

				psimulinfo->simul_current_test = testmode;

				SM_InternalEvent(ST_AUTO_PWR_IN_TEST_START,NULL);
			break;
			case SIMUL_AUTO_BASIC_TEST :
				SM_PRINTF("%s ST_Auto_test_select_handler : BASIC_TEST\r\n",self->name);

				psimulinfo->simul_current_test = testmode;

				SM_InternalEvent(ST_AUTO_BASIC_TEST_START,NULL);
			break;
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				SM_PRINTF("%s ST_Auto_test_select_handler : LEAKAGE_C_TEST\r\n",self->name);

				psimulinfo->simul_current_test = testmode;

				SM_InternalEvent(ST_AUTO_LEAKAGE_C_TEST_START,NULL);
			break;
			case SIMUL_AUTO_OPTION_TEST :
				SM_PRINTF("%s ST_Auto_test_select_handler : OPTION_TEST\r\n",self->name);

				psimulinfo->simul_current_test = testmode;

				SM_InternalEvent(ST_AUTO_OPTION_TEST_START,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Auto_test_select_handler : NOT. go to Auto_handler\r\n",self->name);

				psimulinfo->simul_current_test = testmode;

				SM_InternalEvent(ST_AUTO_HANDLER,NULL);
			break;
		}
	}

}
ENTRY_DEFINE(Auto_test_select_handler,sSIMUL_HANDLE_INFO)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s EN_Auto_test_select_handler\r\n",self->name);

	if(SIMUL_STAT_PAUSE == psimulinfo->simul_current_stat)
	{
		SM_PRINTF("%s EN_Auto_test_select_handler : Force set SIMUL_STAT_STANDBY \r\n",self->name);

		psimulinfo->simul_current_stat = SIMUL_STAT_STANDBY;
	}
}
EXIT_DEFINE(Auto_test_select_handler)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s EX_Auto_test_select_handler\r\n",self->name);

	psimulinfo->simul_current_stat = SIMUL_STAT_ALIVE;
}
STATE_DEFINE(Auto_test_cancel,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;

	SM_PRINTF("%s ST_Auto_test_cancel\r\n",self->name);

	psimulinfo->test_step = 0;
	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_RESULT_STOP;	//TODO : 97value
		break;
		case SIMUL_AUTO_BASIC_TEST :
			psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_RESULT_STOP;//TODO : 97value
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_RESULT_STOP;//TODO : 97value
		break;
		case SIMUL_AUTO_OPTION_TEST :
			psimulinfo->auto_option_test_info.action_order = OPTION_TEST_RESULT_STOP;//TODO : 97value
		break;
	}
	psimulinfo->simul_current_stat = SIMUL_STAT_FINISH;
	EGTN_LIB_USERDELAY_start(&gDelay_auto_test_cancel_time, DELAY_RENEW_OFF);

	if(EGTN_LIB_USERDELAY_isfired(&gDelay_auto_test_cancel_time))
	{
		EGTN_LIB_USERDELAY_stop(&gDelay_auto_test_cancel_time);
		is_test_result = 1;
	}

	//init test state
	if(1 == is_test_result)
	{
		EGTN_APP_AESIMUL_set_evse_modeset_ctl(SIMUL_EVSE_MODESET_STANDBY);
		EGTN_APP_AESIMUL_set_evse_input_ctl(EGTN_OFF);
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);

		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_PWR_IN_TEST :
				psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_X;
			break;
			case SIMUL_AUTO_BASIC_TEST :
				psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_X;
			break;
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_X;
			break;
			case SIMUL_AUTO_OPTION_TEST :
				psimulinfo->auto_option_test_info.action_order = OPTION_TEST_X;
			break;
		}

		SM_InternalEvent(ST_AUTO_HANDLER,NULL);
	}
}
STATE_DEFINE(Auto_test_fault,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Auto_test_fault\r\n",self->name);

	psimulinfo->simul_current_stat = SIMUL_STAT_FAULT;

	//check fail
	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_RESULT_FAIL;
		break;
		case SIMUL_AUTO_BASIC_TEST :
			psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_RESULT_FAIL;
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_RESULT_FAIL;
		break;
		case SIMUL_AUTO_OPTION_TEST :
			psimulinfo->auto_option_test_info.action_order = OPTION_TEST_RESULT_FAIL;
		break;
		default :
			// TODO : ERROR CODE
		break;
	}

	//set fault state


	if(1 == ac_evse_simulator.fault_list[ECODE_SIMUL_EMG].occurred)
	{
		SM_InternalEvent(ST_FAULT_HANDLER,NULL);
	}
}
STATE_DEFINE(Auto_test_booting,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	eAUTO_TEST_PARAMETER_TIMEOUT_DET temp_timeout = AUTO_TEST_PARAMETER_COMMON_TIMEOUT_DET_END;

	SM_PRINTF("%s ST_Auto_test_booting\r\n",self->name);

	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_WAIT_EVSE_BOOTING;
			temp_timeout = psimulinfo->auto_pwr_in_test_info.timeout;
		break;
		case SIMUL_AUTO_BASIC_TEST :
			psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_WAIT_EVSE_BOOTING;
			temp_timeout = psimulinfo->auto_basic_test_info.timeout;
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_WAIT_EVSE_BOOTING;
			temp_timeout = psimulinfo->auto_leakage_c_test_info.timeout;
		break;
		case SIMUL_AUTO_OPTION_TEST :
			psimulinfo->auto_option_test_info.action_order = OPTION_TEST_WAIT_EVSE_BOOTING;
			temp_timeout = psimulinfo->auto_option_test_info.timeout;
		break;
		default :
			// TODO : ERROR CODE
		break;
	}

	psimulinfo->test_step = 0;

	//booting. set and power on
	EGTN_APP_AESIMUL_set_evse_modeset_ctl(SIMUL_EVSE_MODESET_MP);
	//EGTN_APP_AESIMUL_set_evse_reset_ctl(EGTN_ON);
	EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_1000MSEC);
	EGTN_APP_AESIMUL_set_evse_input_ctl(EGTN_ON);
	EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_1000MSEC);
	//EGTN_APP_AESIMUL_set_evse_reset_ctl(EGTN_OFF);

	if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 120000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 180000);
	}
	else
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	EGTN_LIB_USERDELAY_start(&gTimeout_auto_test_fault_time, DELAY_RENEW_OFF);
}
STATE_DEFINE(Auto_test_booting_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;
	uint8_t is_test_fail = 0;
	char* temp_evse_model;

	SM_PRINTF("%s ST_Auto_test_booting_isfinished\r\n",self->name);

	//check test result...

	temp_evse_model = EGTN_APP_AESIMUL_get_ac_evse_connected_evse_model();

	if((SIMUL_STAT_ALIVE == psimulinfo->simul_current_stat)
			&& (SIMUL_CP_STAT_A == psimulinfo->cp_state)
			&& (0 != strcmp(temp_evse_model,"EGSW1XXXXX")))		//booting is ok?
	{
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
		is_test_result = 1;
	}

	if(EGTN_LIB_USERDELAY_isfired(&gTimeout_auto_test_fault_time))
	{
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
		is_test_fail = 1;
	}

	if(1 == is_test_result)
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_PWR_IN_TEST :
				SM_PRINTF("%s ST_Auto_test_booting_isfinished : go to evse_check\r\n",self->name);
				psimulinfo->auto_pwr_in_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_EVSE_CHECK,NULL);
			break;
			case SIMUL_AUTO_BASIC_TEST :
				SM_PRINTF("%s ST_Auto_test_booting_isfinished : go to start_charging\r\n",self->name);
				psimulinfo->auto_basic_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_START_CHARGING,NULL);
			break;
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				SM_PRINTF("%s ST_Auto_test_booting_isfinished : go to start_charging\r\n",self->name);
				psimulinfo->auto_leakage_c_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_START_CHARGING,NULL);
			break;
			case SIMUL_AUTO_OPTION_TEST :
				SM_PRINTF("%s ST_Auto_test_booting_isfinished : go to push_emg\r\n",self->name);
				psimulinfo->auto_option_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_PUSH_EMG,NULL);
			break;
			default :
				// TODO : ERROR CODE
				SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
			break;
		}
	}

	if(1 == is_test_fail)
	{
		if(SIMUL_CP_STAT_A != psimulinfo->cp_state)
		{
			psimulinfo->fault_list[ECODE_TEST_BOOTING_NOT_CP_SIGNAL].occurred = 1;
		}
		if(0 == strcmp(temp_evse_model,"EGSW1XXXXX"))
		{
			psimulinfo->fault_list[ECODE_TEST_BOOTING_NOT_RX_LOG].occurred = 1;
		}

		SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
	}
}
EXIT_DEFINE(Auto_test_booting_isfinished)
{
	SM_PRINTF("%s EX_Auto_test_booting_isfinished\r\n",self->name);

}
STATE_DEFINE(Auto_test_evse_check,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Auto_test_evse_check\r\n",self->name);

	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_BOOTING_OK_CHECK_PART_OK;
		break;
		default :
			// TODO : ERROR CODE
		break;
	}

	//evse_check. cp, debug messange etc...

	EGTN_LIB_USERDELAY_start(&gDelay_auto_test_evse_check_time,DELAY_RENEW_OFF);

}
STATE_DEFINE(Auto_test_evse_check_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;

	SM_PRINTF("%s ST_Auto_test_evse_check_isfinished\r\n",self->name);

	if((SIMUL_STAT_ALIVE == psimulinfo->simul_current_stat)
			&& (1 == EGTN_LIB_USERDELAY_isfired(&gDelay_auto_test_evse_check_time)))	//evse_check is ok?
	{
		is_test_result = 1;
	}

	if(1 == is_test_result)
	{
		EGTN_LIB_USERDELAY_stop(&gDelay_auto_test_evse_check_time);

		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_PWR_IN_TEST :
				SM_PRINTF("%s ST_Auto_test_evse_check_isfinished : go to evse_pwroff\r\n",self->name);
				psimulinfo->auto_pwr_in_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_EVSE_PWROFF,NULL);
			break;
			default :
				// TODO : ERROR CODE
				SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
			break;
		}
	}
}
EXIT_DEFINE(Auto_test_evse_check_isfinished)
{
	SM_PRINTF("%s EX_Auto_test_evse_check_isfinished\r\n",self->name);

}
STATE_DEFINE(Auto_test_start_charging,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	eAUTO_TEST_PARAMETER_TIMEOUT_DET temp_timeout = AUTO_TEST_PARAMETER_COMMON_TIMEOUT_DET_END;

	SM_PRINTF("%s ST_Auto_test_start_charging\r\n",self->name);

	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_BASIC_TEST :
			psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_BOOTING_OK_START_CHARGING;
			temp_timeout = psimulinfo->auto_basic_test_info.timeout;
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_BOOTING_OK_START_CHARGING;
			temp_timeout = psimulinfo->auto_leakage_c_test_info.timeout;
		break;
		default :
			// TODO : ERROR CODE
		break;
	}

	//start_charging. DC 12V -> DC 9V -> PMW 9V -> PWM 6V
	psimulinfo->test_step = 0;

	if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 120000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 180000);
	}
	else
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	EGTN_LIB_USERDELAY_start(&gTimeout_auto_test_fault_time, DELAY_RENEW_OFF);
}
STATE_DEFINE(Auto_test_start_charging_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;
	uint8_t is_test_fail = 0;
	char* temp_evse_model;

	temp_evse_model = EGTN_APP_AESIMUL_get_ac_evse_connected_evse_model();

	SM_PRINTF("%s ST_Auto_test_start_charging_isfinished\r\n",self->name);

	//check test result...
	if(SIMUL_STAT_ALIVE == psimulinfo->simul_current_stat)
	{
		printf("evse_output_phase_det : %d\r\n", psimulinfo->evse_output_phase_det);

		if(SIMUL_AUTO_BASIC_TEST == psimulinfo->simul_current_test)
		{
			switch(psimulinfo->test_step)
			{
				case 0 :
						psimulinfo->test_step = 1;
						EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_B_BASIC);
				break;
				case 1 :
					if((SIMUL_CP_STAT_B_BASIC == psimulinfo->cp_state) && (100 != psimulinfo->cp_pwm_duty) && (SIMUL_AC_PAHSE_NON_DEFINED == psimulinfo->evse_output_phase_det))
					{
						psimulinfo->test_step = 2;
						psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_CHARGING_OK_CHARGE_CHECK_V_A;
						EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_5000MSEC);
						EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_C_BASIC);
					}
				break;
				case 2 :
					if((SIMUL_CP_STAT_C_BASIC == psimulinfo->cp_state) && (100 != psimulinfo->cp_pwm_duty) && (SIMUL_AC_PAHSE_NON_DEFINED != psimulinfo->evse_output_phase_det))
					{
						psimulinfo->test_step = 3;
						EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_2000MSEC);
						EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_B_BASIC);
					}
				break;
				case 3 :
					if((SIMUL_CP_STAT_B_BASIC == psimulinfo->cp_state) && (100 != psimulinfo->cp_pwm_duty) && (SIMUL_AC_PAHSE_NON_DEFINED == psimulinfo->evse_output_phase_det))
					{
						psimulinfo->test_step = 4;
						EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_2000MSEC);
						EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_C_BASIC);
					}
				break;
				case 4 :
					if((SIMUL_CP_STAT_C_BASIC == psimulinfo->cp_state) && (100 != psimulinfo->cp_pwm_duty) && (SIMUL_AC_PAHSE_NON_DEFINED != psimulinfo->evse_output_phase_det))
					{
						psimulinfo->test_step = 5;
					}
				break;
				case 5 :
					if((0 == strcmp(temp_evse_model,"EGSW101101"))
						|| (0 == strcmp(temp_evse_model,"EGSW101102")))
					{
						if((psimulinfo->cp_pwm_duty > 78) && (psimulinfo->cp_pwm_duty < 88))
						{
							psimulinfo->test_step = 6;
						}
					}
					if((0 == strcmp(temp_evse_model,"EGSW100701"))
						|| (0 == strcmp(temp_evse_model,"EGSW100702")))
					{
						if((psimulinfo->cp_pwm_duty > 48) && (psimulinfo->cp_pwm_duty < 58))
						{
							psimulinfo->test_step = 6;
						}
					}
					if((0 == strcmp(temp_evse_model,"EGSW100703"))
						|| (0 == strcmp(temp_evse_model,"EGSW10113")))
					{
						psimulinfo->test_step = 6;
					}

				break;
			}

			if(6 == psimulinfo->test_step)
			{
				EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
				is_test_result = 1;
			}
		}
		else if(SIMUL_AUTO_LEAKAGE_C_TEST == psimulinfo->simul_current_test)
		{
			switch(psimulinfo->test_step)
			{
				case 0 :
						psimulinfo->test_step = 1;
						EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_B_BASIC);
				break;
				case 1 :
					if((SIMUL_CP_STAT_B_BASIC == psimulinfo->cp_state) && (100 != psimulinfo->cp_pwm_duty) && (SIMUL_AC_PAHSE_NON_DEFINED == psimulinfo->evse_output_phase_det))
					{
						psimulinfo->test_step = 2;
						psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_CHARGING_OK_LEAKAGE_CHECK_V_A;
						EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_5000MSEC);
						EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_C_BASIC);
					}
				break;
				case 2 :
					if((SIMUL_CP_STAT_C_BASIC == psimulinfo->cp_state) && (100 != psimulinfo->cp_pwm_duty) && (SIMUL_AC_PAHSE_NON_DEFINED != psimulinfo->evse_output_phase_det))
					{
						psimulinfo->test_step = 3;
						EGTN_LIB_USERDELAY_start(&gDelay_auto_leakage_delay_time, DELAY_RENEW_OFF);
					}
				break;
				case 3 :
					SM_PRINTF("%s ST_Auto_test_start_charging_isfinished : leakage set delay...\r\n",self->name);
					if(EGTN_LIB_USERDELAY_isfired(&gDelay_auto_leakage_delay_time))
					{
						EGTN_LIB_USERDELAY_stop(&gDelay_auto_leakage_delay_time);
						psimulinfo->test_step = 5;
					}
				break;
				case 5 :
					if((0 == strcmp(temp_evse_model,"EGSW101101"))
						|| (0 == strcmp(temp_evse_model,"EGSW101102")))
					{
						if((psimulinfo->cp_pwm_duty > 78) && (psimulinfo->cp_pwm_duty < 88))
						{
							psimulinfo->test_step = 6;
						}
					}
					if((0 == strcmp(temp_evse_model,"EGSW100701"))
						|| (0 == strcmp(temp_evse_model,"EGSW100702")))
					{
						if((psimulinfo->cp_pwm_duty > 48) && (psimulinfo->cp_pwm_duty < 58))
						{
							psimulinfo->test_step = 6;
						}
					}
					if((0 == strcmp(temp_evse_model,"EGSW100703"))
						|| (0 == strcmp(temp_evse_model,"EGSW10113")))
					{
						psimulinfo->test_step = 6;
					}

				break;
			}

			if(6 == psimulinfo->test_step)
			{
				EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
				is_test_result = 1;
			}
		}

	}

	if(EGTN_LIB_USERDELAY_isfired(&gTimeout_auto_test_fault_time))
	{
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
		is_test_fail = 1;
	}


	if(1 == is_test_result)
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_BASIC_TEST :
				SM_PRINTF("%s ST_Auto_test_start_charging_isfinished : go to stop charging\r\n",self->name);
				psimulinfo->auto_basic_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_STOP_CHARGING,NULL);
			break;
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				SM_PRINTF("%s ST_Auto_test_start_charging_isfinished : go to active leakage\r\n",self->name);
				psimulinfo->auto_leakage_c_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_ACTIVE_LEAKAGE,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Auto_test_start_charging_isfinished : NOT. go to fault\r\n",self->name);
				SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
			break;
		}
	}

	if(1 == is_test_fail)
	{
		if((1 == psimulinfo->test_step) || (3 == psimulinfo->test_step))
		{
			if(SIMUL_CP_STAT_B_BASIC != psimulinfo->cp_state)
			{
				psimulinfo->fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_ON].occurred = 1;
			}
			if(SIMUL_AC_PAHSE_NON_DEFINED != psimulinfo->evse_output_phase_det)
			{
				psimulinfo->fault_list[ECODE_TEST_CHARGING_START_NOT_PWR_OFF].occurred = 1;
			}

			if((0 == psimulinfo->fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_ON].occurred)
				&& (0 == psimulinfo->fault_list[ECODE_TEST_CHARGING_START_NOT_PWR_OFF].occurred))
			{
				psimulinfo->fault_list[ECODE_TEST_CHARGING_START_DOING_TIMEOUT].occurred = 1;
			}
		}
		if((2 == psimulinfo->test_step) || (4 == psimulinfo->test_step))
		{
			if(SIMUL_CP_STAT_C_BASIC != psimulinfo->cp_state)
			{
				psimulinfo->fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_OFF].occurred = 1;
			}
			if(SIMUL_AC_PAHSE_NON_DEFINED == psimulinfo->evse_output_phase_det)
			{
				psimulinfo->fault_list[ECODE_TEST_CHARGING_START_NOT_PWR_ON].occurred = 1;
			}
		}
		if(100 == psimulinfo->cp_pwm_duty)
		{
			psimulinfo->fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_DUTY].occurred = 1;
		}
		if(5 == psimulinfo->test_step)
		{
			psimulinfo->fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_MATCHING].occurred = 1;
		}

		SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
	}
}
EXIT_DEFINE(Auto_test_start_charging_isfinished)
{
	SM_PRINTF("%s EX_Auto_test_start_charging_isfinished\r\n",self->name);

}
STATE_DEFINE(Auto_test_active_leakage,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	eAUTO_TEST_PARAMETER_TIMEOUT_DET temp_timeout = AUTO_TEST_PARAMETER_COMMON_TIMEOUT_DET_END;

	SM_PRINTF("%s ST_Auto_test_active_leakage\r\n",self->name);

	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_CHARGING_OK_LEAKAGE_CHECK_V_A;
			temp_timeout = 	psimulinfo->auto_leakage_c_test_info.timeout;
		break;
		default :
			//TODO : ERROR CODE
		break;
	}

	//active_leakage
#if 0
	switch(psimulinfo->auto_leakage_c_test_info.leakage_c_time)
	{
		case SIMUL_LEAKAGE_CTL_0P3SEC :
			EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_0P3SEC);
		break;
		case SIMUL_LEAKAGE_CTL_0P5SEC :
			EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_0P5SEC);
		break;
		case SIMUL_LEAKAGE_CTL_0P7SEC :
			EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_0P7SEC);
		break;
		case SIMUL_LEAKAGE_CTL_1P0SEC :
			EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_1P0SEC);
		break;
		default :
			// TODO : ERROR CODE
		break;
	}
#else
	EGTN_LIB_USERDELAY_start(&gDelay_auto_leakage_active_time, DELAY_RENEW_OFF);
	EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_AUTO_TEST_SEQ);
#endif

	if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 120000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 180000);
	}
	else
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	EGTN_LIB_USERDELAY_start(&gTimeout_auto_test_fault_time, DELAY_RENEW_OFF);

}
STATE_DEFINE(Auto_test_active_leakage_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;
	uint8_t is_test_fail = 0;

	SM_PRINTF("%s ST_Auto_test_active_leakage_isfinished\r\n",self->name);

	printf("evse_output_phase_det : %d\r\n", psimulinfo->evse_output_phase_det);

	if(EGTN_LIB_USERDELAY_isfired(&gDelay_auto_leakage_active_time))
	{
		if((SIMUL_STAT_ALIVE == psimulinfo->simul_current_stat)
			&& (SIMUL_AC_PAHSE_ACTIVE == psimulinfo->evse_output_phase_det)) //active_leakage -> power cut or stop charging is ok?
		{
			EGTN_LIB_USERDELAY_stop(&gDelay_auto_leakage_active_time);
			EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
			is_test_result = 1;
		}
	}


	if(EGTN_LIB_USERDELAY_isfired(&gTimeout_auto_test_fault_time))
	{
		EGTN_LIB_USERDELAY_stop(&gDelay_auto_leakage_active_time);
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
		is_test_fail = 1;
	}

	if(1 == is_test_result)
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				SM_PRINTF("%s ST_Auto_test_active_leakage_isfinished : go to stop charging\r\n",self->name);
				psimulinfo->auto_leakage_c_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_STOP_CHARGING,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Auto_test_active_leakage_isfinished : NOT. go to fault\r\n",self->name);
				SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
			break;
		}
	}

	if(1 == is_test_fail)
	{
		if(SIMUL_AC_PAHSE_NON_DEFINED != psimulinfo->evse_output_phase_det)
		{
			psimulinfo->fault_list[ECODE_TEST_LEAKAGE_NOT_DETECT].occurred = 1;
		}

		SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
	}
}
EXIT_DEFINE(Auto_test_active_leakage_isfinished)
{
	SM_PRINTF("%s EX_Auto_test_active_leakage_isfinished\r\n",self->name);

}
STATE_DEFINE(Auto_test_push_emg,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	eAUTO_TEST_PARAMETER_TIMEOUT_DET temp_timeout = AUTO_TEST_PARAMETER_COMMON_TIMEOUT_DET_END;

	SM_PRINTF("%s ST_Auto_test_push_emg\r\n",self->name);

	//push_emg order
	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_OPTION_TEST :
			psimulinfo->auto_option_test_info.action_order = OPTION_TEST_CHARGING_OK_PUSH_EMG;
			temp_timeout = 	psimulinfo->auto_option_test_info.timeout;
		break;
		default :
			//TODO : ERROR_CODE
		break;
	}

	if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 120000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 180000);
	}
	else
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	EGTN_LIB_USERDELAY_start(&gTimeout_auto_test_fault_time, DELAY_RENEW_OFF);
}
STATE_DEFINE(Auto_test_push_emg_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;
	uint8_t is_test_fail = 0;

	SM_PRINTF("%s ST_Auto_test_push_emg_isfinished\r\n",self->name);

	if((SIMUL_STAT_ALIVE == psimulinfo->simul_current_stat)
#if 0
		&& (100 == psimulinfo->cp_pwm_duty))
#else
		&& (SIMUL_CP_NON_DEFINED == psimulinfo->cp_state))
#endif
	{
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
		is_test_result = 1;
	}

	if(EGTN_LIB_USERDELAY_isfired(&gTimeout_auto_test_fault_time))
	{
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
		is_test_fail = 1;
	}
	//check test result...

	if(1 == is_test_result)//push_emg -> debug message or cp cut?
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_OPTION_TEST :
				SM_PRINTF("%s ST_Auto_test_push_emg_isfinished : go to pull emg\r\n",self->name);
				psimulinfo->auto_option_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_PULL_EMG,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Auto_test_push_emg_isfinished : NOT. go to fault\r\n",self->name);
				SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
			break;
		}
	}

	if(1 == is_test_fail)
	{
		if(SIMUL_CP_NON_DEFINED != psimulinfo->cp_state)
		{
			psimulinfo->fault_list[ECODE_TEST_EVSEEMG_NOT_DETECT].occurred = 1;
		}

		SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
	}
}
EXIT_DEFINE(Auto_test_push_emg_isfinished)
{
	SM_PRINTF("%s ST_Auto_test_push_emg_isfinished\r\n",self->name);

}
STATE_DEFINE(Auto_test_pull_emg,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	eAUTO_TEST_PARAMETER_TIMEOUT_DET temp_timeout = AUTO_TEST_PARAMETER_COMMON_TIMEOUT_DET_END;

	SM_PRINTF("%s ST_Auto_test_pull_emg\r\n",self->name);

	//pull_emg order
	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_OPTION_TEST :
			psimulinfo->auto_option_test_info.action_order = OPTION_TEST_BUTTON_OK_PULL_EMG;
			temp_timeout = 	psimulinfo->auto_option_test_info.timeout;
		break;
		default :
			//TODO : ERROR_CODE
		break;
	}

	if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 120000);
	}
	else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC == temp_timeout)
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 180000);
	}
	else
	{
		EGTN_LIB_USERDELAY_set(&gTimeout_auto_test_fault_time, 60000);
	}
	EGTN_LIB_USERDELAY_start(&gTimeout_auto_test_fault_time, DELAY_RENEW_OFF);
}
STATE_DEFINE(Auto_test_pull_emg_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;
	uint8_t is_test_fail = 0;

	SM_PRINTF("%s ST_Auto_test_pull_emg_isfinished\r\n",self->name);

	if((SIMUL_STAT_ALIVE == psimulinfo->simul_current_stat)
			&& (SIMUL_CP_STAT_A == psimulinfo->cp_state))//pull_emg -> debug message or dc 12v or 9v?
	{
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
		is_test_result = 1;
	}

	if(EGTN_LIB_USERDELAY_isfired(&gTimeout_auto_test_fault_time))
	{
		EGTN_LIB_USERDELAY_stop(&gTimeout_auto_test_fault_time);
		is_test_fail = 1;
	}

	if(1 == is_test_result)
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_OPTION_TEST :
				SM_PRINTF("%s ST_Auto_test_pull_emg_isfinished : go to evse_pwroff\r\n",self->name);
				psimulinfo->auto_option_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_EVSE_PWROFF,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Auto_test_pull_emg_isfinished : NOT. go to fault\r\n",self->name);
				SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
			break;
		}
	}

	if(1 == is_test_fail)
	{
		if(SIMUL_CP_STAT_A != psimulinfo->cp_state)
		{
			psimulinfo->fault_list[ECODE_TEST_EVSEEMG_NOT_DETECT].occurred = 1;
		}

		SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
	}
}
EXIT_DEFINE(Auto_test_pull_emg_isfinished)
{
	SM_PRINTF("%s EX_Auto_test_pull_emg_isfinished\r\n",self->name);

}
STATE_DEFINE(Auto_test_stop_charging,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Auto_test_stop_charging\r\n",self->name);

	//stop_charging PWM 6V -> PWM 9V -> DC 9V or DC 12V
	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_BASIC_TEST :
			psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_WAIT_EVSE_FINISH;
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_WAIT_EVSE_FINISH;
		break;
		default :
			//TODO : ERROR_CODE
		break;
	}

	psimulinfo->test_step = 0;
}
STATE_DEFINE(Auto_test_stop_charging_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;

	SM_PRINTF("%s ST_Auto_test_stop_charging_isfinished\r\n",self->name);

	//check test result...
	if(SIMUL_STAT_ALIVE == psimulinfo->simul_current_stat)
	{
		switch(psimulinfo->test_step)
		{
			case 0 :
					psimulinfo->test_step = 1;
					EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_500MSEC);
					EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_B_BASIC);
			break;
			case 1 :
				if((SIMUL_CP_STAT_B_BASIC == psimulinfo->cp_state))
				{
					psimulinfo->test_step = 2;
					EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_500MSEC);
					EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_A);
				}
			break;
			case 2 :
				if((SIMUL_CP_STAT_A == psimulinfo->cp_state))
				{
					psimulinfo->test_step = 3;
				}
			break;
		}
	}

	if(3 == psimulinfo->test_step)
	{
		is_test_result = 1;
	}
	if(1 == is_test_result)
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_BASIC_TEST :
				SM_PRINTF("%s ST_Auto_test_stop_charging_isfinished : go to evse_pwroff\r\n",self->name);
				psimulinfo->auto_basic_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_EVSE_PWROFF,NULL);
			break;
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				SM_PRINTF("%s ST_Auto_test_stop_charging_isfinished : go to evse_pwroff\r\n",self->name);
				psimulinfo->auto_leakage_c_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_TEST_EVSE_PWROFF,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Auto_test_stop_charging_isfinished : NOT. go to fault\r\n",self->name);
				SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
			break;
		}
	}
}
EXIT_DEFINE(Auto_test_stop_charging_isfinished)
{
	SM_PRINTF("%s EX_Auto_test_stop_charging_isfinished\r\n",self->name);

}
STATE_DEFINE(Auto_test_evse_pwroff,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Auto_test_evse_pwroff\r\n",self->name);

	switch(psimulinfo->simul_current_test)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_WAIT_EVSE_PWR_OFF;
		break;
		case SIMUL_AUTO_BASIC_TEST :
			psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_WAIT_EVSE_PWR_OFF;
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_WAIT_EVSE_PWR_OFF;
		break;
		case SIMUL_AUTO_OPTION_TEST :
			psimulinfo->auto_option_test_info.action_order = OPTION_TEST_WAIT_EVSE_PWR_OFF;
		break;
		default :
			//TODO :ERROR_CODE
		break;
	}

	psimulinfo->test_step = 0;
}
STATE_DEFINE(Auto_test_evse_pwroff_isfinished,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;

	SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished\r\n",self->name);

	//check test result...

	if(SIMUL_STAT_ALIVE == psimulinfo->simul_current_stat)
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_PWR_IN_TEST :
				if(AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON == psimulinfo->auto_pwr_in_test_info.end_to_evse_pwr_onoff)
				{
					SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : AUTO_PWR_IN_TEST _ EVSE PWR ON\r\n",self->name);
					psimulinfo->test_step = 1;
				}
			break;
			case SIMUL_AUTO_BASIC_TEST :
				if(AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON == psimulinfo->auto_basic_test_info.end_to_evse_pwr_onoff)
				{
					SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : AUTO_BASIC_TEST _ EVSE PWR ON\r\n",self->name);
					psimulinfo->test_step = 1;
				}
			break;
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				if(AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON == psimulinfo->auto_leakage_c_test_info.end_to_evse_pwr_onoff)
				{
					SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : AUTO_LEAKAGE_C_TEST _ EVSE PWR ON\r\n",self->name);
					psimulinfo->test_step = 1;
				}
			break;
			case SIMUL_AUTO_OPTION_TEST :
				if(AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON == psimulinfo->auto_option_test_info.end_to_evse_pwr_onoff)
				{
					SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : AUTO_OPTION_TEST _ EVSE PWR ON\r\n",self->name);
					psimulinfo->test_step = 1;
				}
			break;
			default :
				//TODO :ERROR_CODE
			break;
		}

		switch(psimulinfo->test_step)
		{
			case 0 :
					psimulinfo->test_step = 1;
					EGTN_APP_AESIMUL_set_evse_input_ctl(EGTN_OFF);
			break;
			case 1 :
					psimulinfo->test_step = 2;
					EGTN_APP_AESIMUL_set_delay_ctl(OUTCTL_DELAY_1000MSEC);
			break;
			break;
		}
	}

	if(2 == psimulinfo->test_step)//evse pwroff -> debug message or cp voltage is not
	{
		is_test_result = 1;
	}
	if(1 == is_test_result)
	{
		switch(psimulinfo->simul_current_test)
		{
			case SIMUL_AUTO_PWR_IN_TEST :
				SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : go to test_end\r\n",self->name);
				psimulinfo->auto_pwr_in_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_PWR_IN_TEST_END,NULL);
			break;
			case SIMUL_AUTO_BASIC_TEST :
				SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : go to test_end\r\n",self->name);
				psimulinfo->auto_basic_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_BASIC_TEST_END,NULL);
			break;
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : go to test_end\r\n",self->name);
				psimulinfo->auto_leakage_c_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_LEAKAGE_C_TEST_END,NULL);
			break;
			case SIMUL_AUTO_OPTION_TEST :
				SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : go to test_end\r\n",self->name);
				psimulinfo->auto_option_test_info.current_quantity++;
				SM_InternalEvent(ST_AUTO_OPTION_TEST_END,NULL);
			break;
			default :
				SM_PRINTF("%s ST_Auto_test_evse_pwroff_isfinished : NOT. go to fault\r\n",self->name);
				SM_InternalEvent(ST_AUTO_TEST_FAULT,NULL);
			break;
		}
	}
}
EXIT_DEFINE(Auto_test_evse_pwroff_isfinished)
{
	SM_PRINTF("%s EX_Auto_test_evse_pwroff_isfinished\r\n",self->name);

}
STATE_DEFINE(Auto_pwr_in_test_start,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Auto_pwr_in_test_start\r\n",self->name);

	//check start...
	psimulinfo->test_step = 0;
	psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_X;

	if(1)//pwr in test start is ok
	{
		ac_evse_simulator.auto_pwr_in_test_info.current_quantity = 0;
		SM_PRINTF("%s ST_Auto_pwr_in_test_start : go to booting\r\n",self->name);
		SM_InternalEvent(ST_AUTO_TEST_BOOTING,NULL);
	}
}
GUARD_DEFINE(Auto_pwr_in_test_start,NoEventData)
{
	int ret_value = 1;

	SM_PRINTF("%s GD_Auto_pwr_in_test_start\r\n",self->name);

	if(0 == ret_value)
	{
		SM_PRINTF("%s GD_Auto_pwr_in_test_start : false\r\n",self->name);
	}
	else
	{
		SM_PRINTF("%s GD_Auto_pwr_in_test_start : true\r\n",self->name);
	}

	return ret_value;
}
STATE_DEFINE(Auto_pwr_in_test_end,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;

	SM_PRINTF("%s ST_Auto_pwr_in_test_end\r\n",self->name);

	//check end...
	psimulinfo->test_step = 0;
	psimulinfo->auto_pwr_in_test_info.action_order = PWR_IN_TEST_RESULT_PASS;//TODO : 98value
	psimulinfo->simul_current_stat = SIMUL_STAT_FINISH;

	EGTN_LIB_USERDELAY_start(&gDelay_auto_test_finish_time, DELAY_RENEW_OFF);

	if(EGTN_LIB_USERDELAY_isfired(&gDelay_auto_test_finish_time))
	{
		EGTN_LIB_USERDELAY_stop(&gDelay_auto_test_finish_time);
		is_test_result = 1;
	}

	if(1 == is_test_result)//pwr in test end is ok
	{
		EGTN_APP_AESIMUL_set_evse_modeset_ctl(SIMUL_EVSE_MODESET_STANDBY);
		SM_PRINTF("%s ST_Auto_pwr_in_test_end : go to auto Handler\r\n",self->name);
		SM_InternalEvent(ST_AUTO_HANDLER,NULL);
	}
}
STATE_DEFINE(Auto_basic_test_start,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Auto_basic_test_start\r\n",self->name);

	//check start...
	psimulinfo->test_step = 0;
	psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_X;

	if(1)//basic test start is ok
	{
		ac_evse_simulator.auto_basic_test_info.current_quantity = 0;
		SM_PRINTF("%s ST_Auto_basic_test_start : go to booting\r\n",self->name);
		SM_InternalEvent(ST_AUTO_TEST_BOOTING,NULL);
	}
}
GUARD_DEFINE(Auto_basic_test_start,NoEventData)
{
	int ret_value = 1;

	SM_PRINTF("%s GD_Auto_basic_test_start\r\n",self->name);

	if(0 == ret_value)
	{
		SM_PRINTF("%s GD_Auto_basic_test_start : false\r\n",self->name);
	}
	else
	{
		SM_PRINTF("%s GD_Auto_basic_test_start : true\r\n",self->name);
	}

	return ret_value;
}
STATE_DEFINE(Auto_basic_test_end,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;

	SM_PRINTF("%s ST_Auto_basic_test_end\r\n",self->name);

	//check end...
	psimulinfo->test_step = 0;
	psimulinfo->auto_basic_test_info.action_order = BASIC_TEST_RESULT_PASS;//TODO : 98value
	psimulinfo->simul_current_stat = SIMUL_STAT_FINISH;

	EGTN_LIB_USERDELAY_start(&gDelay_auto_test_finish_time, DELAY_RENEW_OFF);

	if(EGTN_LIB_USERDELAY_isfired(&gDelay_auto_test_finish_time))
	{
		EGTN_LIB_USERDELAY_stop(&gDelay_auto_test_finish_time);
		is_test_result = 1;
	}

	if(1 == is_test_result)//pwr in test end is ok
	{
		EGTN_APP_AESIMUL_set_evse_modeset_ctl(SIMUL_EVSE_MODESET_STANDBY);
		SM_PRINTF("%s ST_Auto_basic_test_end : go to auto Handler\r\n",self->name);
		SM_InternalEvent(ST_AUTO_HANDLER,NULL);
	}
}
STATE_DEFINE(Auto_leakage_c_test_start,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Auto_leakage_c_test_start\r\n",self->name);

	//check start...
	psimulinfo->test_step = 0;
	psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_X;

	if(1)//leakage c test start is ok
	{
		ac_evse_simulator.auto_leakage_c_test_info.current_quantity = 0;
		SM_PRINTF("%s ST_Auto_leakage_c_test_start : go to booting\r\n",self->name);
		SM_InternalEvent(ST_AUTO_TEST_BOOTING,NULL);
	}
}
GUARD_DEFINE(Auto_leakage_c_test_start,NoEventData)
{
	int ret_value = 1;

	SM_PRINTF("%s GD_Auto_leakage_c_test_start\r\n",self->name);

	if(0 == ret_value)
	{
		SM_PRINTF("%s GD_Auto_leakage_c_test_start : false\r\n",self->name);
	}
	else
	{
		SM_PRINTF("%s GD_Auto_leakage_c_test_start : true\r\n",self->name);
	}

	return ret_value;
}
STATE_DEFINE(Auto_leakage_c_test_end,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;

	SM_PRINTF("%s ST_Auto_leakage_c_test_end\r\n",self->name);

	//check end...
	psimulinfo->test_step = 0;
	psimulinfo->auto_leakage_c_test_info.action_order = LEAKAGE_C_TEST_RESULT_PASS;//TODO : 98value
	psimulinfo->simul_current_stat = SIMUL_STAT_FINISH;

	EGTN_LIB_USERDELAY_start(&gDelay_auto_test_finish_time, DELAY_RENEW_OFF);

	if(EGTN_LIB_USERDELAY_isfired(&gDelay_auto_test_finish_time))
	{
		EGTN_LIB_USERDELAY_stop(&gDelay_auto_test_finish_time);
		is_test_result = 1;
	}

	if(1 == is_test_result)//pwr in test end is ok
	{
		EGTN_APP_AESIMUL_set_evse_modeset_ctl(SIMUL_EVSE_MODESET_STANDBY);

		SM_PRINTF("%s ST_Auto_leakage_c_test_end : go to auto Handler\r\n",self->name);
		SM_InternalEvent(ST_AUTO_HANDLER,NULL);
	}
}
STATE_DEFINE(Auto_option_test_start,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);

	SM_PRINTF("%s ST_Auto_option_test_start\r\n",self->name);

	//check start...
	psimulinfo->test_step = 0;
	psimulinfo->auto_option_test_info.action_order = OPTION_TEST_X;

	if(1)//option test start is ok
	{
		ac_evse_simulator.auto_option_test_info.current_quantity = 0;
		SM_PRINTF("%s ST_Auto_option_test_start : go to booting\r\n",self->name);
		SM_InternalEvent(ST_AUTO_TEST_BOOTING,NULL);
	}
}
GUARD_DEFINE(Auto_option_test_start,NoEventData)
{
	int ret_value = 1;

	SM_PRINTF("%s GD_Auto_option_test_start\r\n",self->name);

	if(0 == ret_value)
	{
		SM_PRINTF("%s GD_Auto_option_test_start : false\r\n",self->name);
	}
	else
	{
		SM_PRINTF("%s GD_Auto_option_test_start : true\r\n",self->name);
	}

	return ret_value;
}
STATE_DEFINE(Auto_option_test_end,NoEventData)
{
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	uint8_t is_test_result = 0;

	SM_PRINTF("%s ST_Auto_option_test_end\r\n",self->name);

	//check end...
	psimulinfo->test_step = 0;
	psimulinfo->auto_option_test_info.action_order = OPTION_TEST_RESULT_PASS;//TODO : 98value
	psimulinfo->simul_current_stat = SIMUL_STAT_FINISH;

	EGTN_LIB_USERDELAY_start(&gDelay_auto_test_finish_time, DELAY_RENEW_OFF);

	if(EGTN_LIB_USERDELAY_isfired(&gDelay_auto_test_finish_time))
	{
		EGTN_LIB_USERDELAY_stop(&gDelay_auto_test_finish_time);
		is_test_result = 1;
	}

	if(1 == is_test_result)//pwr in test end is ok
	{
		EGTN_APP_AESIMUL_set_evse_modeset_ctl(SIMUL_EVSE_MODESET_STANDBY);

		SM_PRINTF("%s ST_Auto_option_test_end : go to auto Handler\r\n",self->name);
		SM_InternalEvent(ST_AUTO_HANDLER,NULL);
	}
}

EVENT_DEFINE(EGTN_APP_AESIMUL_Handling,NoEventData)
{
	BEGIN_TRANSITION_MAP
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_SIMUL_READY,
		TRANSITION_MAP_ENTRY(ST_FAULT_HANDLER)//<--ST_FAULT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_MODE_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(ST_STANDBY_HANDLER)//<--ST_STANDBY_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_START,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_1_ISFINISHED)//<--ST_STANDBY_SELF_TEST_1,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_1_ISFINISHED)//<--ST_STANDBY_SELF_TEST_1_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_2_ISFINISHED)//<--ST_STANDBY_SELF_TEST_2,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_2_ISFINISHED)//<--ST_STANDBY_SELF_TEST_2_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_3_ISFINISHED)//<--ST_STANDBY_SELF_TEST_3,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_3_ISFINISHED)//<--ST_STANDBY_SELF_TEST_3_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_FAULT,
		TRANSITION_MAP_ENTRY(ST_MANUAL_HANDLER)//<--ST_MANUAL_HANDLER,
		TRANSITION_MAP_ENTRY(ST_AUTO_HANDLER)//<--ST_AUTO_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_FAULT)//<--ST_AUTO_TEST_FAULT,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_BOOTING_ISFINISHED)//<--ST_AUTO_TEST_BOOTING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_BOOTING_ISFINISHED)//<--ST_AUTO_TEST_BOOTING_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_EVSE_CHECK_ISFINISHED)//<--ST_AUTO_TEST_EVSE_CHECK,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_EVSE_CHECK_ISFINISHED)//<--ST_AUTO_TEST_EVSE_CHECK_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_START_CHARGING_ISFINISHED)//<--ST_AUTO_TEST_START_CHARGING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_START_CHARGING_ISFINISHED)//<--ST_AUTO_TEST_START_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_PUSH_EMG_ISFINISHED)//<--ST_AUTO_TEST_PUSH_EMG,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_PUSH_EMG_ISFINISHED)//<--ST_AUTO_TEST_PUSH_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_PULL_EMG_ISFINISHED)//<--ST_AUTO_TEST_PULL_EMG,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_PULL_EMG_ISFINISHED)//<--ST_AUTO_TEST_PULL_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_STOP_CHARGING_ISFINISHED)//<--ST_AUTO_TEST_STOP_CHARGING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_STOP_CHARGING_ISFINISHED)//<--ST_AUTO_TEST_STOP_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED)//<--ST_AUTO_TEST_EVSE_PWROFF,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED)//<--ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_START,
		TRANSITION_MAP_ENTRY(ST_AUTO_PWR_IN_TEST_END)//<--ST_AUTO_PWR_IN_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_START,
		TRANSITION_MAP_ENTRY(ST_AUTO_BASIC_TEST_END)//<--ST_AUTO_BASIC_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_START,
		TRANSITION_MAP_ENTRY(ST_AUTO_LEAKAGE_C_TEST_END)//<--ST_AUTO_LEAKAGE_C_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_START,
		TRANSITION_MAP_ENTRY(ST_AUTO_OPTION_TEST_END)//<--ST_AUTO_OPTION_TEST_END,
	END_TRANSITION_MAP(sAC_EVSE_SIMUL_INFO,pEventData)
}
EVENT_DEFINE(EGTN_APP_AESIMUL_Set_Simulator,sSIMUL_HANDLE_INFO)
{
	BEGIN_TRANSITION_MAP
		TRANSITION_MAP_ENTRY(ST_MODE_SELECT_HANDLER)//<--ST_SIMUL_READY,
		TRANSITION_MAP_ENTRY(ST_MODE_SELECT_HANDLER)//<--ST_FAULT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_MODE_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(ST_MODE_SELECT_HANDLER)//<--ST_STANDBY_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_1,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_1_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_2,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_2_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_3,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_3_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_FAULT,
		TRANSITION_MAP_ENTRY(ST_MODE_SELECT_HANDLER)//<--ST_MANUAL_HANDLER,
		TRANSITION_MAP_ENTRY(ST_MODE_SELECT_HANDLER)//<--ST_AUTO_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_FAULT,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_BOOTING,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_BOOTING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_CHECK,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_CHECK_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_START_CHARGING,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_START_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PUSH_EMG,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PUSH_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PULL_EMG,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PULL_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_STOP_CHARGING,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_STOP_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_PWROFF,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_END,
	END_TRANSITION_MAP(sAC_EVSE_SIMUL_INFO,pEventData)
}
EVENT_DEFINE(EGTN_APP_AESIMUL_Start_Test,sSIMUL_HANDLE_INFO)
{
	BEGIN_TRANSITION_MAP
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_SIMUL_READY,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_FAULT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_MODE_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(ST_STANDBY_TEST_SELECT_HANDLER)//<--ST_STANDBY_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_1,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_1_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_2,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_2_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_3,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_3_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_FAULT,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_MANUAL_HANDLER,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_SELECT_HANDLER)//<--ST_AUTO_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_FAULT,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_BOOTING,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_BOOTING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_CHECK,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_CHECK_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_START_CHARGING,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_START_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PUSH_EMG,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PUSH_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PULL_EMG,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PULL_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_STOP_CHARGING,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_STOP_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_PWROFF,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_END,
	END_TRANSITION_MAP(sAC_EVSE_SIMUL_INFO,pEventData)
}
EVENT_DEFINE(EGTN_APP_AESIMUL_Pause_Test,sSIMUL_HANDLE_INFO)
{
#if 0
	BEGIN_TRANSITION_MAP
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_SIMUL_READY,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_FAULT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_MODE_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_START,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_1)//<--ST_STANDBY_SELF_TEST_1,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_1_ISFINISHED)//<--ST_STANDBY_SELF_TEST_1_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_2)//<--ST_STANDBY_SELF_TEST_2,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_2_ISFINISHED)//<--ST_STANDBY_SELF_TEST_2_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_3)//<--ST_STANDBY_SELF_TEST_3,
		TRANSITION_MAP_ENTRY(ST_STANDBY_SELF_TEST_3_ISFINISHED)//<--ST_STANDBY_SELF_TEST_3_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_FAULT,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_MANUAL_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_FAULT,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_BOOTING)//<--ST_AUTO_TEST_BOOTING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_BOOTING_ISFINISHED)//<--ST_AUTO_TEST_BOOTING_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_EVSE_CHECK)//<--ST_AUTO_TEST_EVSE_CHECK,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_EVSE_CHECK_ISFINISHED)//<--ST_AUTO_TEST_EVSE_CHECK_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_START_CHARGING)//<--ST_AUTO_TEST_START_CHARGING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_START_CHARGING_ISFINISHED)//<--ST_AUTO_TEST_START_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_ACTIVE_LEAKAGE)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_PUSH_EMG)//<--ST_AUTO_TEST_PUSH_EMG,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_PUSH_EMG_ISFINISHED)//<--ST_AUTO_TEST_PUSH_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_PULL_EMG)//<--ST_AUTO_TEST_PULL_EMG,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_PULL_EMG_ISFINISHED)//<--ST_AUTO_TEST_PULL_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_STOP_CHARGING)//<--ST_AUTO_TEST_STOP_CHARGING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_STOP_CHARGING_ISFINISHED)//<--ST_AUTO_TEST_STOP_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_EVSE_PWROFF)//<--ST_AUTO_TEST_EVSE_PWROFF,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED)//<--ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_END,
	END_TRANSITION_MAP(sAC_EVSE_SIMUL_INFO,pEventData)
#else
	sAC_EVSE_SIMUL_INFO* psimulinfo = SM_GetInstance(sAC_EVSE_SIMUL_INFO);
	psimulinfo->simul_current_stat = pEventData->stat;

    if (pEventData)
    {
        SM_XFree(pEventData);
    }
#endif
}
EVENT_DEFINE(EGTN_APP_AESIMUL_Cancel_Test,NoEventData)
{
	BEGIN_TRANSITION_MAP
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_SIMUL_READY,
		TRANSITION_MAP_ENTRY(ST_FAULT_HANDLER)//<--ST_FAULT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_MODE_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_1,
		TRANSITION_MAP_ENTRY(ST_STANDBY_TEST_CANCEL)//<--ST_STANDBY_SELF_TEST_1_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_2,
		TRANSITION_MAP_ENTRY(ST_STANDBY_TEST_CANCEL)//<--ST_STANDBY_SELF_TEST_2_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_3,
		TRANSITION_MAP_ENTRY(ST_STANDBY_TEST_CANCEL)//<--ST_STANDBY_SELF_TEST_3_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_SELF_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_STANDBY_TEST_FAULT,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_MANUAL_HANDLER,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_HANDLER,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_SELECT_HANDLER,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_CANCEL,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_FAULT,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_BOOTING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_BOOTING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_CHECK,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_EVSE_CHECK_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_START_CHARGING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_START_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PUSH_EMG,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_PUSH_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_PULL_EMG,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_PULL_EMG_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_STOP_CHARGING,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_STOP_CHARGING_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_TEST_EVSE_PWROFF,
		TRANSITION_MAP_ENTRY(ST_AUTO_TEST_CANCEL)//<--ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_PWR_IN_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_BASIC_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_LEAKAGE_C_TEST_END,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_START,
		TRANSITION_MAP_ENTRY(EVENT_IGNORED)//<--ST_AUTO_OPTION_TEST_END,
	END_TRANSITION_MAP(sAC_EVSE_SIMUL_INFO,pEventData)
}

void EGTN_APP_AESIMUL_set_new_mode(eSIMUL_MODE mode)
{
	ac_evse_simulator.simul_new_mode = mode;
}
eSIMUL_MODE EGTN_APP_AESIMUL_get_mode()
{
	return ac_evse_simulator.simul_current_mode;
}
void EGTN_APP_AESIMUL_set_new_test(eSIMUL_TEST test)
{
	ac_evse_simulator.simul_new_test = test;
}
eSIMUL_TEST EGTN_APP_AESIMUL_get_test()
{
	return ac_evse_simulator.simul_current_test;
}
void EGTN_APP_AESIMUL_set_new_stat(eSIMUL_STAT stat)
{
	ac_evse_simulator.simul_current_stat = stat;
}
eSIMUL_STAT EGTN_APP_AESIMUL_get_stat()
{
	return ac_evse_simulator.simul_current_stat;
}

uint8_t EGTN_APP_AESIMUL_get_simul_stat()
{
	uint8_t ret_value = 0;

	eSIMUL_STAT temp_simul_stat = EGTN_APP_AESIMUL_get_stat();

	if(SIMUL_STAT_STANDBY == temp_simul_stat)
	{
		ret_value = 0;
	}
	else if(SIMUL_STAT_ALIVE == temp_simul_stat)
	{
		ret_value = 1;
	}
	else if(SIMUL_STAT_PAUSE == temp_simul_stat)
	{
		ret_value = 2;
	}
	else if((SIMUL_STAT_FINISH == temp_simul_stat) || (SIMUL_STAT_FORCE_FINISH == temp_simul_stat))
	{
		ret_value = 3;
	}
	else if(SIMUL_STAT_TOTAL_FINISH == temp_simul_stat)
	{
		ret_value = 4;
	}
	else
	{
		ret_value = 99;
	}

	return ret_value;
}

uint32_t EGTN_APP_AESIMUL_get_simul_fault_code()
{
	return ac_evse_simulator.fault_code;
}

void EGTN_APP_AESIMUL_set_cp_stat(eSIMUL_CP_STAT stat)
{
	switch(stat)
	{
		case SIMUL_CP_STAT_A :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W3_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W4_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W5_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_2_OFF);
		break;
		case SIMUL_CP_STAT_B_BASIC :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W3_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W4_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W5_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_2_OFF);
		break;
		case SIMUL_CP_STAT_B_HIGH :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_2_OFF);
		break;
		case SIMUL_CP_STAT_B_LOW :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W4_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W5_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_2_OFF);
		break;
		case SIMUL_CP_STAT_C_BASIC :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W3_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W4_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W5_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_2_ON);
		break;
		case SIMUL_CP_STAT_C_HIGH :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_2_ON);
		break;
		case SIMUL_CP_STAT_C_LOW :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W4_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W5_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_2_ON);
		break;
		case SIMUL_CP_STAT_D_BASIC :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W3_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W4_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W5_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W2_2_OFF);
		break;
		case SIMUL_CP_STAT_D_HIGH :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_2_OFF);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W2_2_OFF);
		break;
		case SIMUL_CP_STAT_D_LOW :
			EGTN_APP_SYS_outctl_write(RL_SH_OFF);
			EGTN_APP_SYS_outctl_write(RL_W7_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W3_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W4_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W4_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W5_1_OFF);
			EGTN_APP_SYS_outctl_write(RL_W5_2_ON);
			EGTN_APP_SYS_outctl_write(RL_W6_OFF);
			EGTN_APP_SYS_outctl_write(RL_W1_ON);
			EGTN_APP_SYS_outctl_write(RL_W9_OFF);
			EGTN_APP_SYS_outctl_write(RL_W2_1_ON);
			EGTN_APP_SYS_outctl_write(RL_W2_2_OFF);
		break;
		default :

		break;
	}
}
void EGTN_APP_AESIMUL_set_sh_ctl(uint8_t onoff)
{
	if(1 == onoff)
	{
		EGTN_APP_SYS_outctl_write(RL_SH_ON);
	}
	else
	{
		EGTN_APP_SYS_outctl_write(RL_SH_OFF);
	}
}

void EGTN_APP_AESIMUL_set_pe_ctl(uint8_t onoff)
{
	if(1 == onoff)
	{
		EGTN_APP_SYS_outctl_write(RL_W7_ON);
	}
	else
	{
		EGTN_APP_SYS_outctl_write(RL_W7_OFF);
	}
}

void EGTN_APP_AESIMUL_set_cp_diode_ctl(uint8_t onoff)
{
	if(1 == onoff)
	{
		EGTN_APP_SYS_outctl_write(RL_W9_ON);
	}
	else
	{
		EGTN_APP_SYS_outctl_write(RL_W9_OFF);
	}
}

void EGTN_APP_AESIMUL_set_cp_hsts_ctl(eSIMUL_CP_HSTS_DET det)
{
	switch(det)
	{
		case SIMUL_CP_HSTS_R1300 :
			EGTN_APP_SYS_outctl_write(RL_W8_OFF);
		break;
		case SIMUL_CP_HSTS_R270 :
			EGTN_APP_SYS_outctl_write(RL_W8_ON);
		break;
		default :
			EGTN_APP_SYS_outctl_write(RL_W8_OFF);
		break;
	}
}

void EGTN_APP_AESIMUL_set_cable_type(eSIMUL_CABLE_TYPE_DET det)
{
	switch(det)
	{
		case SIMUL_CABLE_TYPE_A_B :
			EGTN_APP_SYS_outctl_write(RL_CC_ON);
		break;
		case SIMUL_CABLE_TYPE_C :
			EGTN_APP_SYS_outctl_write(RL_CC_OFF);
		break;
		default :
			EGTN_APP_SYS_outctl_write(RL_CC_OFF);
		break;
	}
}

void EGTN_APP_AESIMUL_set_pp_ctl(uint8_t onoff)
{
	if(1 == onoff)
	{
		EGTN_APP_SYS_outctl_write(RL_PP_ON);
	}
	else
	{
		EGTN_APP_SYS_outctl_write(RL_PP_OFF);
	}
}

void EGTN_APP_AESIMUL_set_leakage_ctl(eSIMUL_LEAKAGE_CTL ctl)
{
	int i = 0;

	switch(ctl)
	{
		case SIMUL_LEAKAGE_CTL_DISABLE :
			EGTN_APP_SYS_outctl_write(RL_AL1_OFF);
		break;
		case SIMUL_LEAKAGE_CTL_0P3SEC :
			EGTN_APP_SYS_outctl_write(RL_AL1_ON);
			EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_300MSEC);
			EGTN_APP_SYS_outctl_write(RL_AL1_OFF);
		break;
		case SIMUL_LEAKAGE_CTL_0P5SEC :
			EGTN_APP_SYS_outctl_write(RL_AL1_ON);
			EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_500MSEC);
			EGTN_APP_SYS_outctl_write(RL_AL1_OFF);
		break;
		case SIMUL_LEAKAGE_CTL_0P7SEC :
			EGTN_APP_SYS_outctl_write(RL_AL1_ON);
			EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_200MSEC);
			EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_500MSEC);
			EGTN_APP_SYS_outctl_write(RL_AL1_OFF);
		break;
		case SIMUL_LEAKAGE_CTL_1P0SEC :
			EGTN_APP_SYS_outctl_write(RL_AL1_ON);
			EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_1000MSEC);
			EGTN_APP_SYS_outctl_write(RL_AL1_OFF);
		break;
		case SIMUL_LEAKAGE_CTL_AUTO_TEST_SEQ :
#if ((_AC_LEAKAGE_CURRENT_ACTIVE_IS_SKIP_) == 0)
			for(i=0;i<5;i++)
			{
				EGTN_APP_SYS_outctl_write(RL_AL1_ON);
				EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_5000MSEC);
				EGTN_APP_SYS_outctl_write(RL_AL1_OFF);
				EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_500MSEC);
			}
#endif
		break;
		default :

		break;
	}
}
void EGTN_APP_AESIMUL_set_evse_input_ctl(uint8_t onoff)
{
	switch(onoff)
	{
		case EGTN_ON:
			EGTN_APP_SYS_outctl_write(ACIN_MC1_ON);
			EGTN_APP_SYS_outctl_write(ACIN_MC2_OFF);
			EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_200MSEC);
			EGTN_APP_SYS_outctl_write(ACIN_MC1_OFF);
			EGTN_APP_SYS_outctl_write(ACIN_MC2_OFF);

			EGTN_APP_EVSECOMM_logbuf_flush();

		break;
		case EGTN_OFF:
			EGTN_APP_SYS_outctl_write(ACIN_MC1_OFF);
			EGTN_APP_SYS_outctl_write(ACIN_MC2_ON);
			EGTN_APP_SYS_outctl_write(OUTCTL_DELAY_200MSEC);
			EGTN_APP_SYS_outctl_write(ACIN_MC1_OFF);
			EGTN_APP_SYS_outctl_write(ACIN_MC2_OFF);

			EGTN_APP_EVSECOMM_logbuf_flush();
			EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(AC_MODEL_NONE);

		break;
		default :

		break;
	}
}

void EGTN_APP_AESIMUL_set_evse_modeset_ctl(eSIMUL_EVSE_MODESET_CTL ctl)
{
	switch(ctl)
	{
		case SIMUL_EVSE_MODESET_STANDBY:
			EGTN_APP_SYS_outctl_write(SET_MP_OFF);
			EGTN_APP_SYS_outctl_write(SET_METERING_OFF);
		break;
		case SIMUL_EVSE_MODESET_MP:
			EGTN_APP_SYS_outctl_write(SET_MP_ON);
			EGTN_APP_SYS_outctl_write(SET_METERING_OFF);
		break;
		case SIMUL_EVSE_MODESET_METERING:
			EGTN_APP_SYS_outctl_write(SET_MP_OFF);
			EGTN_APP_SYS_outctl_write(SET_METERING_ON);
		break;
		default :

		break;
	}
}

void EGTN_APP_AESIMUL_set_evse_reset_ctl(uint8_t onoff)
{
	switch(onoff)
	{
		case EGTN_ON:
			EGTN_APP_SYS_outctl_write(SET_AC_EVSE_RESET_ON);
		break;
		case EGTN_OFF:
			EGTN_APP_SYS_outctl_write(SET_AC_EVSE_RESET_OFF);
		break;
		default :

		break;
	}
}

void EGTN_APP_AESIMUL_set_delay_ctl(int delay)
{


	EGTN_APP_SYS_outctl_write(delay);
}

uint8_t EGTN_APP_AESIMUL_get_cpif_fault()
{
	uint8_t ret_value = 0;

	//PE open : 0x01
	//TODO : PP Voltage is 4.5V over?
	if(0)
	{
		ret_value |= 0x01;
	}

	//DIODE Short : 0x02
	//TODO : case_W1 only turn on , is -voltage is not -12V?
	if(0)
	{
		ret_value |= 0x02;
	}

	//CP Voltage Error : 0x04
	//TODO : is Err_PWMH,Err_DC,Err_PWML ?
	if(0)
	{
		ret_value |= 0x04;
	}

	return ret_value;
}

uint8_t EGTN_APP_AESIMUL_get_cp_hsts()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RL_W8_CTL_GPIO_Port, RL_W8_CTL_Pin))
	{
		ret_value |= 0x01;
	}

	return ret_value;
}

uint8_t EGTN_APP_AESIMUL_get_cable_type()
{
	uint8_t ret_value = 0;

	if(GPIO_PIN_RESET == HAL_GPIO_ReadPin(RL_CC_CTL_GPIO_Port, RL_CC_CTL_Pin))
	{
		ret_value |= 0x01;
	}

	return ret_value;
}

void EGTN_APP_AESIMUL_get_output_phase_det()
{
#if 0
	if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(AC_INVER_DET_GPIO_Port, AC_INVER_DET_Pin))
			&& ((GPIO_PIN_SET == HAL_GPIO_ReadPin(AC_REVER_DET_GPIO_Port, AC_REVER_DET_Pin))))
	{
		ac_evse_simulator.evse_output_phase_det = SIMUL_AC_PAHSE_INVERSE;
	}
	else if((GPIO_PIN_SET == HAL_GPIO_ReadPin(AC_INVER_DET_GPIO_Port, AC_INVER_DET_Pin))
			&& ((GPIO_PIN_RESET == HAL_GPIO_ReadPin(AC_REVER_DET_GPIO_Port, AC_REVER_DET_Pin))))
	{
		ac_evse_simulator.evse_output_phase_det = SIMUL_AC_PAHSE_REVERSE;
	}
	else
	{
		ac_evse_simulator.evse_output_phase_det = SIMUL_AC_PAHSE_NON_DEFINED;
	}
#else
	if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(AC_INVER_DET_GPIO_Port, AC_INVER_DET_Pin))
			&& ((GPIO_PIN_SET == HAL_GPIO_ReadPin(AC_REVER_DET_GPIO_Port, AC_REVER_DET_Pin))))
	{
		ac_evse_simulator.evse_output_phase_det = SIMUL_AC_PAHSE_INVERSE;
	}
	else if((GPIO_PIN_SET == HAL_GPIO_ReadPin(AC_INVER_DET_GPIO_Port, AC_INVER_DET_Pin))
			&& ((GPIO_PIN_RESET == HAL_GPIO_ReadPin(AC_REVER_DET_GPIO_Port, AC_REVER_DET_Pin))))
	{
		ac_evse_simulator.evse_output_phase_det = SIMUL_AC_PAHSE_REVERSE;
	}
	else if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(AC_INVER_DET_GPIO_Port, AC_INVER_DET_Pin))
			&& ((GPIO_PIN_RESET == HAL_GPIO_ReadPin(AC_REVER_DET_GPIO_Port, AC_REVER_DET_Pin))))
	{
		ac_evse_simulator.evse_output_phase_det = SIMUL_AC_PAHSE_ACTIVE;
	}
	else
	{
		ac_evse_simulator.evse_output_phase_det = SIMUL_AC_PAHSE_NON_DEFINED;
	}
#endif
}

void EGTN_APP_AESIMUL_get_simul_emg_button()
{
	if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(I_EMG_GPIO_Port, I_EMG_Pin)))
	{
		ac_evse_simulator.fault_list[ECODE_SIMUL_EMG].occurred = 1;
	}
	else
	{
		ac_evse_simulator.fault_list[ECODE_SIMUL_EMG].occurred = 0;
	}
}

uint8_t EGTN_APP_AESIMUL_get_setjig_stat()
{
	uint8_t ret_value = 0;

	if((GPIO_PIN_SET == HAL_GPIO_ReadPin(SET_MP_CTL_GPIO_Port, SET_MP_CTL_Pin))
		&& (GPIO_PIN_RESET == HAL_GPIO_ReadPin(SET_METERING_CTL_GPIO_Port, SET_METERING_CTL_Pin)))
	{
		ret_value = 1;
	}
	else if((GPIO_PIN_RESET == HAL_GPIO_ReadPin(SET_MP_CTL_GPIO_Port, SET_MP_CTL_Pin))
		&& (GPIO_PIN_SET == HAL_GPIO_ReadPin(SET_METERING_CTL_GPIO_Port, SET_METERING_CTL_Pin)))
	{
		ret_value = 2;
	}
	else
	{
		ret_value = 0;
	}

	return ret_value;
}

uint8_t EGTN_APP_AESIMUL_get_simul_act()
{
	uint8_t ret_value = 0;

	eSIMUL_MODE temp_simul_mode = ac_evse_simulator.simul_current_mode;
	eSIMUL_TEST temp_simul_test = ac_evse_simulator.simul_current_test;

	if((SIMUL_MODE_INIT == temp_simul_mode) && (SIMUL_TEST_IDLE == temp_simul_test))
	{
		ret_value = 0;
	}
	else if((SIMUL_MODE_STANDBY == temp_simul_mode) && (SIMUL_TEST_IDLE == temp_simul_test))
	{
		ret_value = 1;
	}
	else if((SIMUL_MODE_STANDBY == temp_simul_mode) && (SIMUL_TEST_STANDBY_SELF_TEST == temp_simul_test))
	{
		ret_value = 2;
	}
	else if((SIMUL_MODE_MANUAL == temp_simul_mode) && (SIMUL_TEST_IDLE == temp_simul_test))
	{
		ret_value = 3;
	}
	else if((SIMUL_MODE_AUTO == temp_simul_mode) && (SIMUL_TEST_IDLE == temp_simul_test))
	{
		ret_value = 4;
	}
	else if((SIMUL_MODE_AUTO == temp_simul_mode) && (SIMUL_AUTO_PWR_IN_TEST == temp_simul_test))
	{
		ret_value = 5;
	}
	else if((SIMUL_MODE_AUTO == temp_simul_mode) && (SIMUL_AUTO_BASIC_TEST == temp_simul_test))
	{
		ret_value = 6;
	}
	else if((SIMUL_MODE_AUTO == temp_simul_mode) && (SIMUL_AUTO_LEAKAGE_C_TEST == temp_simul_test))
	{
		ret_value = 7;
	}
	else if((SIMUL_MODE_AUTO == temp_simul_mode) && (SIMUL_AUTO_OPTION_TEST == temp_simul_test))
	{
		ret_value = 8;
	}
	else
	{
		ret_value = 99;
	}

	return ret_value;
}

void EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(eSIMUL_TEST btest, eAUTO_TEST_PARAMETER_EXIT_PWR_DET ctl)
{
	switch(btest)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			ac_evse_simulator.auto_pwr_in_test_info.end_to_evse_pwr_onoff = ctl;
		break;
		case SIMUL_AUTO_BASIC_TEST :
			ac_evse_simulator.auto_basic_test_info.end_to_evse_pwr_onoff = ctl;
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			ac_evse_simulator.auto_leakage_c_test_info.end_to_evse_pwr_onoff = ctl;
		break;
		case SIMUL_AUTO_OPTION_TEST :
			ac_evse_simulator.auto_option_test_info.end_to_evse_pwr_onoff = ctl;
		break;
		default :

		break;
	}
}

void EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(eSIMUL_TEST btest, eAUTO_TEST_PARAMETER_TIMEOUT_DET timeout)
{
	switch(btest)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			ac_evse_simulator.auto_pwr_in_test_info.timeout = timeout;
		break;
		case SIMUL_AUTO_BASIC_TEST :
			ac_evse_simulator.auto_basic_test_info.timeout = timeout;
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			ac_evse_simulator.auto_leakage_c_test_info.timeout = timeout;
		break;
		case SIMUL_AUTO_OPTION_TEST :
			ac_evse_simulator.auto_option_test_info.timeout = timeout;
		break;
		default :

		break;
	}
}

void EGTN_APP_AESIMUL_set_simul_test_parameter_leakage_ctl(eSIMUL_LEAKAGE_CTL ctl)
{
	ac_evse_simulator.auto_leakage_c_test_info.leakage_c_time = ctl;
}

void EGTN_APP_AESIMUL_set_simul_test_action_order(eSIMUL_TEST btest, uint32_t order)
{
	switch(btest)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			if(PWR_IN_TEST_ACTION_ORDER_END > order)
			{
				ac_evse_simulator.auto_pwr_in_test_info.action_order = order;
			}
		break;
		case SIMUL_AUTO_BASIC_TEST :
			if(BASIC_TEST_ACTION_ORDER_END > order)
			{
				ac_evse_simulator.auto_basic_test_info.action_order = order;
			}
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			if(LEAKAGE_C_TEST_ACTION_ORDER_END > order)
			{
				ac_evse_simulator.auto_leakage_c_test_info.action_order = order;
			}
		break;
		case SIMUL_AUTO_OPTION_TEST :
			if(OPTION_TEST_ACTION_ORDER_END > order)
			{
				ac_evse_simulator.auto_option_test_info.action_order = order;
			}
		break;
		default :

		break;
	}
}

uint16_t EGTN_APP_AESIMUL_get_simul_test_parameter(eSIMUL_TEST btest, eAUTO_TEST_PARAMETER_INFO parameter)
{
	uint16_t ret_value = 0;

	if(SIMUL_AUTO_PWR_IN_TEST == btest)
	{
		if(AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL == parameter)
		{
			ret_value = ac_evse_simulator.auto_pwr_in_test_info.end_to_evse_pwr_onoff;
		}
		else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT == parameter)
		{
			ret_value = ac_evse_simulator.auto_pwr_in_test_info.timeout;
		}
	}
	else if(SIMUL_AUTO_BASIC_TEST == btest)
	{
		if(AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL == parameter)
		{
			ret_value = ac_evse_simulator.auto_basic_test_info.end_to_evse_pwr_onoff;
		}
		else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT == parameter)
		{
			ret_value = ac_evse_simulator.auto_basic_test_info.timeout;
		}
	}
	else if(SIMUL_AUTO_LEAKAGE_C_TEST == btest)
	{
		if(AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL == parameter)
		{
			ret_value = ac_evse_simulator.auto_leakage_c_test_info.end_to_evse_pwr_onoff;
		}
		else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT == parameter)
		{
			ret_value = ac_evse_simulator.auto_leakage_c_test_info.timeout;
		}
		else if(AUTO_TEST_PARAMETER_LEAKAGE_CTL == parameter)
		{
			ret_value = ac_evse_simulator.auto_leakage_c_test_info.leakage_c_time;
		}
	}
	else if(SIMUL_AUTO_OPTION_TEST == btest)
	{
		if(AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL == parameter)
		{
			ret_value = ac_evse_simulator.auto_option_test_info.end_to_evse_pwr_onoff;
		}
		else if(AUTO_TEST_PARAMETER_COMMON_TIMEOUT == parameter)
		{
			ret_value = ac_evse_simulator.auto_option_test_info.timeout;
		}
	}

	return ret_value;
}

uint16_t EGTN_APP_AESIMUL_get_simul_test_action_order(eSIMUL_TEST btest)
{
	uint16_t ret_value = 0;

	switch(btest)
	{
		case SIMUL_AUTO_PWR_IN_TEST :
			if(PWR_IN_TEST_ACTION_ORDER_END > ac_evse_simulator.auto_pwr_in_test_info.action_order)
			{
				ret_value = ac_evse_simulator.auto_pwr_in_test_info.action_order;
			}
			else
			{
				ret_value = 0;
			}
		break;
		case SIMUL_AUTO_BASIC_TEST :
			if(BASIC_TEST_ACTION_ORDER_END > ac_evse_simulator.auto_basic_test_info.action_order)
			{
				ret_value = ac_evse_simulator.auto_basic_test_info.action_order;
			}
			else
			{
				ret_value = 0;
			}
		break;
		case SIMUL_AUTO_LEAKAGE_C_TEST :
			if(LEAKAGE_C_TEST_ACTION_ORDER_END > ac_evse_simulator.auto_leakage_c_test_info.action_order)
			{
				ret_value = ac_evse_simulator.auto_leakage_c_test_info.action_order;
			}
			else
			{
				ret_value = 0;
			}
		break;
		case SIMUL_AUTO_OPTION_TEST :
			if(OPTION_TEST_ACTION_ORDER_END > ac_evse_simulator.auto_option_test_info.action_order)
			{
				ret_value = ac_evse_simulator.auto_option_test_info.action_order;
			}
			else
			{
				ret_value = 0;
			}

		break;
		default :
			ret_value = 0;
		break;
	}

	return ret_value;
}

void EGTN_APP_AESIMUL_set_simul_test_quantitys()
{
	if(1 == ac_evse_simulator.auto_total_test_info.availability)
	{
		ac_evse_simulator.test_total_quantity
			= ac_evse_simulator.auto_pwr_in_test_info.total_quantity
				+ ac_evse_simulator.auto_basic_test_info.total_quantity
				+ ac_evse_simulator.auto_leakage_c_test_info.total_quantity
				+ ac_evse_simulator.auto_option_test_info.total_quantity;

		ac_evse_simulator.test_current_quantity
			= ac_evse_simulator.auto_pwr_in_test_info.current_quantity
				+ ac_evse_simulator.auto_basic_test_info.current_quantity
				+ ac_evse_simulator.auto_leakage_c_test_info.current_quantity
				+ ac_evse_simulator.auto_option_test_info.current_quantity;
	}
	else
	{
		switch(ac_evse_simulator.simul_current_test)
		{
			case SIMUL_AUTO_PWR_IN_TEST :
				ac_evse_simulator.test_total_quantity = ac_evse_simulator.auto_pwr_in_test_info.total_quantity;
				ac_evse_simulator.test_current_quantity = ac_evse_simulator.auto_pwr_in_test_info.current_quantity;
			break;
			case SIMUL_AUTO_BASIC_TEST :
				ac_evse_simulator.test_total_quantity = ac_evse_simulator.auto_basic_test_info.total_quantity;
				ac_evse_simulator.test_current_quantity = ac_evse_simulator.auto_basic_test_info.current_quantity;
			break;
			case SIMUL_AUTO_LEAKAGE_C_TEST :
				ac_evse_simulator.test_total_quantity = ac_evse_simulator.auto_leakage_c_test_info.total_quantity;
				ac_evse_simulator.test_current_quantity = ac_evse_simulator.auto_leakage_c_test_info.current_quantity;
			break;
			case SIMUL_AUTO_OPTION_TEST :
				ac_evse_simulator.test_total_quantity = ac_evse_simulator.auto_option_test_info.total_quantity;
				ac_evse_simulator.test_current_quantity = ac_evse_simulator.auto_option_test_info.current_quantity;
			break;
			default :
				ac_evse_simulator.test_total_quantity = 0;
				ac_evse_simulator.test_current_quantity = 0;
			break;
		}
	}
}

void EGTN_APP_AESIMUL_set_fault_code_loop()
{
	static int tick = 0;
	static int d = 0;

	uint8_t goto_loop = 0;
	uint8_t is_fault_occurred = 0;
	int i = 0;

	if(tick >= 4)
	{
		tick = 0;
		goto_loop = 1;
	}
	else
	{
		tick++;
	}

	if(1 == goto_loop)
	{
		for(i=0;i<MAX_ECODE;i++)
		{
			if(1 == ac_evse_simulator.fault_list[i].occurred)
			{
				is_fault_occurred = 1;
			}
		}

		if((i == MAX_ECODE) && (0 == is_fault_occurred))
		{
			d = 0;
			if(0 != ac_evse_simulator.fault_code)
			{
				ac_evse_simulator.fault_code = 0;
				printf("fault_code clear! \r\n");
			}
		}

		if(1 == is_fault_occurred)
		{
			while(d < MAX_ECODE)
			{
				if(1 == ac_evse_simulator.fault_list[d].occurred)
				{
					ac_evse_simulator.fault_code = ac_evse_simulator.fault_list[d].code;
					printf("fault_code set : %d \r\n",ac_evse_simulator.fault_code);
					d++;
					break;
				}
				else
				{
					d++;
				}
			}

			if(d >= MAX_ECODE)
			{
				d = 0;
			}
		}
	}
}

uint8_t EGTN_APP_AESIMUL_get_simul_test_total_quantity()
{
	return ac_evse_simulator.test_total_quantity;
}
uint8_t EGTN_APP_AESIMUL_get_simul_test_current_quantity()
{
	return ac_evse_simulator.test_current_quantity;
}

void EGTN_APP_AESIMUL_auto_test_start(eSIMUL_TEST test)
{
	EGTN_APP_AESIMUL_set_new_test(test);
	if(SIMUL_STAT_PAUSE == EGTN_APP_AESIMUL_get_stat())
	{
		if(SIMUL_TEST_IDLE != EGTN_APP_AESIMUL_get_test())
		{
			EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_ALIVE);
		}
	}
}

void EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(eAC_EVSE_MODEL_LIST model)
{
	switch(model)
	{
		case AC_MODEL_NONE :
			memset(ac_evse_connected.evse_model,'\0',15);
			sprintf(ac_evse_connected.evse_model,"%s","EGSW1XXXXX");
		break;
		case AC_MODEL_EGSW100701 :
			memset(ac_evse_connected.evse_model,'\0',15);
			sprintf(ac_evse_connected.evse_model,"%s","EGSW100701");
		break;
		case AC_MODEL_EGSW101101 :
			memset(ac_evse_connected.evse_model,'\0',15);
			sprintf(ac_evse_connected.evse_model,"%s","EGSW101101");
		break;
		case AC_MODEL_EGSW100702 :
			memset(ac_evse_connected.evse_model,'\0',15);
			sprintf(ac_evse_connected.evse_model,"%s","EGSW100702");
		break;
		case AC_MODEL_EGSW101102 :
			memset(ac_evse_connected.evse_model,'\0',15);
			sprintf(ac_evse_connected.evse_model,"%s","EGSW101102");
		break;
		case AC_MODEL_EGSW100703 :
			memset(ac_evse_connected.evse_model,'\0',15);
			sprintf(ac_evse_connected.evse_model,"%s","EGSW100703");
		break;
		case AC_MODEL_EGSW101103 :
			memset(ac_evse_connected.evse_model,'\0',15);
			sprintf(ac_evse_connected.evse_model,"%s","EGSW101103");
		break;
		default :

		break;
	}
}

char* EGTN_APP_AESIMUL_get_ac_evse_connected_evse_model()
{
	return ac_evse_connected.evse_model;
}

uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_out_voltage()
{
	return ac_evse_connected.out_voltage;
}
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_out_current()
{
	return ac_evse_connected.out_current;
}
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_internal_temp()
{
	return ac_evse_connected.internal_temp;
}
uint32_t EGTN_APP_AESIMUL_get_ac_evse_connected_active_energy()
{
	return ac_evse_connected.active_energy;
}
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_cp_state()
{
	return ac_evse_connected.cp_state;
}
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_max_current()
{
	return ac_evse_connected.max_current;
}
uint8_t EGTN_APP_AESIMUL_get_ac_evse_connected_alarm_fault1()
{
	return ac_evse_connected.alarm_fault1;
}
uint8_t EGTN_APP_AESIMUL_get_ac_evse_connected_alarm_fault2()
{
	return ac_evse_connected.alarm_fault2;
}


void EGTN_APP_AESIMUL_auto_total_test_start()
{
	if(0 == ac_evse_simulator.auto_total_test_info.availability)
	{
		ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_START;
	}
	else
	{
		if(SIMUL_STAT_PAUSE == EGTN_APP_AESIMUL_get_stat())
		{
			if(SIMUL_TEST_IDLE != EGTN_APP_AESIMUL_get_test())
			{
				EGTN_APP_AESIMUL_set_new_stat(SIMUL_STAT_ALIVE);
			}
		}
	}
}

void EGTN_APP_AESIMUL_auto_total_test_stop()
{
	ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_IDLE;
}

uint8_t EGTN_APP_AESIMUL_is_auto_total_test_available()
{
	return ac_evse_simulator.auto_total_test_info.availability;
}

void app_simul_auto_total_test_process()	//TODO : total test logic
{
	switch(ac_evse_simulator.auto_total_test_info.current_test)
	{
		case AUTO_TOTAL_SEQ_IDLE :
			ac_evse_simulator.auto_total_test_info.availability = 0;
		break;
		case AUTO_TOTAL_SEQ_START :
			if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
					&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
			{
				ac_evse_simulator.auto_total_test_info.availability = 1;
				ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_PWR_IN_TEST;
			}
		break;
		case AUTO_TOTAL_SEQ_PWR_IN_TEST :
			if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
					&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
			{
				EGTN_APP_AESIMUL_auto_test_start(SIMUL_AUTO_PWR_IN_TEST);
				ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_PWR_IN_TEST_RESULT;
			}
		break;
		case AUTO_TOTAL_SEQ_PWR_IN_TEST_RESULT :
			if(PWR_IN_TEST_RESULT_PASS == ac_evse_simulator.auto_pwr_in_test_info.action_order)
			{
				if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
						&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
				{
					ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_BASIC_TEST;
				}
			}
			else if(PWR_IN_TEST_RESULT_FAIL == ac_evse_simulator.auto_pwr_in_test_info.action_order)
			{

			}
		break;
		case AUTO_TOTAL_SEQ_BASIC_TEST :
			if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
					&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
			{
				EGTN_APP_AESIMUL_auto_test_start(SIMUL_AUTO_BASIC_TEST);
				ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_BASIC_TEST_RESULT;
			}

		break;
		case AUTO_TOTAL_SEQ_BASIC_TEST_RESULT :
			if(BASIC_TEST_RESULT_PASS == ac_evse_simulator.auto_basic_test_info.action_order)
			{
				if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
						&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
				{
					ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_LEAKAGE_C_TEST;
				}
			}
			else if(BASIC_TEST_RESULT_FAIL == ac_evse_simulator.auto_basic_test_info.action_order)
			{

			}
		break;
		case AUTO_TOTAL_SEQ_LEAKAGE_C_TEST :
			if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
					&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
			{
				EGTN_APP_AESIMUL_auto_test_start(SIMUL_AUTO_LEAKAGE_C_TEST);
				ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_LEAKAGE_C_TEST_RESULT;
			}
		break;
		case AUTO_TOTAL_SEQ_LEAKAGE_C_TEST_RESULT :
			if(LEAKAGE_C_TEST_RESULT_PASS == ac_evse_simulator.auto_leakage_c_test_info.action_order)
			{
				if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
						&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
				{
					ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_OPTION_TEST;
				}
			}
			else if(LEAKAGE_C_TEST_RESULT_FAIL == ac_evse_simulator.auto_leakage_c_test_info.action_order)
			{

			}
		break;
		case AUTO_TOTAL_SEQ_OPTION_TEST :
			if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
					&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
			{
				EGTN_APP_AESIMUL_auto_test_start(SIMUL_AUTO_OPTION_TEST);
				ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_OPTION_TEST_RESULT;
			}
		break;
		case AUTO_TOTAL_SEQ_OPTION_TEST_RESULT :
			if(OPTION_TEST_RESULT_PASS == ac_evse_simulator.auto_option_test_info.action_order)
			{
				if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
						&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
				{
					ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_FINISH;
					EGTN_LIB_USERDELAY_start(&gDelay_auto_total_test_finish_delay_time, DELAY_RENEW_OFF);
				}
			}
			else if(OPTION_TEST_RESULT_FAIL == ac_evse_simulator.auto_option_test_info.action_order)
			{

			}
		break;
		case AUTO_TOTAL_SEQ_FINISH :

			ac_evse_simulator.simul_current_stat = SIMUL_STAT_TOTAL_FINISH;

			if(EGTN_LIB_USERDELAY_isfired(&gDelay_auto_total_test_finish_delay_time))
			{
				EGTN_LIB_USERDELAY_stop(&gDelay_auto_total_test_finish_delay_time);
				ac_evse_simulator.simul_current_stat = SIMUL_STAT_STANDBY;
				ac_evse_simulator.auto_pwr_in_test_info.current_quantity = 0;
				ac_evse_simulator.auto_basic_test_info.current_quantity = 0;
				ac_evse_simulator.auto_leakage_c_test_info.current_quantity = 0;
				ac_evse_simulator.auto_option_test_info.current_quantity = 0;
			}

			if((SIMUL_STAT_STANDBY == ac_evse_simulator.simul_current_stat)
					&& (SIMUL_TEST_IDLE == ac_evse_simulator.simul_current_test))
			{
				ac_evse_simulator.auto_total_test_info.new_test = AUTO_TOTAL_SEQ_IDLE;

			}
		break;
		case AUTO_TOTAL_SEQ_FORCE_FINISH :

		break;
		default :

		break;
	}

	if(ac_evse_simulator.auto_total_test_info.current_test != ac_evse_simulator.auto_total_test_info.new_test)
	{
		ac_evse_simulator.auto_total_test_info.current_test = ac_evse_simulator.auto_total_test_info.new_test;

		printf("auto_total_test : current seq : %d\r\n",ac_evse_simulator.auto_total_test_info.current_test);
	}

}

void EGTN_APP_AESIMUL_set_default_standby()
{
	EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_A);
	EGTN_APP_AESIMUL_set_sh_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_pe_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_cp_diode_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_cp_hsts_ctl(SIMUL_CP_HSTS_R1300);
	EGTN_APP_AESIMUL_set_cable_type(SIMUL_CABLE_TYPE_C);
	EGTN_APP_AESIMUL_set_pp_ctl(EGTN_ON);
	EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_DISABLE);
	EGTN_APP_AESIMUL_set_evse_modeset_ctl(SIMUL_EVSE_MODESET_STANDBY);
	EGTN_APP_AESIMUL_set_evse_input_ctl(EGTN_OFF);
}

void EGTN_APP_AESIMUL_set_default_manual()
{
	EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_A);
	EGTN_APP_AESIMUL_set_sh_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_pe_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_cp_diode_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_cp_hsts_ctl(SIMUL_CP_HSTS_R1300);
	EGTN_APP_AESIMUL_set_cable_type(SIMUL_CABLE_TYPE_C);
	EGTN_APP_AESIMUL_set_pp_ctl(EGTN_ON);
	EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_DISABLE);
	EGTN_APP_AESIMUL_set_evse_modeset_ctl(SIMUL_EVSE_MODESET_MP);
	EGTN_APP_AESIMUL_set_evse_input_ctl(EGTN_OFF);
}

void EGTN_APP_AESIMUL_set_default_auto()
{
	EGTN_APP_AESIMUL_set_cp_stat(SIMUL_CP_STAT_A);
	EGTN_APP_AESIMUL_set_sh_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_pe_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_cp_diode_ctl(EGTN_OFF);
	EGTN_APP_AESIMUL_set_cp_hsts_ctl(SIMUL_CP_HSTS_R1300);
	EGTN_APP_AESIMUL_set_cable_type(SIMUL_CABLE_TYPE_C);
	EGTN_APP_AESIMUL_set_pp_ctl(EGTN_ON);
	EGTN_APP_AESIMUL_set_leakage_ctl(SIMUL_LEAKAGE_CTL_DISABLE);
}

void EGTN_APP_AESIMUL_startup()
{
	int i = 0;
	sSIMUL_HANDLE_INFO* pmode;

	memset(&ac_evse_simulator.version,'\0',8);
	ac_evse_simulator.acin_voltage = 0;
	ac_evse_simulator.acin_current = 0;
	ac_evse_simulator.internal_temp = 0;
	ac_evse_simulator.ctl_1 = 0;
	ac_evse_simulator.ctl_2 = 0;
	ac_evse_simulator.ctl_3 = 0;
	ac_evse_simulator.ctl_4 = 0;
	ac_evse_simulator.ctl_5 = 0;
	ac_evse_simulator.ctl_6 = 0;
	ac_evse_simulator.ctl_7 = 0;
	ac_evse_simulator.ctl_8 = 0;
	ac_evse_simulator.ctl_alarm1 = 0;
	ac_evse_simulator.ctl_alarm2 = 0;
	ac_evse_simulator.ctl_alarm3 = 0;
	ac_evse_simulator.ctl_alarm4 = 0;
	ac_evse_simulator.ctl_alarm5 = 0;
	ac_evse_simulator.ctl_alarm6 = 0;
	ac_evse_simulator.ctl_alarm7 = 0;
	ac_evse_simulator.ctl_alarm8 = 0;
	ac_evse_simulator.cp_h_voltage = 0;
	ac_evse_simulator.cp_l_voltage = 0;
	ac_evse_simulator.cp_pwm_duty = 0;
	ac_evse_simulator.cp_state = SIMUL_CP_NON_DEFINED;
	ac_evse_simulator.cp_fault_stat = 0;
	ac_evse_simulator.cp_hsts_stat = 0;
	ac_evse_simulator.pp_voltage = 0;
	ac_evse_simulator.charging_gun_type = 0;
	ac_evse_simulator.evse_mode_set_stat = 0;
	ac_evse_simulator.evse_output_phase_det = SIMUL_AC_PAHSE_NON_DEFINED;

	ac_evse_simulator.auto_pwr_in_test_info.total_quantity = (_AUTO_PWR_IN_TEST_TOTAL_QUANTITY_);
	ac_evse_simulator.auto_basic_test_info.total_quantity = (_AUTO_BASIC_TEST_TOTAL_QUANTITY_);
	ac_evse_simulator.auto_leakage_c_test_info.total_quantity = (_AUTO_LEAKAGE_C_TEST_TOTAL_QUANTITY_);
	ac_evse_simulator.auto_option_test_info.total_quantity = (_AUTO_OPTION_TEST_TOTAL_QUANTITY_);

	ac_evse_simulator.simul_current_mode = SIMUL_MODE_STANDBY;
	ac_evse_simulator.simul_new_mode = SIMUL_MODE_STANDBY;

	ac_evse_simulator.simul_current_test = SIMUL_TEST_IDLE;
	ac_evse_simulator.simul_new_test = SIMUL_TEST_IDLE;

	ac_evse_simulator.fault_list[ECODE_NONE].code = 0;
	ac_evse_simulator.fault_list[ECODE_SIMUL_EMG].code = 1;
	ac_evse_simulator.fault_list[ECODE_TEST_BOOTING_NOT_RX_LOG].code = 100;
	ac_evse_simulator.fault_list[ECODE_TEST_BOOTING_NOT_CP_SIGNAL].code = 101;
	ac_evse_simulator.fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_ON].code = 200;
	ac_evse_simulator.fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_OFF].code = 201;
	ac_evse_simulator.fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_DUTY].code = 202;
	ac_evse_simulator.fault_list[ECODE_TEST_CHARGING_START_NOT_PWM_MATCHING].code = 203;
	ac_evse_simulator.fault_list[ECODE_TEST_CHARGING_START_NOT_PWR_ON].code = 204;
	ac_evse_simulator.fault_list[ECODE_TEST_CHARGING_START_NOT_PWR_OFF].code = 205;
	ac_evse_simulator.fault_list[ECODE_TEST_CHARGING_START_DOING_TIMEOUT].code = 206;
	ac_evse_simulator.fault_list[ECODE_TEST_LEAKAGE_NOT_DETECT].code = 300;
	ac_evse_simulator.fault_list[ECODE_TEST_EVSEEMG_NOT_DETECT].code = 400;
	ac_evse_simulator.fault_list[ECODE_TEST_CHARGING_STOP_NOT_PWR_OFF].code = 501;

	for(i=0;i<MAX_ECODE;i++)
	{
		ac_evse_simulator.fault_list[i].occurred = 0;
	}

	ac_evse_simulator.fault_code = ac_evse_simulator.fault_list[ECODE_NONE].code;

	EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(AC_MODEL_NONE);

	pmode = SM_XAlloc(sizeof(sSIMUL_HANDLE_INFO));
	pmode->mode = SIMUL_MODE_STANDBY;

	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON);
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON);
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON);
	EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_OFF);
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_PWR_IN_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC);
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_BASIC_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC);
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_LEAKAGE_C_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC);
	EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(SIMUL_AUTO_OPTION_TEST, AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC);
	EGTN_APP_AESIMUL_set_simul_test_parameter_leakage_ctl(SIMUL_LEAKAGE_CTL_0P7SEC);

	SM_Event(AC_EVSE_SIMUL_SM,EGTN_APP_AESIMUL_Set_Simulator,pmode);

	EGTN_LIB_USERDELAY_set(&gDelay_aesimul_periodic_loop_time,500);
	EGTN_LIB_USERDELAY_set(&gDelay_auto_test_evse_check_time,15000);
	EGTN_LIB_USERDELAY_set(&gDelay_auto_test_finish_time,3000);
	EGTN_LIB_USERDELAY_set(&gDelay_auto_test_cancel_time,3000);
	EGTN_LIB_USERDELAY_set(&gDelay_auto_leakage_delay_time,5000);
#if ((_AC_LEAKAGE_CURRENT_ACTIVE_IS_SKIP_) == 0)
	EGTN_LIB_USERDELAY_set(&gDelay_auto_leakage_active_time, 40000);
#else
	EGTN_LIB_USERDELAY_set(&gDelay_auto_leakage_active_time, 5000);
#endif
	EGTN_LIB_USERDELAY_set(&gDelay_auto_total_test_finish_delay_time,3000);
}

void EGTN_APP_AESIMUL_update_parameter()
{
	const char* simul_version = AC_EVSE_SIMUL_VERSION;

	uint8_t dm_value_buf[20] = {0, };
	uint32_t temp_vrms = 0;
	uint32_t temp_irms = 0;
	uint32_t temp_active_energy = 0;


	double cp_h_final_volt = 0;
	double cp_l_final_volt = 0;

	double duty_to_amp;

	if(1 == EGTN_APP_DM_get_value(dm_value_buf))
	{
		temp_active_energy = ((((uint32_t)dm_value_buf[0] << 24) & 0xFF000000) + (((uint32_t)dm_value_buf[1] << 16) & 0x00FF0000) + (((uint32_t)dm_value_buf[2] << 8) & 0x0000FF00) + (((uint32_t)dm_value_buf[3]) & 0x000000FF));
		temp_vrms = ((((uint32_t)dm_value_buf[4] << 8) & 0x0000FF00) + (((uint32_t)dm_value_buf[5]) & 0x000000FF));
		temp_irms = ((((uint32_t)dm_value_buf[6] << 24) & 0xFF000000) + (((uint32_t)dm_value_buf[7] << 16) & 0x00FF0000) + (((uint32_t)dm_value_buf[8] << 8) & 0x0000FF00) + (((uint32_t)dm_value_buf[9]) & 0x000000FF));
	}
	else
	{
		temp_vrms = 0;
		temp_irms = 0;
	}

	cp_h_final_volt = EGTN_MW_CP_CAL_get_h_final_voltage();
	cp_l_final_volt = EGTN_MW_CP_CAL_get_l_final_voltage();

	memcpy(ac_evse_simulator.version, simul_version, sizeof(char) * strlen(AC_EVSE_SIMUL_VERSION));
	ac_evse_simulator.acin_voltage = temp_vrms / 10;
	ac_evse_simulator.acin_current = temp_irms / 10;
	ac_evse_simulator.internal_temp = EGTN_MW_NTC_get_temp() * 10;
	ac_evse_simulator.ctl_1 = EGTN_APP_SYS_inctl_read(SW1_2_3_4);
	ac_evse_simulator.ctl_2 = EGTN_APP_SYS_inctl_read(SW5_6_7_8);
	ac_evse_simulator.ctl_3 = EGTN_APP_SYS_inctl_read(SW9_10_SH_CC);
	ac_evse_simulator.ctl_4 = EGTN_APP_SYS_inctl_read(SW_ACLEAK_SETJIG_ACPWRIN);
	ac_evse_simulator.ctl_5 = 0xFF;
	ac_evse_simulator.ctl_6 = 0xFF;
	ac_evse_simulator.ctl_7 = 0xFF;
	ac_evse_simulator.ctl_8 = 0xFF;
	ac_evse_simulator.ctl_alarm1 = 0x00;
	ac_evse_simulator.ctl_alarm2 = 0x00;
	ac_evse_simulator.ctl_alarm3 = 0x00;
	ac_evse_simulator.ctl_alarm4 = 0x00;
	ac_evse_simulator.ctl_alarm5 = 0x00;
	ac_evse_simulator.ctl_alarm6 = 0x00;
	ac_evse_simulator.ctl_alarm7 = 0x00;
	ac_evse_simulator.ctl_alarm8 = 0x00;
	ac_evse_simulator.cp_h_voltage = (int16_t)(cp_h_final_volt * 10);
	ac_evse_simulator.cp_l_voltage = (int16_t)(cp_l_final_volt * 10);
	ac_evse_simulator.cp_pwm_duty = (int16_t)(EGTN_MW_CP_CAL_get_duty());
	switch(EGTN_MW_CP_CAL_get_cp_stat())
	{
		case 1 :
			ac_evse_simulator.cp_state = SIMUL_CP_STAT_A;
		break;
		case 2 :
			ac_evse_simulator.cp_state = SIMUL_CP_STAT_B_BASIC;
		break;
		case 3 :
			ac_evse_simulator.cp_state = SIMUL_CP_STAT_C_BASIC;
		break;
		case 6 :
			ac_evse_simulator.cp_state = SIMUL_CP_STAT_F;
		break;
		default :
			ac_evse_simulator.cp_state = SIMUL_CP_NON_DEFINED;
		break;
	}
	ac_evse_simulator.cp_fault_stat = EGTN_APP_AESIMUL_get_cpif_fault();
	ac_evse_simulator.cp_hsts_stat = EGTN_APP_AESIMUL_get_cp_hsts();
	ac_evse_simulator.pp_voltage = (int16_t)EGTN_MW_PP_CAL_get_voltage_x10();
	ac_evse_simulator.charging_gun_type = EGTN_APP_AESIMUL_get_cable_type();
	ac_evse_simulator.evse_mode_set_stat = EGTN_APP_AESIMUL_get_setjig_stat();
	EGTN_APP_AESIMUL_get_output_phase_det();
	EGTN_APP_AESIMUL_set_simul_test_quantitys();
	EGTN_APP_AESIMUL_set_fault_code_loop();
	EGTN_APP_AESIMUL_get_simul_emg_button();

	ac_evse_connected.out_voltage = temp_vrms / 10;
	ac_evse_connected.out_current = temp_irms / 10;
	ac_evse_connected.internal_temp = EGTN_MW_NTC_get_temp() * 10;
	ac_evse_connected.active_energy = temp_active_energy;
	ac_evse_connected.cp_state = ac_evse_simulator.cp_state;

	duty_to_amp = ((double)ac_evse_simulator.cp_pwm_duty * 0.6f);
	ac_evse_connected.max_current = (uint16_t)(duty_to_amp * 100.0f);
	ac_evse_connected.alarm_fault1 = 0;	//TODO : read evse debug_fault
	ac_evse_connected.alarm_fault2 = 0;	//TODO : read evse debug_fault
}

void EGTN_APP_AESIMUL_main()
{
	sSIMUL_HANDLE_INFO* phandle;

	if(ac_evse_simulator.simul_current_mode != ac_evse_simulator.simul_new_mode)
	{
		phandle = SM_XAlloc(sizeof(sSIMUL_HANDLE_INFO));
		phandle->mode = ac_evse_simulator.simul_new_mode;

		SM_Event(AC_EVSE_SIMUL_SM,EGTN_APP_AESIMUL_Set_Simulator,phandle);
	}
	else if(ac_evse_simulator.simul_current_test != ac_evse_simulator.simul_new_test)
	{
		phandle = SM_XAlloc(sizeof(sSIMUL_HANDLE_INFO));
		phandle->test = ac_evse_simulator.simul_new_test;

		SM_Event(AC_EVSE_SIMUL_SM,EGTN_APP_AESIMUL_Start_Test,phandle);
	}
	else if(SIMUL_STAT_FORCE_FINISH == ac_evse_simulator.simul_current_stat)
	{
		SM_Event(AC_EVSE_SIMUL_SM,EGTN_APP_AESIMUL_Cancel_Test,NULL);
	}
	else
	{
		SM_Event(AC_EVSE_SIMUL_SM,EGTN_APP_AESIMUL_Handling,NULL);
	}
}

void EGTN_APP_AESIMUL_process()
{
	EGTN_LIB_USERDELAY_start(&gDelay_aesimul_periodic_loop_time, DELAY_RENEW_OFF);

    if(EGTN_LIB_USERDELAY_isfired(&gDelay_aesimul_periodic_loop_time))
    {
    	EGTN_APP_AESIMUL_update_parameter();

    	EGTN_APP_AESIMUL_main();

	  	EGTN_LIB_USERDELAY_start(&gDelay_aesimul_periodic_loop_time, DELAY_RENEW_ON);
    }
}

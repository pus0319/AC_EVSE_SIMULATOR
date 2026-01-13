/*
 * egtn_app_ac_evse_simul.h
 *
 *  Created on: Jul 31, 2025
 *      Author: USER
 */

#ifndef EGTN_APP_AC_EVSE_SIMUL_EGTN_APP_AC_EVSE_SIMUL_H_
#define EGTN_APP_AC_EVSE_SIMUL_EGTN_APP_AC_EVSE_SIMUL_H_

#include "main.h"
#include "iwdg.h"
#include "gpio.h"

#include "egtn_mw_cp_cal.h"
#include "egtn_mw_it.h"
#include "egtn_mw_ntc.h"
#include "egtn_mw_serialflash.h"
#include "egtn_mw_uart.h"
#include "egtn_lib_logging.h"
#include "egtn_lib_userdelay.h"
#include "lib_statemachine/egtn_lib_StateMachine.h"

#include "app_sys/egtn_app_sys.h"
#include "app_evse_comm/egtn_app_evse_comm.h"


typedef enum ESIMULCPSTAT
{
	SIMUL_CP_NON_DEFINED,
	SIMUL_CP_STAT_A,
	SIMUL_CP_STAT_B_BASIC,
	SIMUL_CP_STAT_C_BASIC,
	SIMUL_CP_STAT_D_BASIC,
	SIMUL_CP_STAT_E,
	SIMUL_CP_STAT_F,
	SIMUL_CP_STAT_B_HIGH,
	SIMUL_CP_STAT_C_HIGH,
	SIMUL_CP_STAT_D_HIGH,
	SIMUL_CP_STAT_B_LOW,
	SIMUL_CP_STAT_C_LOW,
	SIMUL_CP_STAT_D_LOW,
	SIMUL_CP_STAT_END
}eSIMUL_CP_STAT;

typedef enum ESIMULCPHSTSDET
{
	SIMUL_CP_HSTS_NON_DEFINED,
	SIMUL_CP_HSTS_R1300,
	SIMUL_CP_HSTS_R270,
	SIMUL_CP_HSTS_END,
}eSIMUL_CP_HSTS_DET;

typedef enum ESIMULCABLETYPEDET
{
	SIMUL_CABLE_TYPE_NON_DEFINED,
	SIMUL_CABLE_TYPE_A_B,
	SIMUL_CABLE_TYPE_C,
	SIMUL_CABLE_TYPE_END,
}eSIMUL_CABLE_TYPE_DET;

typedef enum ESIMULACPHASEDET
{
	SIMUL_AC_PAHSE_NON_DEFINED,
	SIMUL_AC_PAHSE_INVERSE,
	SIMUL_AC_PAHSE_REVERSE,
	SIMUL_AC_PAHSE_ACTIVE,
	SIMUL_AC_PAHSE_END,
}eSIMUL_AC_PHASE_DET;

typedef enum ESIMULLEAKAGECTL
{
	SIMUL_LEAKAGE_CTL_0P7SEC,
	SIMUL_LEAKAGE_CTL_0P3SEC,
	SIMUL_LEAKAGE_CTL_0P5SEC,
	SIMUL_LEAKAGE_CTL_1P0SEC,
	SIMUL_LEAKAGE_CTL_AUTO_TEST_SEQ,
	SIMUL_LEAKAGE_CTL_DISABLE,
	SIMUL_LEAKAGE_CTL_END
}eSIMUL_LEAKAGE_CTL;

typedef enum ESIMULMODESETCTL
{
	SIMUL_EVSE_MODESET_STANDBY,
	SIMUL_EVSE_MODESET_MP,
	SIMUL_EVSE_MODESET_METERING,
	SIMUL_EVSE_MODESET_END
}eSIMUL_EVSE_MODESET_CTL;

/*
 ***************************auto test info***************************************
 */
#define _AUTO_TEST_END_TO_EVSE_PWR_ON_	0
#define _AUTO_TEST_END_TO_EVSE_PWR_OFF_	1
#define _AUTO_TEST_TIMEOUT_120SEC_		0
#define _AUTO_TEST_TIMEOUT_60SEC_		1
#define _AUTO_TEST_TIMEOUT_180SEC_		2

typedef enum EAUTO_TEST_PARAMETER_INFO
{
	AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_CTL,
	AUTO_TEST_PARAMETER_COMMON_TIMEOUT,
	AUTO_TEST_PARAMETER_LEAKAGE_CTL,
}eAUTO_TEST_PARAMETER_INFO;

typedef enum EAUTO_TEST_PARAMETER_EXIT_PWR_DET
{
	AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_ON,
	AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_OFF,
	AUTO_TEST_PARAMETER_COMMON_EXIT_PWR_DET_END
}eAUTO_TEST_PARAMETER_EXIT_PWR_DET;

typedef enum EAUTO_TEST_PARAMETER_TIMEOUT_DET
{
	AUTO_TEST_PARAMETER_COMMON_TIMEOUT_120SEC,
	AUTO_TEST_PARAMETER_COMMON_TIMEOUT_60SEC,
	AUTO_TEST_PARAMETER_COMMON_TIMEOUT_180SEC,
	AUTO_TEST_PARAMETER_COMMON_TIMEOUT_DET_END
}eAUTO_TEST_PARAMETER_TIMEOUT_DET;

#define _AUTO_PWR_IN_TEST_TOTAL_QUANTITY_		3

typedef enum EAUTO_PWR_IN_TEST_ACTION_ORDER
{
	PWR_IN_TEST_X,
	PWR_IN_TEST_WAIT_EVSE_BOOTING,
	PWR_IN_TEST_BOOTING_OK_CHECK_PART_OK,
	PWR_IN_TEST_WAIT_EVSE_PWR_OFF,
	PWR_IN_TEST_RESULT_STOP = 97,
	PWR_IN_TEST_RESULT_PASS,
	PWR_IN_TEST_RESULT_FAIL,
	PWR_IN_TEST_ACTION_ORDER_END
}eAUTO_PWR_IN_TEST_ACTION_ORDER;

typedef struct
{
	eAUTO_TEST_PARAMETER_EXIT_PWR_DET end_to_evse_pwr_onoff;
	eAUTO_TEST_PARAMETER_TIMEOUT_DET timeout;
	eAUTO_PWR_IN_TEST_ACTION_ORDER action_order;
	uint8_t total_quantity;
	uint8_t current_quantity;
}sAUTO_PWR_IN_TEST_INFO;

#define _AUTO_BASIC_TEST_TOTAL_QUANTITY_		4

typedef enum EAUTO_BASIC_TEST_ACTION_ORDER
{
	BASIC_TEST_X,
	BASIC_TEST_WAIT_EVSE_BOOTING,
	BASIC_TEST_BOOTING_OK_START_CHARGING,
	BASIC_TEST_CHARGING_OK_CHARGE_CHECK_V_A,
	BASIC_TEST_WAIT_EVSE_FINISH,
	BASIC_TEST_WAIT_EVSE_PWR_OFF,
	BASIC_TEST_RESULT_STOP = 97,
	BASIC_TEST_RESULT_PASS,
	BASIC_TEST_RESULT_FAIL,
	BASIC_TEST_ACTION_ORDER_END
}eAUTO_BASIC_TEST_ACTION_ORDER;
typedef struct
{
	eAUTO_TEST_PARAMETER_EXIT_PWR_DET end_to_evse_pwr_onoff;
	eAUTO_TEST_PARAMETER_TIMEOUT_DET timeout;
	eAUTO_BASIC_TEST_ACTION_ORDER action_order;
	uint8_t total_quantity;
	uint8_t current_quantity;
}sAUTO_BASIC_TEST_INFO;

#define _AUTO_LEAKAGE_C_TEST_TOTAL_QUANTITY_		5
#define _AUTO_TEST_LEAKAGE_C_0P7SEC_	0
#define _AUTO_TEST_LEAKAGE_C_0P3SEC_	1
#define _AUTO_TEST_LEAKAGE_C_0P5SEC_	2
#define _AUTO_TEST_LEAKAGE_C_1P0SEC_	3
typedef enum EAUTO_LEAKAGE_C_TEST_ACTION_ORDER
{
	LEAKAGE_C_TEST_X,
	LEAKAGE_C_TEST_WAIT_EVSE_BOOTING,
	LEAKAGE_C_TEST_BOOTING_OK_START_CHARGING,
	LEAKAGE_C_TEST_CHARGING_OK_LEAKAGE_CHECK_V_A,
	LEAKAGE_C_TEST_WAIT_EVSE_FINISH,
	LEAKAGE_C_TEST_WAIT_EVSE_PWR_OFF,
	LEAKAGE_C_TEST_RESULT_STOP = 97,
	LEAKAGE_C_TEST_RESULT_PASS,
	LEAKAGE_C_TEST_RESULT_FAIL,
	LEAKAGE_C_TEST_ACTION_ORDER_END
}eAUTO_LEAKAGE_C_TEST_ACTION_ORDER;
typedef struct
{
	eAUTO_TEST_PARAMETER_EXIT_PWR_DET end_to_evse_pwr_onoff;
	eAUTO_TEST_PARAMETER_TIMEOUT_DET timeout;
	eSIMUL_LEAKAGE_CTL leakage_c_time;
	eAUTO_LEAKAGE_C_TEST_ACTION_ORDER action_order;
	uint8_t total_quantity;
	uint8_t current_quantity;
}sAUTO_LEAKAGE_C_TEST_INFO;

#define _AUTO_OPTION_TEST_TOTAL_QUANTITY_		4

typedef enum EAUTO_OPTION_TEST_ACTION_ORDER
{
	OPTION_TEST_X,
	OPTION_TEST_WAIT_EVSE_BOOTING,
	OPTION_TEST_BOOTING_OK_START_CHARGING,
	OPTION_TEST_CHARGING_OK_PUSH_EMG,
	OPTION_TEST_BUTTON_OK_PULL_EMG,
	OPTION_TEST_WAIT_EVSE_PWR_OFF,
	OPTION_TEST_RESULT_STOP = 97,
	OPTION_TEST_RESULT_PASS,
	OPTION_TEST_RESULT_FAIL,
	OPTION_TEST_ACTION_ORDER_END
}eAUTO_OPTION_TEST_ACTION_ORDER;
typedef struct
{
	eAUTO_TEST_PARAMETER_EXIT_PWR_DET end_to_evse_pwr_onoff;
	eAUTO_TEST_PARAMETER_TIMEOUT_DET timeout;
	eAUTO_OPTION_TEST_ACTION_ORDER action_order;
	uint8_t total_quantity;
	uint8_t current_quantity;
}sAUTO_OPTION_TEST_INFO;

#define _AUTO_TOTAL_TEST_TOTAL_QUANTITY_		((_AUTO_PWR_IN_TEST_TOTAL_QUANTITY_) + (_AUTO_BASIC_TEST_TOTAL_QUANTITY_) + (_AUTO_LEAKAGE_C_TEST_TOTAL_QUANTITY_) + (_AUTO_OPTION_TEST_TOTAL_QUANTITY_))

typedef enum EAUTOTOTALTESTSEQ
{
	AUTO_TOTAL_SEQ_IDLE,
	AUTO_TOTAL_SEQ_START,
	AUTO_TOTAL_SEQ_PWR_IN_TEST,
	AUTO_TOTAL_SEQ_PWR_IN_TEST_RESULT,
	AUTO_TOTAL_SEQ_BASIC_TEST,
	AUTO_TOTAL_SEQ_BASIC_TEST_RESULT,
	AUTO_TOTAL_SEQ_LEAKAGE_C_TEST,
	AUTO_TOTAL_SEQ_LEAKAGE_C_TEST_RESULT,
	AUTO_TOTAL_SEQ_OPTION_TEST,
	AUTO_TOTAL_SEQ_OPTION_TEST_RESULT,
	AUTO_TOTAL_SEQ_FINISH,
	AUTO_TOTAL_SEQ_FORCE_FINISH,
	MAX_AUTO_TOTAL_SEQ_,
}eAUTO_TOTAL_TEST_SEQ;

typedef struct
{
	uint8_t availability;
	eAUTO_TOTAL_TEST_SEQ new_test;
	eAUTO_TOTAL_TEST_SEQ current_test;
	uint8_t total_quantity;
	uint8_t current_quantity;
}sAUTO_TOTAL_TEST_INFO;

/*
 ********************************************************************************
 */
/*
 **************************fault code*******************************
 */
typedef enum ESIMUL_FAULT_CODE_LIST
{
	ECODE_NONE,
	ECODE_SIMUL_EMG,
	ECODE_TEST_BOOTING_NOT_RX_LOG,
	ECODE_TEST_BOOTING_NOT_CP_SIGNAL,
	ECODE_TEST_CHARGING_START_NOT_PWM_ON,
	ECODE_TEST_CHARGING_START_NOT_PWM_OFF,
	ECODE_TEST_CHARGING_START_NOT_PWM_DUTY,
	ECODE_TEST_CHARGING_START_NOT_PWM_MATCHING,
	ECODE_TEST_CHARGING_START_NOT_PWR_ON,
	ECODE_TEST_CHARGING_START_NOT_PWR_OFF,
	ECODE_TEST_CHARGING_START_DOING_TIMEOUT,
	ECODE_TEST_LEAKAGE_NOT_DETECT,
	ECODE_TEST_EVSEEMG_NOT_DETECT,
	ECODE_TEST_CHARGING_STOP_NOT_PWR_OFF,
	MAX_ECODE
}eSIMUL_FAULT_CODE_LIST;
typedef struct s_simul_fault_code_info
{
	uint16_t code;
	uint8_t occurred;
}sSIMUL_FAULT_CODE_INFO;

/*
 ********************************************************************************
 */


/*
 ***************************AC_EVSE_CONNECTED*****************************
 */
typedef enum EAC_EVSE_MODEL_LIST
{
	AC_MODEL_NONE,
	AC_MODEL_EGSW100701,
	AC_MODEL_EGSW101101,
	AC_MODEL_EGSW100702,
	AC_MODEL_EGSW101102,
	AC_MODEL_EGSW100703,
	AC_MODEL_EGSW101103,
	MAX_AC_EVSE_MODEL_LIST
}eAC_EVSE_MODEL_LIST;
/*
 ********************************************************************************
 */

typedef enum ESIMULMODE
{
	SIMUL_MODE_INIT,
	SIMUL_MODE_STANDBY,
	SIMUL_MODE_MANUAL,
	SIMUL_MODE_AUTO,
	MAX_SIMUL_MODE,
}eSIMUL_MODE;

typedef enum ESIMULTEST
{
	SIMUL_TEST_IDLE,
	SIMUL_TEST_STANDBY_SELF_TEST,
	SIMUL_AUTO_PWR_IN_TEST,
	SIMUL_AUTO_BASIC_TEST,
	SIMUL_AUTO_LEAKAGE_C_TEST,
	SIMUL_AUTO_OPTION_TEST,
	MAX_SIMUL_TEST,
}eSIMUL_TEST;

typedef enum ESIMULSTAT
{
	SIMUL_STAT_STANDBY,
	SIMUL_STAT_ALIVE,
	SIMUL_STAT_PAUSE,
	SIMUL_STAT_FINISH,
	SIMUL_STAT_TOTAL_FINISH,
	SIMUL_STAT_FORCE_FINISH = 98,
	SIMUL_STAT_FAULT,
	MAX_SIMUL_STAT,
}eSIMUL_STAT;

typedef struct
{
	eSIMUL_MODE mode;
	eSIMUL_TEST test;
	eSIMUL_STAT stat;
}sSIMUL_HANDLE_INFO;

typedef struct
{
	uint8_t version[8];
	int16_t acin_voltage;
	int16_t acin_current;
	int16_t internal_temp;
	uint8_t ctl_1;
	uint8_t ctl_2;
	uint8_t ctl_3;
	uint8_t ctl_4;
	uint8_t ctl_5;
	uint8_t ctl_6;
	uint8_t ctl_7;
	uint8_t ctl_8;
	uint8_t ctl_alarm1;
	uint8_t ctl_alarm2;
	uint8_t ctl_alarm3;
	uint8_t ctl_alarm4;
	uint8_t ctl_alarm5;
	uint8_t ctl_alarm6;
	uint8_t ctl_alarm7;
	uint8_t ctl_alarm8;
	int16_t cp_h_voltage;
	int16_t cp_l_voltage;
	int16_t cp_pwm_duty;
	uint16_t cp_state;				//eSIMUL_CP_STAT
	uint8_t cp_fault_stat;
	uint8_t cp_hsts_stat;			//eSIMUL_CP_HSTS_DET
	int16_t pp_voltage;
	uint8_t charging_gun_type;		//eSIMUL_CABLE_TYPE_DET
	uint16_t evse_mode_set_stat;
	eSIMUL_AC_PHASE_DET evse_output_phase_det;

	uint16_t simul_current_mode;	//eSIMUL_MODE
	uint16_t simul_new_mode;		//eSIMUL_MODE
	uint16_t simul_current_test;	//eSIMUL_TEST
	uint16_t simul_new_test;		//eSIMUL_TEST
	uint16_t simul_act;				//eSIMUL_MODE + eSIMUL_TEST
	uint16_t simul_current_stat;	//eSIMUL_STAT
	sSIMUL_FAULT_CODE_INFO fault_list[MAX_ECODE];	//eSIMUL_FAULT_CODE_LIST
	uint16_t fault_code;

	uint8_t	test_step;
	uint8_t test_total_quantity;
	uint8_t test_current_quantity;
	sAUTO_PWR_IN_TEST_INFO auto_pwr_in_test_info;
	sAUTO_BASIC_TEST_INFO auto_basic_test_info;
	sAUTO_LEAKAGE_C_TEST_INFO auto_leakage_c_test_info;
	sAUTO_OPTION_TEST_INFO auto_option_test_info;

	sAUTO_TOTAL_TEST_INFO auto_total_test_info;

}sAC_EVSE_SIMUL_INFO;

typedef struct
{
	char evse_model[15];
	uint8_t version[8];
	uint16_t out_voltage;
	uint16_t out_current;
	uint16_t internal_temp;
	uint32_t active_energy;
	uint16_t cp_state;
	uint16_t max_current;
	uint8_t alarm_fault1;
	uint8_t alarm_fault2;
}sAC_EVSE_CONNECTED_INFO;

/*
 ********************** AC_EVSE_SIMUL State enum*********************************
 */
enum AC_EVSE_SIMUL_States
{
	ST_SIMUL_READY,
	ST_FAULT_HANDLER,
	ST_MODE_SELECT_HANDLER,
	ST_STANDBY_HANDLER,
	ST_STANDBY_TEST_SELECT_HANDLER,
	ST_STANDBY_SELF_TEST_START,
	ST_STANDBY_SELF_TEST_1,
	ST_STANDBY_SELF_TEST_1_ISFINISHED,
	ST_STANDBY_SELF_TEST_2,
	ST_STANDBY_SELF_TEST_2_ISFINISHED,
	ST_STANDBY_SELF_TEST_3,
	ST_STANDBY_SELF_TEST_3_ISFINISHED,
	ST_STANDBY_SELF_TEST_END,
	ST_STANDBY_TEST_CANCEL,
	ST_STANDBY_TEST_FAULT,
	ST_MANUAL_HANDLER,
	ST_AUTO_HANDLER,
	ST_AUTO_TEST_SELECT_HANDLER,
	ST_AUTO_TEST_CANCEL,
	ST_AUTO_TEST_FAULT,
	ST_AUTO_TEST_BOOTING,
	ST_AUTO_TEST_BOOTING_ISFINISHED,
	ST_AUTO_TEST_EVSE_CHECK,
	ST_AUTO_TEST_EVSE_CHECK_ISFINISHED,
	ST_AUTO_TEST_START_CHARGING,
	ST_AUTO_TEST_START_CHARGING_ISFINISHED,
	ST_AUTO_TEST_ACTIVE_LEAKAGE,
	ST_AUTO_TEST_ACTIVE_LEAKAGE_ISFINISHED,
	ST_AUTO_TEST_PUSH_EMG,
	ST_AUTO_TEST_PUSH_EMG_ISFINISHED,
	ST_AUTO_TEST_PULL_EMG,
	ST_AUTO_TEST_PULL_EMG_ISFINISHED,
	ST_AUTO_TEST_STOP_CHARGING,
	ST_AUTO_TEST_STOP_CHARGING_ISFINISHED,
	ST_AUTO_TEST_EVSE_PWROFF,
	ST_AUTO_TEST_EVSE_PWROFF_ISFINISHED,
	ST_AUTO_PWR_IN_TEST_START,
	ST_AUTO_PWR_IN_TEST_END,
	ST_AUTO_BASIC_TEST_START,
	ST_AUTO_BASIC_TEST_END,
	ST_AUTO_LEAKAGE_C_TEST_START,
	ST_AUTO_LEAKAGE_C_TEST_END,
	ST_AUTO_OPTION_TEST_START,
	ST_AUTO_OPTION_TEST_END,
	ST_AC_EVSE_SIMUL_MAX_STATES
};
/*
 *******************************************************************************************
 */

EVENT_DECLARE(EGTN_APP_AESIMUL_Handling,NoEventData);
EVENT_DECLARE(EGTN_APP_AESIMUL_Set_Simulator,sSIMUL_HANDLE_INFO);
EVENT_DECLARE(EGTN_APP_AESIMUL_Start_Test,sSIMUL_HANDLE_INFO);
EVENT_DECLARE(EGTN_APP_AESIMUL_Pause_Test,sSIMUL_HANDLE_INFO);
EVENT_DECLARE(EGTN_APP_AESIMUL_Cancel_Test,NoEventData);

void EGTN_APP_AESIMUL_set_new_mode(eSIMUL_MODE mode);
eSIMUL_MODE EGTN_APP_AESIMUL_get_mode();
void EGTN_APP_AESIMUL_set_new_test(eSIMUL_TEST mode);
eSIMUL_TEST EGTN_APP_AESIMUL_get_test();
void EGTN_APP_AESIMUL_set_new_stat(eSIMUL_STAT stat);
eSIMUL_STAT EGTN_APP_AESIMUL_get_stat();

void EGTN_APP_AESIMUL_set_cp_stat(eSIMUL_CP_STAT stat);
void EGTN_APP_AESIMUL_set_sh_ctl(uint8_t onoff);
void EGTN_APP_AESIMUL_set_pe_ctl(uint8_t onoff);
void EGTN_APP_AESIMUL_set_cp_diode_ctl(uint8_t onoff);
void EGTN_APP_AESIMUL_set_cp_hsts_ctl(eSIMUL_CP_HSTS_DET det);
void EGTN_APP_AESIMUL_set_cable_type(eSIMUL_CABLE_TYPE_DET det);
void EGTN_APP_AESIMUL_set_pp_ctl(uint8_t onoff);
void EGTN_APP_AESIMUL_set_leakage_ctl(eSIMUL_LEAKAGE_CTL ctl);
void EGTN_APP_AESIMUL_set_evse_input_ctl(uint8_t onoff);
void EGTN_APP_AESIMUL_set_evse_modeset_ctl(eSIMUL_EVSE_MODESET_CTL ctl);
void EGTN_APP_AESIMUL_set_evse_reset_ctl(uint8_t onoff);
void EGTN_APP_AESIMUL_set_delay_ctl(int delay);

uint8_t EGTN_APP_AESIMUL_get_cpif_fault();
uint8_t EGTN_APP_AESIMUL_get_cp_hsts();
uint8_t EGTN_APP_AESIMUL_get_cable_type();
void EGTN_APP_AESIMUL_get_output_phase_det();
void EGTN_APP_AESIMUL_get_simul_emg_button();
uint8_t EGTN_APP_AESIMUL_get_setjig_stat();
uint8_t EGTN_APP_AESIMUL_get_simul_act();
uint8_t EGTN_APP_AESIMUL_get_simul_stat();
uint32_t EGTN_APP_AESIMUL_get_simul_fault_code();


void EGTN_APP_AESIMUL_set_simul_test_parameter_exit_pwr_ctl(eSIMUL_TEST btest, eAUTO_TEST_PARAMETER_EXIT_PWR_DET ctl);
void EGTN_APP_AESIMUL_set_simul_test_parameter_timeout(eSIMUL_TEST btest, eAUTO_TEST_PARAMETER_TIMEOUT_DET timeout);
void EGTN_APP_AESIMUL_set_simul_test_parameter_leakage_ctl(eSIMUL_LEAKAGE_CTL ctl);
void EGTN_APP_AESIMUL_set_simul_test_action_order(eSIMUL_TEST btest, uint32_t order);
uint16_t EGTN_APP_AESIMUL_get_simul_test_parameter(eSIMUL_TEST btest, eAUTO_TEST_PARAMETER_INFO parameter);
uint16_t EGTN_APP_AESIMUL_get_simul_test_action_order(eSIMUL_TEST btest);
uint8_t EGTN_APP_AESIMUL_get_simul_test_total_quantity();
uint8_t EGTN_APP_AESIMUL_get_simul_test_current_quantity();


void EGTN_APP_AESIMUL_auto_test_start(eSIMUL_TEST test);

void EGTN_APP_AESIMUL_set_ac_evse_connected_evse_model(eAC_EVSE_MODEL_LIST model);
char* EGTN_APP_AESIMUL_get_ac_evse_connected_evse_model();
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_out_voltage();
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_out_current();
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_internal_temp();
uint32_t EGTN_APP_AESIMUL_get_ac_evse_connected_active_energy();
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_cp_state();
uint16_t EGTN_APP_AESIMUL_get_ac_evse_connected_max_current();
uint8_t EGTN_APP_AESIMUL_get_ac_evse_connected_alarm_fault1();
uint8_t EGTN_APP_AESIMUL_get_ac_evse_connected_alarm_fault2();

void EGTN_APP_AESIMUL_auto_total_test_start();
void EGTN_APP_AESIMUL_auto_total_test_stop();
uint8_t EGTN_APP_AESIMUL_is_auto_total_test_available();

void EGTN_APP_AESIMUL_set_default_standby();
void EGTN_APP_AESIMUL_set_default_manual();
void EGTN_APP_AESIMUL_set_default_auto();

void EGTN_APP_AESIMUL_startup();
void EGTN_APP_AESIMUL_process();

#endif /* EGTN_APP_AC_EVSE_SIMUL_EGTN_APP_AC_EVSE_SIMUL_H_ */

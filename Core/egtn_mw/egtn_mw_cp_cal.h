/*
 * egtn_mw_cp_cal.h
 *
 *  Created on: 2025. 7. 31.
 *      Author: USER
 */

#ifndef EGTN_MW_EGTN_MW_CP_CAL_H_
#define EGTN_MW_EGTN_MW_CP_CAL_H_

#include "main.h"
#include "adc.h"
#include "dma.h"
#include "gpio.h"
#include "tim.h"

#include "egtn_lib_debouncecheck.h"
#include "egtn_lib_userdelay.h"
#include "egtn_lib_logging.h"

#define __CP_DEBUG__			1
#define __CP_CAL_DEBUG__		0

#define CP_ADC_DEBOUNCECHECKBUF_LENGTH		3
#define CP_ADC_VALUE_INDEX					((CP_ADC_DEBOUNCECHECKBUF_LENGTH)-(1))

#define ADC_CP_INDEX_		0
#define ADC_TEMP_INDEX_		1
#define ADC_PP_INDEX_		2
#define MAX_ADC_CH			3

/*
 * CP Control ADC Sampling
 *
 *
 * 1.1 INPUT Voltage level Range      : +15.0V ~ -15.0V
 *
 *
 * 2.1 INPUT Voltage Dividing R_H     		: 10Kohm
 * 2.2 INPUT Voltage Dividing R_L     		: 20Kohm
 * 2.3 INPUT Voltage Dividing ratio   		: 2/3
 * 2.4 INPUT Voltage Dividing ratio_gain	: 1
 *
 *
 * 3.1 INPUT Voltage level Range(Dividing)	: +10.0V ~ -10.0V
 *
 *
 * 4.1 MCU Voltage level Center    			: +1.5V
 * 4.2 MCU Voltage level ratio	  			: 0.1
 * 4.3 MCU Voltage level ratio_gain 		: 1
 * 4.4 MCU Voltage level Range				: +0.5V ~ +2.5V
 *
 *
 * 5.1 ADC Sampling bit : 12bit (2^12 = 4096)
 * 5.2 ADC VREF			: 3.3V
 * 5.3 ADC Value -> CP Cal Voltage : ((MCU Voltage level Center) - ((ADC Value / ADC Sampling bit) * ADC VREF))
 * 										* (1/MCU Voltage level ratio) * MCU Voltage level ratio_gain
 * 										* (1/INPUT Voltage Dividing ratio) * INPUT Voltage Dividing ratio_gain
 *
 */

#define ADC_SAMPLING_BIT								(4096.0F)
#define ADC_VREF										(3.3F)
#define CP_CAL_MCU_VOLT_C								(1.5F)
#define CP_CAL_MCU_VOLT_RATIO_RECIPROCAL				(10.0F)
#define CP_CAL_MCU_VOLT_RATIO_RECIPROCAL_GAIN			(1.0F)		// TODO 250731_load to memory(FileSystem)
#define CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL		(1.5F)
#define CP_CAL_INPUT_VOLT_DIVID_RATIO_RECIPROCAL_GAIN	(1.03F)		// TODO 250731_load to memory(FileSystem)

#define CP_CAL_P12V_MINIMUM						(10.5F)
#define CP_CAL_P9V_MINIMUM						(7.5F)
#define CP_CAL_P6V_MINIMUM						(4.5F)//(1.5F)	//250630 PES _ EV6
#define CP_CAL_N12V_MINIMUM						(-9.5F)

#define CP_ADC_AVE_BUF_LENGTH				4

typedef enum
{
    default0 = 0,
    DC_12V,
    DC_9V,
    DC_6V,
    PWM_12V,
    PWM_9V,
    PWM_6V,
    DC_N12V,
    Err_PWMH,
    Err_PWML,
    Err_DC
} CP_StateDef;

struct sCalVolt
{
    uint16_t     val_ADC;
    uint16_t     sum_ADC;
    uint16_t     ave_ADC;
    uint16_t 	 ave_cnt;
    uint8_t		 edge_cnt;
    uint8_t 	 complete_ADC;

    double       val_Volt;
    double       sum_Volt;
    double       ave_Volt;
    uint8_t		 complete_Volt;
};

typedef struct
{
	double				PWM_frq;
    double          	PWM_Duty;
    double          	PWM_DutyBK;

    CP_StateDef    		State;
    CP_StateDef         DebounceCheckBuf[CP_ADC_DEBOUNCECHECKBUF_LENGTH];
    CP_StateDef    		State_bk;

    struct sCalVolt      H;
    struct sCalVolt      L;

    uint32_t	duty_cal_tick;
    uint32_t	duty_cal_step;			//0 : non , 1 : positive(H) , 2 : negative(L)
    uint32_t	duty_cal_exist;
    uint32_t	duty_cal_H_starttick;
    uint32_t	duty_cal_H_endtick;
    uint32_t	duty_cal_H_width;
    uint32_t	duty_cal_H_width_final;
    uint32_t	duty_cal_L_starttick;
    uint32_t	duty_cal_L_endtick;
    uint32_t	duty_cal_L_width;
    uint32_t	duty_cal_L_width_final;
    uint32_t	duty_cal_finish_flag;
    uint32_t	duty_cal_period;

}sCP;

extern __IO uint16_t gADCData[MAX_ADC_CH];

void EGTN_MW_CP_CAL_init();
double EGTN_MW_CP_CAL_get_h_final_voltage();
double EGTN_MW_CP_CAL_get_l_final_voltage();
double EGTN_MW_CP_CAL_get_duty();
CP_StateDef EGTN_MW_CP_CAL_get_cp_state();
uint8_t EGTN_MW_CP_CAL_get_cp_stat();
int32_t EGTN_MW_CP_CAL_duty_to_ampe(double duty);
uint8_t EGTN_MW_CP_CAL_print_cp_state();
//uint8_t EGTN_MW_CP_CAL_average_adc(uint16_t adcvalue);
//uint8_t EGTN_MW_CP_CAL_adc_to_voltage();
void EGTN_MW_CP_CAL_pwm_existed();
void EGTN_MW_CP_CAL_duty_tick();
uint8_t EGTN_MW_CP_CAL_pwm_to_duty();
void EGTN_MW_CP_CAL_state();
void EGTN_MW_CP_CAL_print();
void EGTN_MW_CP_CAL_main();



#endif /* EGTN_MW_EGTN_MW_CP_CAL_H_ */

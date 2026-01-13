/*
 * evon_lib_logging.c
 *
 *  Created on: Apr 8, 2022
 *      Author: EVERON
 */



#include <egtn_lib_logging.h>

/**
  * @name  		_write
  * @brief 		Syscall weak function for using printf in Truestudio.
  * 			The function prototype is in syscalls.c
  *
  * @retval     None
  */

static uint8_t printf_flag = 1;

void EGTN_LIB_LOGGING_enable_printf()
{
	printf_flag = 1;
}

void EGTN_LIB_LOGGING_disable_printf()
{
	printf_flag = 0;
}

int _write(int file, char *ptr, int len)
{
	int DataIdx;
	register uint16_t delay_tick = 0;
	register uint16_t delay_time = _DELAY_TICK_TIME_US_;

#if ((__DEBUG_PRINTF__) == (_DEBUG__NON_))
	return len;
#endif

	for (DataIdx = 0; DataIdx < len; DataIdx++)
	{
#if ((__DEBUG_PRINTF__) == (_DEBUG__ITM_))
		ITM_SendChar((*ptr++));
#elif ((__DEBUG_PRINTF__) == (_DEBUG__UART_))
		if(1 == printf_flag)
		{
			/* Write a function that transmits 1 byte using the corresponding Uart channel. */
			HAL_UART_Transmit(&huart4, (uint8_t *)(ptr++), 1, 100);
		}
		else
		{
			//72Mhz
			//nop count = 72 - 4(for method) - 2(delay) = 66
			for(delay_tick = 0; delay_tick < delay_time; delay_tick++)
			{
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP"); __asm volatile("NOP");
				__asm volatile("NOP"); __asm volatile("NOP");
			}
		}
#endif
	}

	return len;
}




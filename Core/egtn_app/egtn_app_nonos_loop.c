/*
 * egtn_app_nonos_loop.c
 *
 *  Created on: Jul 31, 2025
 *      Author: USER
 */

#include "egtn_app_nonos_loop.h"

void ACEVSESIMULATORsystem()
{
	EGTN_LIB_LOGGING_printf("|-------- AC_EVSE_SIMULATOR -------- |\r\n");
	EGTN_LIB_LOGGING_printf("|--- VERSION _ %s \r\n", AC_EVSE_SIMUL_VERSION);
	EGTN_LIB_LOGGING_print_date_time("|--- Compile _ ");
	EGTN_LIB_LOGGING_printf("|--- clock _ %ld \r\n", SystemCoreClock);

	EGTN_MW_IT_init();
	EGTN_MW_CP_CAL_init();

	EGTN_LIB_LOGGING_printf("START!\r\n");

	EGTN_APP_SYS_startup();
	EGTN_APP_AESIMUL_startup();
	EGTN_APP_PC_COMM_startup();
	EGTN_APP_DM_startup();
	EGTN_APP_EVSECOMM_startup();

	while(1)
	{
		EGTN_APP_SYS_process();

		EGTN_APP_DM_comm_process();

		EGTN_APP_PC_COMM_process();

		EGTN_APP_EVSECOMM_process();

		EGTN_APP_AESIMUL_process();
	}
}

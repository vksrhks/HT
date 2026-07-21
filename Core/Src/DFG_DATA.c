/*
 * sineWave.c
 *
 *  Created on: Sep 4, 2020
 *      Author: 017JSH
 */

#include "main.h"

extern uint16_t DFGRegister[REGISTER_NUM];

void DFG_DATA_INIT(void)
{
	DFGRegister[INIT_ADDR] = INIT_VALUE;

	DFGRegister[INIT_TIME]     = 10;
	DFGRegister[AVG_CAP]       = 30;
	DFGRegister[THR_CAP]       = 0;
	DFGRegister[ERR_INTERVAL_TIME] = 24;

	DFGRegister[CHECK_TIME]    = 100;
	DFGRegister[DELTA_VALUE]   = 100;
	DFGRegister[INTERVAL_TIME] = 60;
	DFGRegister[DELAY_TIME]    = 10;

	DFGRegister[HEAT_PWR1]     = 30;
	DFGRegister[HEAT_TIME1]    = 5;
	DFGRegister[HEAT_PWR2]     = 15;
	DFGRegister[HEAT_TIME2]    = 5;

	DFGRegister[DEBUG_MODE]    = 0;
	DFGRegister[INIT_CMD_ADDR] = 0;
	DFGRegister[OP_MODE]       = 0;  // 0: Passive (상태머신 자동 동작), 1: Active (버튼 수동)
	DFGRegister[HEATER_CMD_ADDR]= 0;
	DFGRegister[PRE_DELAY_TIME] = 1; // 기본 1초 딜레이
	DFGRegister[TRI_EDGE] = 0; // 기본 rising edge

}

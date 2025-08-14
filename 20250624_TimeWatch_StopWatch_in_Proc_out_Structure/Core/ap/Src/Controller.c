/*
 * Controller.c
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */

#include "Controller.h"

typedef enum {TIME_WATCH, STOP_WATCH} watchModeState_t;

static watchModeState_t modeState = TIME_WATCH;
inputData_TypeDef controlData = {0};

void Controller_Excute(){
	Controller_Mode();
}

void Controller_SetInputData(inputData_TypeDef inputData){
	if (inputData.id == MODE) {
		controlData.id = MODE;
		controlData.data = MODE_ACT;
	}
	if (inputData.id == STOPWATCH_RUN_STOP) {
		controlData.id = STOPWATCH_RUN_STOP;
		controlData.data = STOPWATCH_ACT;
	}
	if (inputData.id == STOPWATCH_CLEAR) {
		controlData.id = STOPWATCH_CLEAR;
		controlData.data = STOPWATCH_ACT;
	}
}

void Controller_Mode(){
	switch(modeState)
	{
	case TIME_WATCH :
		if(controlData.id == MODE_ACT)
		{
			controlData.id = MODE_NO_ACT;
			modeState = STOP_WATCH;

		}
		TimeWatch_Excute();
		break;
	case STOP_WATCH :
		if(controlData.id == MODE_ACT)
		{
			controlData.id = MODE_NO_ACT;
			modeState = TIME_WATCH;
		}
		StopWatch_Execute();
		break;
	}
}

/*
 * Model_TimeWatch.h
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */

#ifndef AP_MODEL_MODEL_TIMEWATCH_H_
#define AP_MODEL_MODEL_TIMEWATCH_H_

#include <stdint.h>
#include "cmsis_os.h"

typedef enum {S_TIMEWATCH_NORMAL, S_TIMEWATCH_MODIFY_HOUR, S_TIMEWATCH_MODIFY_MIN, S_TIMEWATCH_MODIFY_SEC} etimeWatchState_t;

typedef enum{
	 EVENT_TIME_MODIFY, EVENT_TIME_SET
 }eTimeWatchEvent_t;

typedef struct{
	uint16_t msec;
	uint8_t sec;
	uint8_t min;
	uint8_t hour;
}timeWatch_t;

extern osMailQId timeWatchEventMsgBox;
extern osMailQId timeWatchDataMailBox;

void Model_TimeWatchInit();
void Model_SetTimeWatchState(etimeWatchState_t state);
etimeWatchState_t Model_GetTimeWatchState();


#endif /* AP_MODEL_MODEL_TIMEWATCH_H_ */

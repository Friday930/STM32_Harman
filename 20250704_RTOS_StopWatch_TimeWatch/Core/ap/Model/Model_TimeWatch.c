/*
 * Model_TimeWatch.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */


#include "Model_TimeWatch.h"

static etimeWatchState_t timeWatchState = S_TIMEWATCH_NORMAL; //초기값

osMailQId timeWatchEventMsgBox;
osMailQDef(timeWatchEventQueue, 4, uint16_t);

osMailQId timeWatchDataMailBox;
osMailQDef(timeWatchDataQueue, 4, timeWatch_t);

void Model_TimeWatchInit()
 {
	 timeWatchEventMsgBox = osMessageCreate(osMessageQ(timeWatchEventQueue), NULL);
	 timeWatchDataMailBox = osMailCreate(osMailQ(timeWatchDataQueue), NULL);
 }

void Model_SetTimeWatchState(etimeWatchState_t state)
 {
	timeWatchState = state;
 }

etimeWatchState_t Model_GetTimeWatchState() //get 함수를 통해 state
 {
	 return timeWatchState;
 }

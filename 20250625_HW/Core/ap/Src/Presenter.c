/*
 * Presenter.c
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */
#include "Presenter.h"
#include <string.h>
#include <stdio.h>
#include "usart.h"

static void Presenter_DispTimeWatch(watch_t watchData);
static void Presenter_DispStopWatch(watch_t watchData);
void Presenter_DispFndTimeWatch(watch_t watchData);
void Presenter_DispFndStopWatch(watch_t watchData);
void Presenter_DispMonitorTimeWatch(watch_t watchData);
void Presenter_DispMonitorStopWatch(watch_t watchData);


static watch_t dispData = {WATCH_TIME, 12, 0, 0, 0};

void Presenter_Init(){
	LCD_Init(&hi2c1);
}

void Presenter_OutData(watch_t watchData){
	memcpy(&dispData, &watchData, sizeof(watch_t));
}

void Presenter_Excute(){
	if (dispData.id == WATCH_TIME) {
		Presenter_DispTimeWatch(dispData);
	} else {
		Presenter_DispStopWatch(dispData);
	}
	Presenter_LCD(dispData);
}

void Presenter_LCD(watch_t watchData){
	char timeStr[50], stopStr[50];

	sprintf(timeStr, "Time %02d:%02d:%02d", timeWatch.hour, timeWatch.min, timeWatch.sec);
	sprintf(stopStr, "Stop %02d:%02d:%02d.%02d", stopWatch.hour, stopWatch.min, stopWatch.sec, stopWatch.msec);

	LCD_writeStringXY(0, 0, timeStr);
	LCD_writeStringXY(1, 0, stopStr);
}

void Presenter_DispTimeWatch(watch_t watchData){
	Presenter_DispFndTimeWatch(watchData);
	Presenter_DispMonitorTimeWatch(watchData);
}

void Presenter_DispStopWatch(watch_t watchData){
	Presenter_DispFndStopWatch(watchData);
	Presenter_DispMonitorStopWatch(watchData);
}

void Presenter_DispFndTimeWatch(watch_t watchData){
	FND_WriteData(watchData.hour*100 + watchData.min);

	FND_WriteDp(FND_DP_1000|FND_DP_10|FND_DP_1, FND_DP_OFF);

	if (watchData.msec < 500) {
		FND_WriteDp(FND_DP_100, FND_DP_ON);
	} else {
		FND_WriteDp(FND_DP_100, FND_DP_OFF);
	}
}
void Presenter_DispFndStopWatch(watch_t watchData){
	FND_WriteData(((watchData.min % 10)* 1000) + (watchData.sec*10) + (watchData.msec/100));

	FND_WriteDp(FND_DP_100|FND_DP_1, FND_DP_OFF);

	if (watchData.msec%100 < 50) {
		FND_WriteDp(FND_DP_10, FND_DP_ON);
	} else {
		FND_WriteDp(FND_DP_10, FND_DP_OFF);
	}

	if (watchData.msec < 500) {
		FND_WriteDp(FND_DP_1000, FND_DP_ON);
	} else {
		FND_WriteDp(FND_DP_1000, FND_DP_OFF);
	}
}

void Presenter_DispMonitorTimeWatch(watch_t watchData){
	char str[50];
	sprintf(str, "Time Watch -> %02d : %02d : %02d . %03d\n", watchData.hour, watchData.min, watchData.sec, watchData.msec);
	HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}
void Presenter_DispMonitorStopWatch(watch_t watchData){
	char str[50];
	sprintf(str, "Stop Watch -> %02d : %02d : %02d . %03d\n", watchData.hour, watchData.min, watchData.sec, watchData.msec);
	HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

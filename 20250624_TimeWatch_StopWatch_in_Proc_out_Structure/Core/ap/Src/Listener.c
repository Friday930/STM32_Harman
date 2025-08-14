/*
 * Listner.c
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */


#include "Listener.h"
#include <stdio.h>
#include "usart.h"

static void Listener_CheckButton();
static void Listener_UART_RX();

void Listener_Init(){
	Button_Init(&hBtnMode, GPIOB,  GPIO_PIN_5);
	Button_Init(&hBtnRunStop, GPIOB, GPIO_PIN_3);
	Button_Init(&hBtnClear, GPIOA, GPIO_PIN_10);
}

void Listener_Excute(){
	Listener_CheckButton();
	Listener_UART_RX();
}

void Listener_CheckButton(){
	inputData_TypeDef inputData;

	if (Button_GetState(&hBtnMode) == ACT_RELEASED) {
		inputData.id = MODE;
		inputData.data = MODE_ACT;
		Controller_SetInputData(inputData);
	} else if (Button_GetState(&hBtnRunStop) == ACT_PUSHED) {
		inputData.id = STOPWATCH_RUN_STOP;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	} else if (Button_GetState(&hBtnClear) == ACT_PUSHED) {
		inputData.id = STOPWATCH_CLEAR;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	}
}

void Listener_UART_RX(){
	char i_str[1];
	inputData_TypeDef inputData;

	HAL_UART_Receive(&huart2, (uint8_t *) i_str, sizeof(i_str), 10);
	switch (i_str[0]) {
	case 'm':
		inputData.id = MODE;
		inputData.data = MODE_ACT;
		Controller_SetInputData(inputData);
		break;
	case 'r':
		inputData.id = STOPWATCH_RUN_STOP;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
		break;
	case 's':
		inputData.id = STOPWATCH_RUN_STOP;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
		break;
	case 'c':
		inputData.id = STOPWATCH_CLEAR;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
		break;
	}
}

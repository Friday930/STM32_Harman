/*
 * Listener.c
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */


#include "Listener.h"
#include "usart.h"

static uint8_t rxData = 0;

DHT11_Dev Listener_DHT11Data;

void Listener_Init()
{
    // UART 수신 시작
    HAL_UART_Receive_IT(&huart2, &rxData, 1);
}

void Listener_Excute()
{
    // 버튼 처리 없음 - 단순히 빈 함수
	DHT11_read(&Listener_DHT11Data);
}

void Listener_UartCallBack()
{
    inputData_TypeDef inputData = {NO_CONTROL, HUMIDITY_NO_ACT};

    // UART로 받은 명령 처리
    switch(rxData)
    {
        case 'h':  // 'h' 입력시 습도 센서 읽기
        case 'H':
            inputData.id = HUMIDITY_READ;
            inputData.data = HUMIDITY_ACT;
            Controller_SetInputData(inputData);
            break;

        case 'r':  // 'r' 입력시 센서 읽기 (refresh)
        case 'R':
            inputData.id = HUMIDITY_READ;
            inputData.data = HUMIDITY_ACT;
            Controller_SetInputData(inputData);
            break;

        default:
            // 알 수 없는 명령
            break;
    }

    // 다음 수신을 위해 다시 대기
    HAL_UART_Receive_IT(&huart2, &rxData, 1);
}

DHT11_Dev Listener_get(){
	return Listener_DHT11Data;
}

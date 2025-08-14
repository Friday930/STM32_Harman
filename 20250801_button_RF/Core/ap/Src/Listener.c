/*
 * Listener.c
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */


#include "Listener.h"
#include "usart.h"

static uint8_t rxData = 0;


void Listener_Init()
{
    // UART 수신 시작
    HAL_UART_Receive_IT(&huart2, &rxData, 1);
}

void Listener_Excute()
{

}

void Listener_UartCallBack()
{
	// 디버깅: 받은 명령 출력
	char debug_msg[50];
	sprintf(debug_msg, "Received: %c\r\n", rxData);
	HAL_UART_Transmit(&huart2, (uint8_t*)debug_msg, strlen(debug_msg), 1000);

	inputData_TypeDef inputData = {NO_CONTROL, DISTANCE_NO_ACT};

    // UART로 받은 명령 처리
    switch(rxData)
    {
        case 'd':  // 'd' 입력시 거리 센서 읽기
        case 'D':
            inputData.id = DISTANCE_READ;
            inputData.data = DISTANCE_ACT;
            Controller_SetInputData(inputData);
            break;

        case 'r':  // 'r' 입력시 센서 읽기 (refresh)
        case 'R':
            inputData.id = DISTANCE_READ;
            inputData.data = DISTANCE_ACT;
            Controller_SetInputData(inputData);
            break;

        default:
            // 알 수 없는 명령
            break;
    }

    // 다음 수신을 위해 다시 대기
    HAL_UART_Receive_IT(&huart2, &rxData, 1);
}

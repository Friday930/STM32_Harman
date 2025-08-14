/*
 * ap_main.c
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */


#include "ap_main.h"

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2) {
        Listener_UartCallBack();
    }
}

int ap_main()
{
    while(1)
    {
        if (Humidity_Read() == DHT11_SUCCESS) {
            Presenter_OutHumidityData(Humidity_GetTemperature(), Humidity_GetHumidity());
        }

        Listener_Excute();
        Controller_Excute();
        Presenter_Excute();

        HAL_Delay(2000);
    }

    return 0;
}

void ap_init()
{
    Listener_Init();
    Presenter_Init();
    Humidity_Init();
}

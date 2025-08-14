/*
 * Controller.c
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */


#include "Controller.h"
#include "Presenter.h"

static inputData_TypeDef inputData = {NO_CONTROL, HUMIDITY_NO_ACT};

void Controller_SetInputData(inputData_TypeDef data)
{
    inputData.id = data.id;
    inputData.data = data.data;
}

void Controller_Excute()
{
    switch(inputData.id)
    {
        case HUMIDITY_READ:
            if(inputData.data == HUMIDITY_ACT)
            {
                // 센서 데이터 읽기 요청 처리
                if (Humidity_Read() == DHT11_SUCCESS) {
                    Presenter_OutHumidityData(Humidity_GetTemperature(), Humidity_GetHumidity());
                }
            }
            break;

        case NO_CONTROL:
        default:
            // 아무것도 하지 않음
            break;
    }

    // 입력 데이터 초기화
    inputData.id = NO_CONTROL;
    inputData.data = HUMIDITY_NO_ACT;
}

/*
 * Controller.c
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */


#include "Controller.h"
#include "Presenter.h"

static inputData_TypeDef inputData = {NO_CONTROL, DISTANCE_NO_ACT};

void Controller_SetInputData(inputData_TypeDef data)
{
	inputData.id = data.id;
	inputData.data = data.data;
}

void Controller_Excute()
{
	switch(inputData.id)
	{
	case DISTANCE_READ:
		if(inputData.data == DISTANCE_ACT)
		{
			// 센서 데이터 읽기 요청 처리
			if (Distance_Read1() == DISTANCE_SUCCESS) {
				Presenter_OutDistanceData1(Distance_GetValue1());
			}
			if (Distance_Read2() == DISTANCE_SUCCESS) {
				Presenter_OutDistanceData2(Distance_GetValue2());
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
	inputData.data = DISTANCE_NO_ACT;
}

/*
 * ap_main.c
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */


#include "ap_main.h"
//#include "usart.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if (htim -> Instance == TIM2) {
		Distance_TimerCallback(); // Distance 모듈의 타이머 콜백 호출
//		Drum_CheckDistance();
	}
}

int ap_main()
{

	while(1)
	{
		// 직접 거리 값 확인 (Read 함수 거치지 않고)
		uint16_t dist1 = Distance_GetValue1();
		uint16_t dist2 = Distance_GetValue2();
		uint16_t dist3 = Distance_GetValue3();
		uint16_t dist4 = Distance_GetValue4();

		Presenter_OutDistanceData1(dist1);
		Presenter_OutDistanceData2(dist2);
		Presenter_OutDistanceData3(dist3);
		Presenter_OutDistanceData4(dist4);

		Drum_CheckDistance();

		Controller_Excute();
		Presenter_Excute();

		HAL_Delay(200);
	}

	return 0;
}

void ap_init()
{
	Presenter_Init();
	Distance_Init(); // Distance 모듈 초기화
	Drum_Init();
}

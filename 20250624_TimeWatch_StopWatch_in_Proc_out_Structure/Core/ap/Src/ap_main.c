#include "ap_main.h"


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) //Interrupt 발생시켜 FND 출력
{
	if(htim->Instance ==TIM2) {
		FND_DisplayDataCallBack();

		TimeWatch_IncTimeCallBack();
		StopWatch_IncTimeCallBack();
	}
}


int ap_main()
{
	HAL_TIM_Base_Start_IT(&htim2); //start Interrupt
	while(1)
	{
		Listener_Excute();
		Controller_Excute();
		Presenter_Excute();
	}
	return 0;
}

void ap_Init()
{
	Listener_Init();
}


#include "ap_main.h"


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) //Interrupt 발생시켜 FND 출력
{
	if(htim->Instance ==TIM2) {
		FND_DisplayDataCallBack();

		TimeWatch_IncTimeCallBack();
		StopWatch_IncTimeCallBack();
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART2) {
		Listener_UartCallBack();
	}
}

int ap_main()
{
	HAL_TIM_Base_Start_IT(&htim2); //start Interrupt
//	LCD_writeCharData('h');
//	LCD_writeCharData('e');
//	LCD_writeCharData('l');
//	LCD_writeCharData('l');
//	LCD_writeCharData('o');
	LCD_writeStringXY(0, 0, "Hello World!");
	LCD_writeStringXY(1, 0, "Hello STM32!");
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
	Presenter_Init();
}


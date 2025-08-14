/*
 * ap_main.c
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#include "ap_main.h"

Button_Handler_t hBtnLeft;
Button_Handler_t hBtnRight;
Button_Handler_t hBtnOnOff;

typedef enum {OFF, LEFT, RIGHT}led_state_t;

void TIM2_IRQHandler(void){
	incTick();
	FND_DispData();
	TIM_ClearUIFlag(TIM2); // flag clear
}

int ap_main(){
	uint8_t data = 1;
	uint16_t counter = 0;
	led_state_t led_state = OFF;

	uint32_t prevCounterTime = 0;

	while (1){
		if (getTick() - prevCounterTime >= 1000) {
			prevCounterTime = getTick();
			FND_WriteData(counter++);
		}
////		FND_DispData();
//		switch (led_state) {
//			case OFF:
//				if (Button_GetState(&hBtnLeft) == ACT_PUSHED) {
//					led_state = LEFT;
//				} else if (Button_GetState(&hBtnRight) == ACT_PUSHED) {
//					led_state = RIGHT;
//				}
//				LedBar_Write(0x00);
//				delay(100);
//				break;
//			case LEFT:
//				data = (data << 1) | (data >> 7);
//				if (Button_GetState(&hBtnRight) == ACT_PUSHED) {
//					led_state = RIGHT;
//				} else if (Button_GetState(&hBtnOnOff) == ACT_PUSHED) {
//					led_state = OFF;
//				}
//				LedBar_Write(data);
//				delay(100);
//				break;
//			case RIGHT:
//				data = (data >> 1) | (data << 7);
//				if (Button_GetState(&hBtnLeft) == ACT_PUSHED) {
//					led_state = LEFT;
//				} else if (Button_GetState(&hBtnOnOff) == ACT_PUSHED) {
//					led_state = OFF;
//				}
//				LedBar_Write(data);
//				delay(100);
//				break;
//		}
////		delay(1);
	}
	return 0;
}

void ap_init(){
	SystemClock_Init(); // 초기화
	LedBar_Init(); // LED 핀 설정
	Button_Init(&hBtnLeft, GPIOB, 5);
	Button_Init(&hBtnRight, GPIOB, 3);
	Button_Init(&hBtnOnOff, GPIOA, 10);
	FND_Init();
	TIM_Init(TIM2, 16-1, 1000-1);
	TIM_CntStart(TIM2);
	TIM_UIEnable(TIM2);
	NVIC_EnableIRQ(TIM2_IRQn);
}

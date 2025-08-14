/*
 * distance.c
 *
 *  Created on: Jul 26, 2025
 *      Author: kccistc
 */


#include "distance.h"
#include "tim.h"
#include <stdio.h>

// 전역 변수
static volatile uint16_t echo_count1 = 0, echo_count2 = 0;        // Echo HIGH 시간 카운트 (ms 단위)
static volatile uint8_t echo_measuring1 = 0, echo_measuring2 = 0;     // 측정 중 플래그
static volatile uint8_t echo_done1 = 0, echo_done2 = 0;          // 측정 완료 플래그
static volatile uint8_t prev_echo_state1 = 0, prev_echo_state2 = 0;    // 이전 Echo 상태
static volatile uint16_t current_distance1 = 0, current_distance2 = 0;
static uint32_t measurement_count = 0;
static volatile uint8_t trigger_sent = 0; // trig 신호 전송 플래그

// 마이크로초 지연 함수
static void delay_us(uint32_t us) {
	volatile uint32_t count = us * (SystemCoreClock / 1000000) / 3;
	while(count--);
}

void Distance_Init(void)
{
	// GPIO 설정
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	// PB6 (Trig) - OUTPUT
	GPIO_InitStruct.Pin = GPIO_PIN_6;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);

	// PC7 (Echo) - INPUT
	GPIO_InitStruct.Pin = GPIO_PIN_7;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

	// PA7 (Echo) - INPUT
	GPIO_InitStruct.Pin = GPIO_PIN_7;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	// PA6 (Trig) - OUTPUT
	GPIO_InitStruct.Pin = GPIO_PIN_6;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);

	// 타이머 인터럽트 시작 (1ms 주기)
	HAL_TIM_Base_Start_IT(&htim2);
}

// Trig 신호 전송
static void Distance_SendTrigger1(void)
{
	// 측정 상태 초기화
	echo_measuring1 = 0;
	echo_done1 = 0;
	echo_count1 = 0;
	current_distance1 = 0;

	// Trig 신호 전송 (PB6)
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
	delay_us(5);  // 5μs 안정화

	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
	delay_us(12); // 12μs 펄스
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
}

static void Distance_SendTrigger2(void){
	// 측정 상태 초기화
	echo_measuring2 = 0;
	echo_done2 = 0;
	echo_count2 = 0;
	current_distance2 = 0;

	// Trig 신호 전송 (PB6)
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
	delay_us(5);  // 5μs 안정화

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
	delay_us(12); // 12μs 펄스
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
}

int Distance_Read1(void)
{
	if (current_distance1 > 0) {
		return DISTANCE_SUCCESS;
	} else {
		return DISTANCE_ERROR;
	}
}

int Distance_Read2(void)
{
	if (current_distance2 > 0) {
		return DISTANCE_SUCCESS;
	} else {
		return DISTANCE_ERROR;
	}
}

uint16_t Distance_GetValue1(void)
{
	return current_distance1;
}

uint16_t Distance_GetValue2(void)
{
	return current_distance2;
}

//send_cmd(0x03, 0x00, 0x02)


// 타이머 인터럽트 콜백 (ap_main.c에서 호출)
// 타이머 인터럽트 콜백 수정
void Distance_TimerCallback(void)
{
	static uint32_t timer_count = 0;
	timer_count++;

	// 500ms마다 센서1 측정
	    if (timer_count % 500 == 1) {
	        echo_measuring1 = 0;
	        echo_done1 = 0;
	        echo_count1 = 0;

	        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
	        delay_us(5);
	        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
	        delay_us(12);
	        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
	    }

	    // 700ms마다 센서2 측정 (간섭 방지)
	    if (timer_count % 700 == 1) {
	        echo_measuring2 = 0;
	        echo_done2 = 0;
	        echo_count2 = 0;

	        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
	        delay_us(5);
	        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
	        delay_us(12);
	        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
	    }

	    // 센서1 Echo 처리
	    uint8_t echo_state1 = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7);
	    if (echo_state1 == 1 && prev_echo_state1 == 0) {
	        echo_measuring1 = 1;
	        echo_count1 = 0;
	    }
	    else if (echo_state1 == 0 && prev_echo_state1 == 1) {
	        echo_measuring1 = 0;
	        current_distance1 = (echo_count1 * 343) / 20;
	        if (current_distance1 < 2) current_distance1 = 2;
	        if (current_distance1 > 400) current_distance1 = 400;
	    }
	    if (echo_measuring1 && echo_state1 == 1) {
	        echo_count1++;
	        if (echo_count1 > 25) {
	            echo_measuring1 = 0;
	            current_distance1 = 400;
	        }
	    }
	    prev_echo_state1 = echo_state1;

	    // 센서2 Echo 처리
	    uint8_t echo_state2 = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7);
	    if (echo_state2 == 1 && prev_echo_state2 == 0) {
	        echo_measuring2 = 1;
	        echo_count2 = 0;
	    }
	    else if (echo_state2 == 0 && prev_echo_state2 == 1) {
	        echo_measuring2 = 0;
	        current_distance2 = (echo_count2 * 343) / 20;
	        if (current_distance2 < 2) current_distance2 = 2;
	        if (current_distance2 > 400) current_distance2 = 400;
	    }
	    if (echo_measuring2 && echo_state2 == 1) {
	        echo_count2++;
	        if (echo_count2 > 25) {
	            echo_measuring2 = 0;
	            current_distance2 = 400;
	        }
	    }
	    prev_echo_state2 = echo_state2;

	//	// 200ms마다 자동으로 Trig 신호 전송
	//	if (timer_count % 200 == 1) {
	//		Distance_SendTrigger1();
	//	}

	//	// 200ms마다 자동으로 Trig 신호 전송
	//	if (timer_count % 300 == 1) {
	//		Distance_SendTrigger2();
	//	}


//	// Echo 핀 상태 읽기 (PA7)
//	uint8_t echo_state1 = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7);
//
//	// Echo 신호 상태 변화 감지
//	if (echo_state1 == 1 && prev_echo_state1 == 0) {
//		// LOW -> HIGH: 측정 시작
//		echo_measuring1 = 1;
//		echo_count1 = 0;
//		echo_done1 = 0;
//	}
//	else if (echo_state1 == 0 && prev_echo_state1 == 1) {
//		// HIGH -> LOW: 측정 완료
//		echo_measuring1 = 0;
//		echo_done1 = 1;
//
//		// 거리 계산
//		current_distance1 = (echo_count1 * 343) / 20;
//
//		// 유효 범위 제한
//		if (current_distance1 < 2) current_distance1 = 2;
//		if (current_distance1 > 400) current_distance1 = 400;
//
//		if (current_distance1 < 17 && echo_count1 == 1) {
//			current_distance1 = 17;
//		}
//	}
//
//	// Echo가 HIGH인 동안 카운트 증가
//	if (echo_measuring1 && echo_state1 == 1) {
//		echo_count1++;
//
//		// 타임아웃 방지
//		if (echo_count1 > 25) {
//			echo_measuring1 = 0;
//			echo_done1 = 1;
//			current_distance1 = 400;
//		}
//	}
//
//	prev_echo_state1 = echo_state1;
//
//	// Echo 핀 상태 읽기 (PC7)
//	uint8_t echo_state2 = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7);
//
//	// Echo 신호 상태 변화 감지
//	if (echo_state2 == 1 && prev_echo_state2 == 0) {
//		// LOW -> HIGH: 측정 시작
//		echo_measuring2 = 1;
//		echo_count2 = 0;
//		echo_done2 = 0;
//	}
//	else if (echo_state2 == 0 && prev_echo_state2 == 1) {
//		// HIGH -> LOW: 측정 완료
//		echo_measuring2 = 0;
//		echo_done2 = 1;
//
//		// 거리 계산
//		current_distance2 = (echo_count2 * 343) / 20;
//
//		// 유효 범위 제한
//		if (current_distance2 < 2) current_distance2 = 2;
//		if (current_distance2 > 400) current_distance2 = 400;
//
//		if (current_distance2 < 17 && echo_count2 == 1) {
//			current_distance2 = 17;
//		}
//	}
//
//	// Echo가 HIGH인 동안 카운트 증가
//	if (echo_measuring2 && echo_state2 == 1) {
//		echo_count2++;
//
//		// 타임아웃 방지
//		if (echo_count2 > 25) {
//			echo_measuring2 = 0;
//			echo_done2 = 1;
//			current_distance2 = 400;
//		}
//	}
//
//	prev_echo_state2 = echo_state2;

}

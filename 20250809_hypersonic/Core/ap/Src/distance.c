/*
 * distance.c
 *
 *  Created on: Jul 26, 2025
 *      Author: kccistc
 */


#include "distance.h"
#include "tim.h"
#include <stdio.h>

#define FILTER_SIZE 5

// 이동 평균 필터 버퍼
static uint16_t dist1_buffer[FILTER_SIZE] = {0};
static uint16_t dist2_buffer[FILTER_SIZE] = {0};
static uint16_t dist3_buffer[FILTER_SIZE] = {0};
static uint16_t dist4_buffer[FILTER_SIZE] = {0};
static uint8_t dist1_idx = 0;
static uint8_t dist2_idx = 0;
static uint8_t dist3_idx = 0;
static uint8_t dist4_idx = 0;

// 전역 변수
static volatile uint16_t echo_count1 = 0, echo_count2 = 0, echo_count3 = 0, echo_count4 = 0;        // Echo HIGH 시간 카운트 (ms 단위)
static volatile uint8_t echo_measuring1 = 0, echo_measuring2 = 0, echo_measuring3 = 0, echo_measuring4 = 0;     // 측정 중 플래그
static volatile uint8_t echo_done1 = 0, echo_done2 = 0, echo_done3 = 0, echo_done4 = 0;          // 측정 완료 플래그
static volatile uint8_t prev_echo_state1 = 0, prev_echo_state2 = 0, prev_echo_state3 = 0, prev_echo_state4 = 0;    // 이전 Echo 상태
static volatile uint16_t current_distance1 = 0, current_distance2 = 0, current_distance3 = 0, current_distance4 = 0;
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

	// Sensor 3
	// PB1 (Trig3) - OUTPUT
	GPIO_InitStruct.Pin = GPIO_PIN_1;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);

	// PB2 (Echo3) - INPUT
	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	// Sensor 4
	// PB0 (Trig4) - OUTPUT
	GPIO_InitStruct.Pin = GPIO_PIN_0;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);

	// PA4 (Echo4) - INPUT
	GPIO_InitStruct.Pin = GPIO_PIN_4;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	// 타이머 인터럽트 시작 (1ms 주기)
	HAL_TIM_Base_Start_IT(&htim2);
}

void Distance_SendTrigger1(void)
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

void Distance_SendTrigger2(void){
	// 측정 상태 초기화
	echo_measuring2 = 0;
	echo_done2 = 0;
	echo_count2 = 0;
	current_distance2 = 0;

	// Trig 신호 전송 (PA6)
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
	delay_us(5);  // 5μs 안정화

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
	delay_us(12); // 12μs 펄스
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
}

void Distance_SendTrigger3(void){
	// 측정 상태 초기화
	echo_measuring3 = 0;
	echo_done3 = 0;
	echo_count3 = 0;
	current_distance3 = 0;

	// Trig 신호 전송 (PB1)
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
	delay_us(5);  // 5μs 안정화

	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
	delay_us(12); // 12μs 펄스
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
}

void Distance_SendTrigger4(void){
	// 측정 상태 초기화
	echo_measuring4 = 0;
	echo_done4 = 0;
	echo_count4 = 0;
	current_distance4 = 0;

	// Trig 신호 전송 (PB0)
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
	delay_us(5);  // 5μs 안정화

	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
	delay_us(12); // 12μs 펄스
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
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

int Distance_Read3(void)
{
	if (current_distance3 > 0) {
		return DISTANCE_SUCCESS;
	} else {
		return DISTANCE_ERROR;
	}
}

int Distance_Read4(void)
{
	if (current_distance4 > 0) {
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
    static uint32_t measurement_count = 0;
    measurement_count++;

    // 100ms마다 순차적으로 센서 측정
    if (measurement_count % 100 == 1) {
        // 홀수번째 측정: 센서 1
        echo_measuring1 = 0;
        echo_done1 = 0;
        echo_count1 = 0;

        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
        delay_us(5);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
        delay_us(12);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);

    } else if (measurement_count % 100 == 26) { // 25ms 후 센서 2 측정
        // 짝수번째 측정: 센서 2
        echo_measuring2 = 0;
        echo_done2 = 0;
        echo_count2 = 0;

        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
        delay_us(5);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
        delay_us(12);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
    } else if (measurement_count % 100 == 51) { // 25ms 후 센서 3 측정
		echo_measuring3 = 0;
		echo_done3 = 0;
		echo_count3 = 0;

		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
		delay_us(5);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
		delay_us(12);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
	} else if (measurement_count % 100 == 76) { // 25ms 후 센서 4 측정
		echo_measuring4 = 0;
		echo_done4 = 0;
		echo_count4 = 0;

		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
		delay_us(5);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
		delay_us(12);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
	}

    // 센서1 Echo 처리
    uint8_t echo_state1 = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7);
    if (echo_state1 == 1 && prev_echo_state1 == 0) {
        echo_measuring1 = 1;
        echo_count1 = 0;
    }
    else if (echo_state1 == 0 && prev_echo_state1 == 1) {
        echo_measuring1 = 0;
        uint16_t raw_dist = (echo_count1 * 343) / 20;
        if (raw_dist < 3) raw_dist = 400;
        if (raw_dist > 400) raw_dist = 400;

        // 이동 평균 필터 적용
        dist1_buffer[dist1_idx] = raw_dist;
        dist1_idx = (dist1_idx + 1) % FILTER_SIZE;

        uint32_t sum = 0;
        for (int i = 0; i < FILTER_SIZE; i++) {
            sum += dist1_buffer[i];
        }
        current_distance1 = sum / FILTER_SIZE;
    }
    if (echo_measuring1 && echo_state1 == 1) {
        echo_count1++;
        if (echo_count1 > 25) { // Timeout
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
        uint16_t raw_dist = (echo_count2 * 343) / 20;
        if (raw_dist < 3) raw_dist = 400;
        if (raw_dist > 400) raw_dist = 400;

        // 이동 평균 필터 적용
        dist2_buffer[dist2_idx] = raw_dist;
        dist2_idx = (dist2_idx + 1) % FILTER_SIZE;

        uint32_t sum = 0;
        for (int i = 0; i < FILTER_SIZE; i++) {
            sum += dist2_buffer[i];
        }
        current_distance2 = sum / FILTER_SIZE;
    }
    if (echo_measuring2 && echo_state2 == 1) {
        echo_count2++;
        if (echo_count2 > 25) { // Timeout
            echo_measuring2 = 0;
            current_distance2 = 400;
        }
    }
    prev_echo_state2 = echo_state2;

	// 센서3 Echo 처리
	uint8_t echo_state3 = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
	if (echo_state3 == 1 && prev_echo_state3 == 0) {
		echo_measuring3 = 1;
		echo_count3 = 0;
	}
	else if (echo_state3 == 0 && prev_echo_state3 == 1) {
		echo_measuring3 = 0;
		uint16_t raw_dist = (echo_count3 * 343) / 20;
		if (raw_dist < 3) raw_dist = 400;
		if (raw_dist > 400) raw_dist = 400;

		// 이동 평균 필터 적용
		dist3_buffer[dist3_idx] = raw_dist;
		dist3_idx = (dist3_idx + 1) % FILTER_SIZE;

		uint32_t sum = 0;
		for (int i = 0; i < FILTER_SIZE; i++) {
			sum += dist3_buffer[i];
		}
		current_distance3 = sum / FILTER_SIZE;
	}
	if (echo_measuring3 && echo_state3 == 1) {
		echo_count3++;
		if (echo_count3 > 25) { // Timeout
			echo_measuring3 = 0;
			current_distance3 = 400;
		}
	}
	prev_echo_state3 = echo_state3;

	// 센서4 Echo 처리
	uint8_t echo_state4 = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4);
	if (echo_state4 == 1 && prev_echo_state4 == 0) {
		echo_measuring4 = 1;
		echo_count4 = 0;
	}
	else if (echo_state4 == 0 && prev_echo_state4 == 1) {
		echo_measuring4 = 0;
		uint16_t raw_dist = (echo_count4 * 343) / 20;
		if (raw_dist < 3) raw_dist = 400;
		if (raw_dist > 400) raw_dist = 400;

		// 이동 평균 필터 적용
		dist4_buffer[dist4_idx] = raw_dist;
		dist4_idx = (dist4_idx + 1) % FILTER_SIZE;

		uint32_t sum = 0;
		for (int i = 0; i < FILTER_SIZE; i++) {
			sum += dist4_buffer[i];
		}
		current_distance4 = sum / FILTER_SIZE;
	}
	if (echo_measuring4 && echo_state4 == 1) {
		echo_count4++;
		if (echo_count4 > 25) { // Timeout
			echo_measuring4 = 0;
			current_distance4 = 400;
		}
	}
	prev_echo_state4 = echo_state4;
}

uint16_t Distance_GetValue3(void)
{
	return current_distance3;
}

uint16_t Distance_GetValue4(void)
{
	return current_distance4;
}

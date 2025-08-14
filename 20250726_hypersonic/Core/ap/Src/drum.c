/*
 * drum.c
 *
 *  Created on: Jul 29, 2025
 *      Author: kccistc
 */

//#include "drum.h"
//
//// 이전 거리 값 저장
//static uint16_t prev_distance1 = 100;
//static uint16_t prev_distance2 = 100;
//
//static uint8_t trigger_active1 = 0;
//static uint8_t trigger_active2 = 0;
//
//void Drum_Init(void){
//	// DFPlayer Mini 초기화
//	dfp_init(15);
//}
//
//void Drum_CheckDistance(void){
//	uint16_t distance1 = Distance_GetValue1();
//	uint16_t distance2 = Distance_GetValue2();
//
//    // 센서1: DRUM_TRIGGER_DISTANCE cm 이내로 가까워지면 트리거
//    if (distance1 <= DRUM_TRIGGER_DISTANCE) {
//        if (trigger_active1 == 0) {
//            send_cmd(0x03, 14);  // 014.mp3 재생
//            trigger_active1 = 1; // trigger 활성화 (멀어질 때 까지 재생 안함)
//        } else if (distance1 > DRUM_TRIGGER_DISTANCE){
//			trigger_active1 = 0; // 멀어졌을 때 : trigger 비활성화
//		}
//    }
//
//    // 센서2: DRUM_TRIGGER_DISTANCE cm 이내로 가까워지면 트리거
//    if (distance2 <= DRUM_TRIGGER_DISTANCE) {
//        if (trigger_active2 == 0) {
//            send_cmd(0x03, 15);  // 015.mp3 재생
//            trigger_active2 = 1; // trigger 활성화 (멀어질 때 까지 재생 안함)
//        } else if (distance2 > DRUM_TRIGGER_DISTANCE){
//			trigger_active2 = 0; // 멀어졌을 때 : trigger 비활성화
//		}
//    }
//
//	prev_distance1 = distance1;
//	prev_distance2 = distance2;
//}
#include "drum.h"

// 이전 거리값 저장 (초기값을 멀리 설정)
static uint16_t prev_distance1 = 100;
static uint16_t prev_distance2 = 100;

// 트리거 상태 플래그 (초기값 0 = 비활성화)
static uint8_t trigger_active1 = 0;
static uint8_t trigger_active2 = 0;

// 디바운스 타이머 (사용 안함)
static uint32_t debounce_timer1 = 0;
static uint32_t debounce_timer2 = 0;

void Drum_Init(void)
{
    // DFPlayer Mini 초기화
    HAL_Delay(1000);
    dfp_init(30);  // 볼륨 20 → 30으로 증가 (최대값)
}

void Drum_CheckDistance(void)
{
    // distance.c에서 직접 거리값 받아오기
    uint16_t distance1 = Distance_GetValue1();
    uint16_t distance2 = Distance_GetValue2();

    // 센서1: 30cm 이내에서 트리거 (안정화된 조건)
    if (distance1 <= DRUM_TRIGGER_DISTANCE) {
        if (trigger_active1 == 0) {
            dfp_playTrack(14);
            trigger_active1 = 1;
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        }
    } else if (distance1 > DRUM_TRIGGER_DISTANCE) {
        trigger_active1 = 0;
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    }

    // 센서2: 동일한 로직
    if (distance2 <= DRUM_TRIGGER_DISTANCE) {
        if (trigger_active2 == 0) {
            dfp_playTrack(15);
            trigger_active2 = 1;
        }
    } else if (distance2 > DRUM_TRIGGER_DISTANCE) {
        trigger_active2 = 0;
    }

    // 이전 거리값 저장
    prev_distance1 = distance1;
    prev_distance2 = distance2;
}

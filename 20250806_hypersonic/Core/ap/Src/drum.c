#include "drum.h"

// 이전 거리값 저장 (초기값을 멀리 설정)
static uint8_t sensor1_triggered = 0;
static uint8_t sensor2_triggered = 0;

void Drum_Init(void)
{
    // DFPlayer Mini 초기화
    HAL_Delay(1000);
    dfp_init(30);  // 볼륨 30
}

void Drum_CheckDistance(void)
{
    uint16_t distance1 = Distance_GetValue1();
    uint16_t distance2 = Distance_GetValue2();

    // 센서 1 처리
    if (!sensor1_triggered && distance1 <= DRUM_TRIGGER_DISTANCE) {
        dfp_playTrack(16);
        sensor1_triggered = 1; // 트리거 상태로 설정
    } else if (sensor1_triggered && distance1 > DRUM_RESET_DISTANCE) {
        sensor1_triggered = 0; // 리셋
    }

    // 센서 2 처리
    if (!sensor2_triggered && distance2 <= DRUM_TRIGGER_DISTANCE) {
        dfp_playTrack(15);
        sensor2_triggered = 1; // 트리거 상태로 설정
    } else if (sensor2_triggered && distance2 > DRUM_RESET_DISTANCE) {
        sensor2_triggered = 0; // 리셋
    }
}

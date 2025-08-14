/*
 * DHT11.c
 *
 *  Created on: Jun 26, 2025
 *      Author: kccistc
 */


#include "dht11.h"

int DHT11_init(struct DHT11_Dev* dev, GPIO_TypeDef* port, uint16_t pin, TIM_HandleTypeDef* htim) {
    dev->port = port;
    dev->pin = pin;
    dev->htim = htim;

    // HAL에서는 CubeMX에서 GPIO와 타이머를 미리 설정하므로 초기화 코드가 간단해집니다
    // GPIO는 초기에 OUTPUT으로 설정되어야 합니다

    return 0;
}

int DHT11_read(struct DHT11_Dev* dev) {
    uint8_t i, j, temp;
    uint8_t data[5] = {0x00, 0x00, 0x00, 0x00, 0x00};
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // GPIO를 OUTPUT 모드로 설정
    GPIO_InitStruct.Pin = dev->pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(dev->port, &GPIO_InitStruct);

    // START 신호 생성
    // LOW for 18ms
    HAL_GPIO_WritePin(dev->port, dev->pin, GPIO_PIN_RESET);
    HAL_Delay(18);

    // HIGH for 40us
    HAL_GPIO_WritePin(dev->port, dev->pin, GPIO_PIN_SET);
    HAL_Delay(0.04);

    // GPIO를 INPUT 모드로 변경
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(dev->port, &GPIO_InitStruct);

    // DHT11 응답 대기
    // LOW 상태에서 HIGH로 변할 때까지 대기 (80us)
    uint32_t timeout = HAL_GetTick() + 1; // 1ms timeout
    while (HAL_GPIO_ReadPin(dev->port, dev->pin) == GPIO_PIN_RESET) {
        if (HAL_GetTick() > timeout) {
            return DHT11_ERROR_TIMEOUT;
        }
    }

    // HIGH 상태에서 LOW로 변할 때까지 대기 (80us)
    timeout = HAL_GetTick() + 1;
    while (HAL_GPIO_ReadPin(dev->port, dev->pin) == GPIO_PIN_SET) {
        if (HAL_GetTick() > timeout) {
            return DHT11_ERROR_TIMEOUT;
        }
    }

    // 40비트 데이터 읽기 (5바이트 * 8비트)
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 8; i++) {
            // LOW 신호 대기 (50us)
            timeout = HAL_GetTick() + 1;
            while (HAL_GPIO_ReadPin(dev->port, dev->pin) == GPIO_PIN_RESET) {
                if (HAL_GetTick() > timeout) {
                    return DHT11_ERROR_TIMEOUT;
                }
            }

            // 타이머 시작
            __HAL_TIM_SET_COUNTER(dev->htim, 0);

            // HIGH 신호 지속 시간 측정
            timeout = HAL_GetTick() + 1;
            while (HAL_GPIO_ReadPin(dev->port, dev->pin) == GPIO_PIN_SET) {
                if (HAL_GetTick() > timeout) {
                    return DHT11_ERROR_TIMEOUT;
                }
            }

            // 타이머 값 읽기
            temp = __HAL_TIM_GET_COUNTER(dev->htim);

            // 비트 시프트
            data[j] <<= 1;

            // 40us 이상이면 1, 미만이면 0
            if (temp > 40) {
                data[j] |= 1;
            }
        }
    }

    // 체크섬 검증
    if (data[4] != (data[0] + data[1] + data[2] + data[3])) {
        return DHT11_ERROR_CHECKSUM;
    }

    // 데이터 저장
    dev->humidity = data[0];
    dev->temperature = data[2];

    return DHT11_SUCCESS;
}

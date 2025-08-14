/*
 * Model_Watch.h
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */

#ifndef AP_INC_MODEL_WATCH_H_
#define AP_INC_MODEL_WATCH_H_
#include "stm32f4xx_hal.h"

// DHT11 상태 코드
enum {DHT11_SUCCESS = 1, DHT11_ERROR_CHECKSUM = 2, DHT11_ERROR_TIMEOUT = 3};

typedef struct {
    uint8_t temperature;
    uint8_t humidity;
    int status;
} humidity_t;

#endif /* AP_INC_MODEL_WATCH_H_ */

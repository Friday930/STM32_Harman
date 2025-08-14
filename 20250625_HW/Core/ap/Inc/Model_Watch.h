/*
 * Model_Watch.h
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */

#ifndef AP_INC_MODEL_WATCH_H_
#define AP_INC_MODEL_WATCH_H_
#include "stm32f4xx_hal.h"

enum {WATCH_TIME, WATCH_STOP};

typedef struct{
	uint8_t id;
	uint8_t hour;
	uint8_t min;
	uint8_t sec;
	uint16_t msec;
}watch_t;

extern watch_t stopWatch;
extern watch_t timeWatch;

#endif /* AP_INC_MODEL_WATCH_H_ */

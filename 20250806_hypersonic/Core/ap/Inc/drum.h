/*
 * drum.h
 *
 *  Created on: Jul 29, 2025
 *      Author: kccistc
 */

#ifndef AP_INC_DRUM_H_
#define AP_INC_DRUM_H_

#include "stm32f4xx_hal.h"
#include "dfp_mini.h"
#include "distance.h"

#define DRUM_TRIGGER_DISTANCE 55 // DRUM_TRIGGER_DISTANCE cm 이내에서 트리거
#define DRUM_RESET_DISTANCE 75 // DRUM_RESET_DISTANCE cm 밖으로 벗어나야 리셋

extern void send_cmd(uint8_t cmd, uint16_t param);

void Drum_Init(void);
void Drum_CheckDistance(void);

#endif /* AP_INC_DRUM_H_ */

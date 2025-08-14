/*
 * distance.h
 *
 *  Created on: Jul 26, 2025
 *      Author: kccistc
 */

#ifndef AP_INC_DISTANCE_H_
#define AP_INC_DISTANCE_H_

#include "stm32f4xx_hal.h"

// 상태 코드
#define DISTANCE_SUCCESS    1
#define DISTANCE_ERROR      0

// 함수 프로토타입
void Distance_Init(void);
void Distance_SendTrigger1(void);
void Distance_SendTrigger2(void);
void Distance_SendTrigger3(void);
void Distance_SendTrigger4(void);
int Distance_Read1(void);
int Distance_Read2(void);
int Distance_Read3(void);
int Distance_Read4(void);

uint16_t Distance_GetValue1(void);
uint16_t Distance_GetValue2(void);
uint16_t Distance_GetValue3(void);
uint16_t Distance_GetValue4(void);


#endif /* AP_INC_DISTANCE_H_ */

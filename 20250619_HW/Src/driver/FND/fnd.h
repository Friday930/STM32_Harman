/*
 * fnd.h
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#ifndef DRIVER_FND_FND_H_
#define DRIVER_FND_FND_H_

#include <stdint.h>
#include "GPIO.h"
#include "stm32f411xe.h"
#include "SystemClock.h"

typedef struct{
	GPIO_TypeDef *GPIOx;
	uint32_t pinNum;
}FND_TypeDef;

void FND_Init();
uint8_t FND_Font(uint32_t digit);
void FND_WriteSegment(uint8_t font_data);
void FND_SelectDigit(uint8_t digit_pos);
void FND_DisplayNumber(uint32_t number);


#endif /* DRIVER_FND_FND_H_ */

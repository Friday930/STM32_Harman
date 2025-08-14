/*
 * humidity.h
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */

#ifndef AP_INC_HUMIDITY_H_
#define AP_INC_HUMIDITY_H_

#include "stm32f4xx_hal.h"
#include "DHT11.h"

void Humidity_Init();
int Humidity_Read();
uint8_t Humidity_GetTemperature();
uint8_t Humidity_GetHumidity();


#endif /* AP_INC_HUMIDITY_H_ */

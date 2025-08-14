/*
 * Presenter.h
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */

#ifndef AP_PRESENTER_H_
#define AP_PRESENTER_H_

#include "FND.h"
#include "lcd.h"
#include "LedBar.h"

void Presenter_Init();
void Presenter_OutHumidityData(uint8_t temperature, uint8_t humidity);
void Presenter_Excute();


#endif /* AP_PRESENTER_H_ */

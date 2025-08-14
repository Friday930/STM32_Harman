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
void Presenter_OutDistanceData1(uint16_t distance);
void Presenter_OutDistanceData2(uint16_t distance);
void Presenter_OutDistanceData3(uint16_t distance);
void Presenter_OutDistanceData4(uint16_t distance);
void Presenter_Excute();


#endif /* AP_PRESENTER_H_ */

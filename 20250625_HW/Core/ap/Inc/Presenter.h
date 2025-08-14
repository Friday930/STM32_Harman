/*
 * Presenter.h
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */

#ifndef AP_INC_PRESENTER_H_
#define AP_INC_PRESENTER_H_

#include "Model_Watch.h"
#include "FND_prof.h"
#include "lcd.h"
#include "i2c.h"


void Presenter_Init();
void Presenter_OutData(watch_t watchData);
void Presenter_Excute();
void Presenter_LCD(watch_t watchData);

#endif /* AP_INC_PRESENTER_H_ */

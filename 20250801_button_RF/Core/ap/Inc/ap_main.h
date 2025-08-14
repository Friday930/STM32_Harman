/*
 * ap_main.h
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */

#ifndef AP_INC_AP_MAIN_H_
#define AP_INC_AP_MAIN_H_

#include "stm32f4xx_hal.h"
#include "Distance.h"
#include "Controller.h"
#include "Presenter.h"
#include "drum.h"
#include "usart.h"

// 함수 프로토타입
int ap_main(void);
void ap_init(void);

#endif /* AP_INC_AP_MAIN_H_ */

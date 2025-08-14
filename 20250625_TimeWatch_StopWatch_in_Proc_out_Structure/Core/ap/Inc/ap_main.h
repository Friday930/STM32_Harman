#ifndef AP_AP_MAIN_H_
#define AP_AP_MAIN_H_

#include "stm32f4xx_hal.h"
#include "tim.h" //timer Handler
#include "Listener.h"
#include "Controller.h"
#include "Presenter.h"
#include "lcd.h"

void ap_Init();
int ap_main();

#endif /* AP_AP_MAIN_H_ */

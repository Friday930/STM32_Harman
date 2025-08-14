///*
// * ap_main.c
// *
// *  Created on: Jun 19, 2025
// *      Author: kccistc
// */
//
//#include "ap_main.h"
//
//Button_Handler_t hBtnStop;
//Button_Handler_t hBtnRun;
//Button_Handler_t hBtnClear;
//
//typedef enum {STOP, RUN}fnd_state_t;
//
//
//int ap_main(){
//	static uint32_t counter = 0;
//	fnd_state_t fnd_state = STOP;
//	static uint32_t timer = 0;
//
//	while (1){
//		if (Button_GetState(&hBtnClear) == ACT_PUSHED) {
//			counter = 0;
//			fnd_state = STOP;
//			timer = 0;
//		}
//		switch (fnd_state) {
//			case STOP:
//				if (Button_GetState(&hBtnRun) == ACT_PUSHED) {
//					fnd_state = RUN;
//				}
//				FND_DisplayNumber(counter);
//				delay(1);
//				break;
//			case RUN:
//				if (Button_GetState(&hBtnStop) == ACT_PUSHED) {
//					fnd_state = STOP;
//				}
//				timer++;
//				if (timer >= 1000) {
//					counter++;
//					if (counter > 9999) {
//						counter = 0;
//					}
//					timer = 0;
//				}
//				FND_DisplayNumber(counter);
//				delay(1);
//				break;
//
//		}
//	}
//}
//
//void ap_init(){
//	SystemClock_Init(); // 초기화
//	LedBar_Init(); // LED 핀 설정
//	Button_Init(&hBtnRun, GPIOB, 5);
//	Button_Init(&hBtnClear, GPIOB, 3);
//	Button_Init(&hBtnStop, GPIOA, 10);
//}


/*
 * ap_main.c
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

/*
 * ap_main.c
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

/*
 * ap_main.c
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#include "ap_main.h"

Button_Handler_t hBtnStop;
Button_Handler_t hBtnRun;
Button_Handler_t hBtnClear;

typedef enum {STOP, RUN} fnd_state_t;

int ap_main(){
    static uint32_t counter = 0;
    static fnd_state_t fnd_state = STOP;
    static uint32_t last_time = 0;

    while (1){
        // CLEAR 버튼 체크 (어떤 상태에서든 즉시 0으로 리셋)
        if (Button_GetState(&hBtnClear) == ACT_PUSHED) {
            counter = 0;
            fnd_state = STOP;
            last_time = 0;
        }

        switch (fnd_state) {
            case STOP:
                // STOP 상태에서 RUN 버튼 확인
                if (Button_GetState(&hBtnRun) == ACT_PUSHED) {
                    fnd_state = RUN;
                    last_time = 0;
                }
                break;

            case RUN:
                // RUN 상태에서 STOP 버튼 확인
                if (Button_GetState(&hBtnStop) == ACT_PUSHED) {
                    fnd_state = STOP;
                }

                // 카운터 증가 (500ms마다)
                last_time++;
                if (last_time >= 500) {
                    counter++;
                    if (counter > 9999) {
                        counter = 0;
                    }
                    last_time = 0;
                }
                break;
        }

        // FND에 카운터 표시
        FND_DisplayNumber(counter);
        delay(1);
    }
    return 0;
}

void ap_init(){
    SystemClock_Init(); // 시스템 클록 초기화
    FND_Init(); // FND 핀 설정

    // 버튼 초기화
    Button_Init(&hBtnRun, GPIOB, 5);    // RUN 버튼
    Button_Init(&hBtnClear, GPIOB, 3);  // CLEAR 버튼
    Button_Init(&hBtnStop, GPIOA, 10);  // STOP 버튼
}

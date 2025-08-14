///*
// * fnd.c
// *
// *  Created on: Jun 19, 2025
// *      Author: kccistc
// */
//
//
//#include "fnd.h"
//
//
//FND_TypeDef fnd_comm[4] = {
//	{GPIOC, 8},
//	{GPIOC, 6},
//	{GPIOC, 5},
//	{GPIOA, 12}
//};
//
//FND_TypeDef fnd_font[8] = {
//	{GPIOA, 11},
//	{GPIOB, 12},
//	{GPIOB, 2},
//	{GPIOB, 1},
//	{GPIOB, 15},
//	{GPIOB, 14},
//	{GPIOB, 13},
//	{GPIOC, 4}
//};
//
//void FND_Init(){
//	// D1 ~ D4
//	GPIO_Init(GPIOC, 8, OUTPUT);
//	GPIO_Init(GPIOC, 6, OUTPUT);
//	GPIO_Init(GPIOC, 5, OUTPUT);
//	GPIO_Init(GPIOA, 12, OUTPUT);
//	// A ~ G
//	GPIO_Init(GPIOA, 11, OUTPUT);
//	GPIO_Init(GPIOB, 12, OUTPUT);
//	GPIO_Init(GPIOB, 2, OUTPUT);
//	GPIO_Init(GPIOB, 1, OUTPUT);
//	GPIO_Init(GPIOB, 15, OUTPUT);
//	GPIO_Init(GPIOB, 14, OUTPUT);
//	GPIO_Init(GPIOB, 13, OUTPUT);
//	// DP
//	GPIO_Init(GPIOC, 4, OUTPUT);
//}
//
//uint8_t FND_Font(uint32_t digit){
//	uint8_t font_data;
//
//	switch (digit) {
//		case 0: font_data = 0xc0; break;
//		case 1: font_data = 0xf9; break;
//		case 2: font_data = 0xa4; break;
//		case 3: font_data = 0xb0; break;
//		case 4: font_data = 0x99; break;
//		case 5: font_data = 0x92; break;
//		case 6: font_data = 0x82; break;
//		case 7: font_data = 0xf8; break;
//		case 8: font_data = 0x80; break;
//		case 9: font_data = 0x90; break;
//		case 10: font_data = 0x88; break;
//		case 11: font_data = 0x83; break;
//		case 12: font_data = 0xc6; break;
//		case 13: font_data = 0xa1; break;
//		case 14: font_data = 0x7f; break;
//		case 15: font_data = 0xff; break;
//	}
//
//	return font_data;
//}
//
//void FND_WriteSegment(uint8_t font_data){
//	for (int i = 0; i < 8; ++i) {
//		if (font_data & (1 << i)) {
//			GPIO_WritePin(fnd_font[i].GPIOx, fnd_font[i].pinNum, PIN_RESET);
//		} else {
//			GPIO_WritePin(fnd_font[i].GPIOx, fnd_font[i].pinNum, PIN_SET);
//		}
//	}
//}
//
//void FND_SelectDigit(uint8_t digit_pos){
//	for (int i = 0; i < 4; i++) {
//		GPIO_WritePin(fnd_comm[i].GPIOx, fnd_comm[i].pinNum, PIN_SET);
//	}
//
//	if(digit_pos < 4){
//	    GPIO_WritePin(fnd_comm[digit_pos].GPIOx, fnd_comm[digit_pos].pinNum, PIN_RESET);
//	}
//}
//
//void FND_DisplayNumber(uint32_t number){
//	uint8_t digit[4];
//
//	digit[0] = number % 10;
//	digit[1] = (number / 10) % 10;
//	digit[2] = (number / 100) % 10;
//	digit[3] = (number / 1000) % 10;
//
//	for (int i = 0; i < 4; i++) {
//		FND_SelectDigit(i);
//		FND_WriteSegment(digit[i]);
//		delay(2);
//	}
//}
/*
 * fnd.c - 수정된 버전 (카운터용)
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

/*
 * fnd.c - 수정된 버전 (카운터용)
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#include "fnd.h"

// 7-Segment Display 공통 핀 (D1~D4)
FND_TypeDef fnd_comm[4] = {
    {GPIOC, 8},   // D1
    {GPIOC, 6},   // D2
    {GPIOC, 5},   // D3
    {GPIOA, 12}   // D4
};

// 7-Segment Display 세그먼트 핀 (A~G, DP)
FND_TypeDef fnd_font[8] = {
    {GPIOA, 11},  // A
    {GPIOB, 12},  // B
    {GPIOB, 2},   // C
    {GPIOB, 1},   // D
    {GPIOB, 15},  // E
    {GPIOB, 14},  // F
    {GPIOB, 13},  // G
    {GPIOC, 4}    // DP
};

void FND_Init(){
    // 공통 핀 초기화 (D1 ~ D4)
    GPIO_Init(GPIOC, 8, OUTPUT);
    GPIO_Init(GPIOC, 6, OUTPUT);
    GPIO_Init(GPIOC, 5, OUTPUT);
    GPIO_Init(GPIOA, 12, OUTPUT);

    // 세그먼트 핀 초기화 (A ~ G, DP)
    GPIO_Init(GPIOA, 11, OUTPUT);
    GPIO_Init(GPIOB, 12, OUTPUT);
    GPIO_Init(GPIOB, 2, OUTPUT);
    GPIO_Init(GPIOB, 1, OUTPUT);
    GPIO_Init(GPIOB, 15, OUTPUT);
    GPIO_Init(GPIOB, 14, OUTPUT);
    GPIO_Init(GPIOB, 13, OUTPUT);
    GPIO_Init(GPIOC, 4, OUTPUT);

    // 초기 상태: 모든 자릿수 끄기
    for(int i = 0; i < 4; i++){
        GPIO_WritePin(fnd_comm[i].GPIOx, fnd_comm[i].pinNum, PIN_SET);
    }
}

uint8_t FND_Font(uint32_t digit){
    uint8_t font_data;

    // Common Anode 방식: 0=켜기, 1=끄기
    switch (digit) {
        case 0: font_data = 0x3F; break; // 0: ABCDEF 켜기
        case 1: font_data = 0x06; break; // 1: BC 켜기
        case 2: font_data = 0x5B; break; // 2: ABDEG 켜기
        case 3: font_data = 0x4F; break; // 3: ABCDG 켜기
        case 4: font_data = 0x66; break; // 4: BCFG 켜기
        case 5: font_data = 0x6D; break; // 5: ACDFG 켜기
        case 6: font_data = 0x7D; break; // 6: ACDEFG 켜기
        case 7: font_data = 0x07; break; // 7: ABC 켜기
        case 8: font_data = 0x7F; break; // 8: ABCDEFG 켜기
        case 9: font_data = 0x6F; break; // 9: ABCDFG 켜기
        default: font_data = 0x00; break; // 빈 화면
    }

    return font_data;
}

void FND_DisplayNumber(uint32_t number){
    uint8_t digits[4];

    // 숫자를 각 자리수로 분리 (순서 수정)
    digits[0] = (number / 1000) % 10;  // 1000의 자리 -> 1번째 자릿수
    digits[1] = (number / 100) % 10;   // 100의 자리 -> 2번째 자릿수
    digits[2] = (number / 10) % 10;    // 10의 자리 -> 3번째 자릿수
    digits[3] = number % 10;           // 1의 자리 -> 4번째 자릿수

    // 4자리를 순차적으로 표시
    for(int digit = 0; digit < 4; digit++){

        // 모든 자릿수 끄기
        GPIO_WritePin(GPIOC, 8, PIN_SET);
        GPIO_WritePin(GPIOC, 6, PIN_SET);
        GPIO_WritePin(GPIOC, 5, PIN_SET);
        GPIO_WritePin(GPIOA, 12, PIN_SET);

        // 블랭킹 시간 (완전히 꺼진 상태 유지)
        for(volatile int j = 0; j < 30; j++);

        // 현재 자릿수만 켜기
        switch(digit){
            case 0: GPIO_WritePin(GPIOC, 8, PIN_RESET); break;   // D1 (천의 자리)
            case 1: GPIO_WritePin(GPIOC, 6, PIN_RESET); break;   // D2 (백의 자리)
            case 2: GPIO_WritePin(GPIOC, 5, PIN_RESET); break;   // D3 (십의 자리)
            case 3: GPIO_WritePin(GPIOA, 12, PIN_RESET); break;  // D4 (일의 자리)
        }

        // 해당 숫자의 세그먼트 패턴 출력
        uint8_t pattern = FND_Font(digits[digit]);

        GPIO_WritePin(GPIOA, 11, (pattern & 0x01) ? PIN_RESET : PIN_SET); // A
        GPIO_WritePin(GPIOB, 12, (pattern & 0x02) ? PIN_RESET : PIN_SET); // B
        GPIO_WritePin(GPIOB, 2,  (pattern & 0x04) ? PIN_RESET : PIN_SET); // C
        GPIO_WritePin(GPIOB, 1,  (pattern & 0x08) ? PIN_RESET : PIN_SET); // D
        GPIO_WritePin(GPIOB, 15, (pattern & 0x10) ? PIN_RESET : PIN_SET); // E
        GPIO_WritePin(GPIOB, 14, (pattern & 0x20) ? PIN_RESET : PIN_SET); // F
        GPIO_WritePin(GPIOB, 13, (pattern & 0x40) ? PIN_RESET : PIN_SET); // G
        GPIO_WritePin(GPIOC, 4, PIN_SET); // DP 끄기

        // 표시 시간 (줄임)
        for(volatile int i = 0; i < 80; i++);
    }
}

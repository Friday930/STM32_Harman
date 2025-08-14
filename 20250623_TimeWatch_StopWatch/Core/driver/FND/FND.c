/*
 * FND.c
 *
 *  Created on: Jun 20, 2025
 *      Author: kccistc
 */

#include "FND.h"

enum {DIGIT_1, DIGIT_10, DIGIT_100, DIGIT_1000};

typedef struct {
	GPIO_TypeDef *GPIOx;
	uint32_t pinNum;
}FND_TypeDef;

FND_TypeDef fndDigitCom[4] = {
		{GPIOA, GPIO_PIN_12},
		{GPIOC, GPIO_PIN_5},
		{GPIOC, GPIO_PIN_6},
		{GPIOC, GPIO_PIN_8}
};

FND_TypeDef fndPin[8] = {
		{GPIOA, GPIO_PIN_11},
		{GPIOB, GPIO_PIN_12},
		{GPIOB, GPIO_PIN_2},
		{GPIOB, GPIO_PIN_1},
		{GPIOB, GPIO_PIN_15},
		{GPIOB, GPIO_PIN_14},
		{GPIOB, GPIO_PIN_13},
		{GPIOC, GPIO_PIN_4}
};

//static void FND_DispOff(int fndPos);
static void FND_DispOffAll();
static void FND_DispOn(int fndPos);
static void FND_DispDigit(uint16_t digit);

static uint16_t fndDispNum = 0; // fnd main data

//void FND_Init(){
//	for (int i = 0; i < 4; i++) {
//		GPIO_Init(fndDigitCom[i].GPIOx, fndDigitCom[i].pinNum, OUTPUT);
//	}
//	for (int i = 0; i < 8; i++) {
//		GPIO_Init(fndPin[i].GPIOx, fndPin[i].pinNum, OUTPUT);
//	}
//}

// write fndDispNum
void FND_WriteData(uint16_t data){
	fndDispNum = data;
}

// read fndDispNum
uint16_t FND_ReadData(){
	return fndDispNum;
}

// display fndDispNum
void FND_DispData(){
	static int digitPos = 0;
	// print one digit when interrupt occur
	digitPos = (digitPos + 1) % 4;

	switch (digitPos) {
	case DIGIT_1:
		FND_DispOffAll();
		FND_DispDigit(fndDispNum%10);
		FND_DispOn(digitPos);
		break;
	case DIGIT_10:
		FND_DispOffAll();
		FND_DispDigit(fndDispNum/10%10);
		FND_DispOn(digitPos);
		break;
	case DIGIT_100:
		FND_DispOffAll();
		FND_DispDigit(fndDispNum/100%10);
		FND_DispOn(digitPos);
		break;
	case DIGIT_1000:
		FND_DispOffAll();
		FND_DispDigit(fndDispNum/1000%10);
		FND_DispOn(digitPos);
		break;
	default:
		break;
	}
}

//void FND_DispOff(int fndPos){
//	// GPIO_Write(GPIOx, Pin, SET);
////	HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState)
//	HAL_GPIO_WritePin(fndDigitCom[fndPos].GPIOx, fndDigitCom[fndPos].pinNum, SET);
//}

void FND_DispOn(int fndPos){
	// GPIO_Write(GPIOx, Pin, RESET);
	HAL_GPIO_WritePin(fndDigitCom[fndPos].GPIOx, fndDigitCom[fndPos].pinNum, SET);
}

void FND_DispOffAll(){
	for (int i = 0; i < 4; i++) {
		HAL_GPIO_WritePin(fndDigitCom[i].GPIOx, fndDigitCom[i].pinNum, RESET);
	}
}

void FND_DispDigit(uint16_t digit){
	const uint8_t segFont[10] = {
			// 0 ~ 9
			0x3F,
			0x06,
			0x5B,
			0x4F,
			0x66,
			0x6D,
			0x7D,
			0x07,
			0x7F,
			0x6F
	};

	for (int i = 0; i < 8; i++) {
		if (!(segFont[digit] & (1 << i))) {
			HAL_GPIO_WritePin(fndPin[i].GPIOx, fndPin[i].pinNum, SET);
		} else {
			HAL_GPIO_WritePin(fndPin[i].GPIOx, fndPin[i].pinNum, RESET);
		}
	}
}

/*
 * Clock.c
 *
 *  Created on: Jun 20, 2025
 *      Author: kccistc
 */

#include "Clock.h"

enum {DIGIT_MIN_1, DIGIT_MIN_10, DIGIT_HOUR_1, DIGIT_HOUR_10};

typedef struct{
	GPIO_TypeDef *GPIOx;
	uint32_t pinNum;
}Clock_TypeDef;

Clock_TypeDef clkDigitCom[4] = {
		{GPIOA, 12},
		{GPIOC, 5},
		{GPIOC, 6},
		{GPIOC, 8}
};

Clock_TypeDef clkPin[8] = {
		{GPIOA, 11},
		{GPIOB, 12},
		{GPIOB, 2},
		{GPIOB, 1},
		{GPIOB, 15},
		{GPIOB, 14},
		{GPIOB, 13},
		{GPIOC, 4}
};

//static void FND_DispOff(int fndPos);
static void Clock_DispOffAll();
static void Clock_DispOn(int fndPos);
static void Clock_DispDigit(uint16_t digit);

static uint16_t clkDispNum = 0; // fnd main data

void FND_Init(){
	for (int i = 0; i < 4; i++) {
		GPIO_Init(fndDigitCom[i].GPIOx, fndDigitCom[i].pinNum, OUTPUT);
	}
	for (int i = 0; i < 8; i++) {
		GPIO_Init(fndPin[i].GPIOx, fndPin[i].pinNum, OUTPUT);
	}
}

// write fndDispNum
void Clock_WriteData(uint16_t data){
	clkDispNum = data;
}

// read fndDispNum
uint16_t Clock_ReadData(){
	return clkDispNum;
}

// display fndDispNum
void Clock_DispData(){
	static int digitPos = 0;
	// print one digit when interrupt occur
	digitPos = (digitPos + 1) % 4;

	switch (digitPos) {
	case DIGIT_MIN_1:
		FND_DispOffAll();
		FND_DispDigit(clkDispNum%10);
		FND_DispOn(digitPos);
		break;
	case DIGIT_MIN_10:
		FND_DispOffAll();
		FND_DispDigit(clkDispNum/10%10);
		FND_DispOn(digitPos);
		break;
	case DIGIT_HOUR_1:
		FND_DispOffAll();
		FND_DispDigit(clkDispNum/100%10);
		FND_DispOn(digitPos);
		break;
	case DIGIT_HOUR_10:
		FND_DispOffAll();
		FND_DispDigit(clkDispNum/1000%10);
		FND_DispOn(digitPos);
		break;
	default:
		break;
	}
}

void Clock_DispOn(int fndPos){
	// GPIO_Write(GPIOx, Pin, RESET);
	GPIO_WritePin(clkDigitCom[fndPos].GPIOx, clkDigitCom[fndPos].pinNum, PIN_SET);
}

void Clock_DispOffAll(){
	for (int i = 0; i < 4; i++) {
		GPIO_WritePin(clkDigitCom[i].GPIOx, clkDigitCom[i].pinNum, PIN_RESET);
	}
}

void Clock_DispDigit(uint16_t digit){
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
			GPIO_WritePin(clkPin[i].GPIOx, clkPin[i].pinNum, PIN_SET);
		} else {
			GPIO_WritePin(clkPin[i].GPIOx, clkPin[i].pinNum, PIN_RESET);
		}
	}
}

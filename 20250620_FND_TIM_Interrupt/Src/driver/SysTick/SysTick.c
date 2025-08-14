/*
 * SysTick.c
 *
 *  Created on: Jun 20, 2025
 *      Author: kccistc
 */

#include "SysTick.h"

TIM_TypeDef *hTickTim;
static uint32_t tick = 0;

//void SysTick_Init(TIM_TypeDef *TIMx){
//	hTickTim = TIMx;
//}

uint32_t getTick(){
	return tick;
}

void incTick(){
	tick++;
}

void SysTick_Start(){
	hTickTim->CR1 |= (1U << 0);
}

void SysTick_Stop(){
	hTickTim->CR1 &= ~(1U << 0);
}

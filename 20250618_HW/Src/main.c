#include <stdint.h>
#include "stm32f411xe.h"
#include "GPIO.h"
#include "LedBar.h"

void delay(int);

int main(void)
{

	RCC->AHB1ENR |= (0b111U << 0);

	GPIO_Init(GPIOA, 0, OUTPUT);
	GPIO_Init(GPIOA, 1, OUTPUT);
	GPIO_Init(GPIOA, 4, OUTPUT);
	GPIO_Init(GPIOB, 0, OUTPUT);
	GPIO_Init(GPIOC, 0, OUTPUT);
	GPIO_Init(GPIOC, 1, OUTPUT);
	GPIO_Init(GPIOC, 2, OUTPUT);
	GPIO_Init(GPIOC, 3, OUTPUT);
	GPIO_Init(GPIOC, 13, INPUT);

	uint8_t data = 1;

	uint8_t button_prev = 1;
	uint8_t direction = 0;

	while(1){

		LedBar_Write(data);

		if (direction) {
			data = (data << 1) | (data >> 7);
		} else {
			data = (data << 7) | (data >> 1);
		}
		delay(100000);

		uint8_t button_now = GPIO_ReadPin(GPIOC, 13);
		if (button_prev == 1 && button_now == 0) {
			direction = ~direction;
		}
		button_prev = button_now;
	}
}

void delay(int time){
	for (int i = 0; i < time; i++){}
}


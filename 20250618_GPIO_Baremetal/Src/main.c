#include <stdint.h>
#include "stm32f411xe.h"
#include "GPIO.h"
#include "LedBar.h"

//#define PERIPH_BASE			(0x40000000UL)// UL : Unsigned Long -> Unsigned 4 Byte
//
//#define APB1PERIPH_OFFSET	(0x00000UL)
//#define APB2PERIPH_OFFSET	(0x10000UL)
//#define AHB1PERIPH_OFFSET	(0x20000UL)
//
//#define APB1PERIPH_BASE		(PERIPH_BASE + APB1PERIPH_OFFSET)
//#define APB2PERIPH_BASE		(PERIPH_BASE + APB2PERIPH_OFFSET)
//#define AHB1PERIPH_BASE		(PERIPH_BASE + AHB1PERIPH_OFFSET)
//
//#define GPIOA_OFFSET		(0x0000UL)
//#define GPIOB_OFFSET		(0x0400UL)
//#define GPIOC_OFFSET		(0x0800UL)
//#define GPIOD_OFFSET		(0x0C00UL)
//#define RCC_OFFSET			(0x3800UL)
//
//#define GPIOA_BASE			(AHB1PERIPH_BASE + GPIOA_OFFSET)
//#define GPIOB_BASE			(AHB1PERIPH_BASE + GPIOB_OFFSET)
//#define GPIOC_BASE			(AHB1PERIPH_BASE + GPIOC_OFFSET)
//#define GPIOD_BASE			(AHB1PERIPH_BASE + GPIOD_OFFSET)
//#define RCC_BASE			(AHB1PERIPH_BASE + RCC_OFFSET)

//#define GPIOA_MODER			*(volatile uint32_t *)(GPIOA_BASE + 0x00)
//#define GPIOA_OTYPER		*(volatile uint32_t *)(GPIOA_BASE + 0x04)
//#define GPIOA_OSPEEDR		*(volatile uint32_t *)(GPIOA_BASE + 0x08)
//#define GPIOA_PUPDR			*(volatile uint32_t *)(GPIOA_BASE + 0x0C)
//#define GPIOA_IDR			*(volatile uint32_t *)(GPIOA_BASE + 0x10)
//#define GPIOA_ODR			*(volatile uint32_t *)(GPIOA_BASE + 0x14)
//#define GPIOA_BSRR			*(volatile uint32_t *)(GPIOA_BASE + 0x18)
//#define GPIOA_LCKR			*(volatile uint32_t *)(GPIOA_BASE + 0x1C)
//#define GPIOA_AFRL			*(volatile uint32_t *)(GPIOA_BASE + 0x20)
//#define GPIOA_AFRH			*(volatile uint32_t *)(GPIOA_BASE + 0x24)
//
//#define GPIOB_MODER			*(volatile uint32_t *)(GPIOB_BASE + 0x00)
//#define GPIOB_OTYPER		*(volatile uint32_t *)(GPIOB_BASE + 0x04)
//#define GPIOB_OSPEEDR		*(volatile uint32_t *)(GPIOB_BASE + 0x08)
//#define GPIOB_PUPDR			*(volatile uint32_t *)(GPIOB_BASE + 0x0C)
//#define GPIOB_IDR			*(volatile uint32_t *)(GPIOB_BASE + 0x10)
//#define GPIOB_ODR			*(volatile uint32_t *)(GPIOB_BASE + 0x14)
//#define GPIOB_BSRR			*(volatile uint32_t *)(GPIOB_BASE + 0x18)
//#define GPIOB_LCKR			*(volatile uint32_t *)(GPIOB_BASE + 0x1C)
//#define GPIOB_AFRL			*(volatile uint32_t *)(GPIOB_BASE + 0x20)
//#define GPIOB_AFRH			*(volatile uint32_t *)(GPIOB_BASE + 0x24)

//typedef struct {
//	volatile uint32_t MODER;
//	volatile uint32_t OTYPER;
//	volatile uint32_t OSPEEDR;
//	volatile uint32_t PUPDR;
//	volatile uint32_t IDR;
//	volatile uint32_t ODR;
//	volatile uint32_t BSRR;
//	volatile uint32_t LCKR;
//	volatile uint32_t AFR[2]; // AFRL, AFRH 2 Byte
//} GPIO_TypeDef;

//#define GPIOA 				((GPIO_TypeDef *)(GPIOA_BASE))
//#define GPIOB 				((GPIO_TypeDef *)(GPIOB_BASE))
//#define GPIOC 				((GPIO_TypeDef *)(GPIOC_BASE))
//#define RCC					((RCC_TypeDef *)(RCC_BASE))
//
//#define RCC_AHB1ENR			*(volatile uint32_t *)0x40023830

void delay(int);

int main(void)
{
//	RCC_AHB1ENR |= (1U << 0);
	RCC->AHB1ENR |= (0b111U << 0);
//	GPIOA_MODER |= (1U << 10);
//	GPIOA_MODER &= ~(1U << 11);

//	GPIOA->MODER |= (1U << 10);
//	GPIOA->MODER &= ~(1U << 11);
//	GPIO_Init(GPIOA, 5, OUTPUT);

	GPIO_Init(GPIOA, 0, OUTPUT);
	GPIO_Init(GPIOA, 1, OUTPUT);
	GPIO_Init(GPIOA, 4, OUTPUT);
	GPIO_Init(GPIOB, 0, OUTPUT);
	GPIO_Init(GPIOC, 0, OUTPUT);
	GPIO_Init(GPIOC, 1, OUTPUT);
	GPIO_Init(GPIOC, 2, OUTPUT);
	GPIO_Init(GPIOC, 3, OUTPUT);

	uint8_t data = 1;

	while(1){
//		GPIOA_ODR |= (1U << 5);
//		GPIOA->ODR |= (1U << 5);

//		GPIO_WritePin(GPIOA, 5, PIN_SET);
//		GPIO_Toggle(GPIOA, 5);
//		GPIO_WritePin(GPIOA, 0, PIN_SET);
//		GPIO_WritePin(GPIOA, 1, PIN_SET);
//		GPIO_WritePin(GPIOA, 4, PIN_SET);
//		GPIO_WritePin(GPIOB, 0, PIN_SET);
//		GPIO_WritePin(GPIOC, 0, PIN_SET);
//		GPIO_WritePin(GPIOC, 1, PIN_SET);
//		GPIO_WritePin(GPIOC, 2, PIN_SET);
//		GPIO_WritePin(GPIOC, 3, PIN_SET);
//		delay(1000000);


//		GPIOA_ODR &= ~(1U << 5);
//		GPIOA->ODR &= ~(1U << 5);

//		GPIO_WritePin(GPIOA, 5, PIN_RESET);
//		GPIO_WritePin(GPIOA, 0, PIN_RESET);
//		GPIO_WritePin(GPIOA, 1, PIN_RESET);
//		GPIO_WritePin(GPIOA, 4, PIN_RESET);
//		GPIO_WritePin(GPIOB, 0, PIN_RESET);
//		GPIO_WritePin(GPIOC, 0, PIN_RESET);
//		GPIO_WritePin(GPIOC, 1, PIN_RESET);
//		GPIO_WritePin(GPIOC, 2, PIN_RESET);
//		GPIO_WritePin(GPIOC, 3, PIN_RESET);
//		delay(1000000);
//		LedBar_Write(0xaa);
		LedBar_Write(data);
		delay(1000000);
		data = (data << 1) | (data >> 7);
//		LedBar_Write(0x55);
//		delay(1000000);
	}
}

void delay(int time){
	for (int i = 0; i < time; i++){}
}

/*
int main(void)
{
	// 1. Enable clock access to GPIOA
 *(volatile uint32_t *)0x40023830 |= (1U << 0); // 0x40023830 : RCC_AHB1 Enable Register(RCC_AHB1ENR)
	// 2. Set PA5 as output pin
 *(volatile uint32_t *)0x40020000 |= (1U << 10); // GPIOA_Mode Register(GPIOA_MODER) output mode
 *(volatile uint32_t *)0x40020000 &= ~(1U << 11); // GPIOA_Mode Register(GPIOA_MODER) output mode

	while(1)
	{
		// 3. Set PA5 HIGH
 *(volatile uint32_t *)0x40020014 |= (1U << 5);
		for (int i = 0; i < 100000; i++){}
		// 4. Set PA5 LOW
 *(volatile uint32_t *)0x40020014 &= ~(1U << 5);
		for (int i = 0; i < 100000; i++){}
	}
}
 */

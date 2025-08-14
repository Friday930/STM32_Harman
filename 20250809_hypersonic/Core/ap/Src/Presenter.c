/*
 * Presenter.c
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */


#include "Presenter.h"
#include <string.h>
#include <stdio.h>
#include "usart.h"

static void Presenter_DispDistance1();
static void Presenter_DispLcdDistance1();
static void Presenter_DispMonitorDistance1();
static void Presenter_DispDistance2();
static void Presenter_DispLcdDistance2();
static void Presenter_DispMonitorDistance2();
static void Presenter_DispDistance3();
static void Presenter_DispLcdDistance3();
static void Presenter_DispMonitorDistance3();
static void Presenter_DispDistance4();
static void Presenter_DispLcdDistance4();
static void Presenter_DispMonitorDistance4();

static uint16_t distance1 = 0, distance2 = 0, distance3 = 0, distance4 = 0;

void Presenter_Init()
{
	// LCD_Init(&hi2c1);
}

void Presenter_OutDistanceData1(uint16_t dist)
{
	distance1 = dist;
}

void Presenter_OutDistanceData2(uint16_t dist)
{
	distance2 = dist;
}

void Presenter_OutDistanceData3(uint16_t dist)
{
	distance3 = dist;
}

void Presenter_OutDistanceData4(uint16_t dist)
{
	distance4 = dist;
}

void Presenter_Excute()
{
	 // 거리 데이터 표시
	Presenter_DispDistance1();
	Presenter_DispDistance2();
	Presenter_DispDistance3();
	Presenter_DispDistance4();
}

static void Presenter_DispDistance1()
{
	// Presenter_DispLcdDistance1();
	Presenter_DispMonitorDistance1();
}

static void Presenter_DispDistance2()
{
	// Presenter_DispLcdDistance2();
	Presenter_DispMonitorDistance2();
}

static void Presenter_DispLcdDistance1()
{
	// char dist_str[16];

	// sprintf(dist_str, "D1: %3dcm ", distance1);
	// LCD_writeStringXY(0, 0, dist_str);
}

static void Presenter_DispLcdDistance2()
{
	// char dist_str[16];

	// sprintf(dist_str, "D2: %3dcm ", distance2);
	// LCD_writeStringXY(1, 0, dist_str);
}

static void Presenter_DispMonitorDistance1()
{
	char str[50];
	sprintf(str,"D1: %d cm\n", distance1);
	// HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);  // UART만 주석처리
}

static void Presenter_DispMonitorDistance2()
{
	char str[50];
	sprintf(str,"D2: %d cm\n", distance2);
	// HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);  // UART만 주석처리
}

static void Presenter_DispDistance3()
{
	// Presenter_DispLcdDistance3();
	Presenter_DispMonitorDistance3();
}

static void Presenter_DispDistance4()
{
	// Presenter_DispLcdDistance4();
	Presenter_DispMonitorDistance4();
}

static void Presenter_DispLcdDistance3()
{
	// char dist_str[16];

	// sprintf(dist_str, "D3: %3dcm ", distance3);
	// LCD_writeStringXY(0, 1, dist_str);
}

static void Presenter_DispLcdDistance4()
{
	// char dist_str[16];

	// sprintf(dist_str, "D4: %3dcm ", distance4);
	// LCD_writeStringXY(1, 1, dist_str);
}

static void Presenter_DispMonitorDistance3()
{
	char str[50];
	sprintf(str,"D3: %d cm\n", distance3);
	// HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);  // UART만 주석처리
}

static void Presenter_DispMonitorDistance4()
{
	char str[50];
	sprintf(str,"D4: %d cm\n", distance4);
	// HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);  // UART만 주석처리
}

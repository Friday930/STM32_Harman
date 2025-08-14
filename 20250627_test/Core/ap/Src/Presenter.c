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

static void Presenter_DispHumidity();
static void Presenter_DispLcdHumidity();
static void Presenter_DispMonitorHumidity();

static uint8_t temperature = 0;
static uint8_t humidity = 0;

void Presenter_Init()
{
    LCD_Init(&hi2c1);
}

void Presenter_OutHumidityData(uint8_t temp, uint8_t humi)
{
    temperature = temp;
    humidity = humi;
}

void Presenter_Excute()
{
    // 습도 데이터 표시
    Presenter_DispHumidity();
}

static void Presenter_DispHumidity()
{
    Presenter_DispLcdHumidity();
    Presenter_DispMonitorHumidity();
}

static void Presenter_DispLcdHumidity()
{
    char temp_str[16];
    char humi_str[16];

    sprintf(temp_str, "Temp: %2d C     ", temperature);
    sprintf(humi_str, "Humi: %2d %%     ", humidity);

    LCD_writeStringXY(0, 0, temp_str);
    LCD_writeStringXY(1, 0, humi_str);
}

static void Presenter_DispMonitorHumidity()
{
    char str[50];
    sprintf(str,"Humidity : Temp=%d°C, Humi=%d%%\n", temperature, humidity);
    HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

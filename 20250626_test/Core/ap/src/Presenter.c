/*
 * Presenter.c
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */
/*
 * Presenter.c
 *
 * Created on: Jun 24, 2025
 * Author: rhoblack
 */
#include "Presenter.h"
#include <string.h>
#include <stdio.h>
#include "usart.h"

static void Presenter_DispTimeWatch(watch_t watchData);
static void Presenter_DispStopWatch(watch_t watchData);
static void Presenter_DispHumidity();
static void Presenter_DispFndTimeWatch(watch_t watchData);
static void Presenter_DispFndStopWatch(watch_t watchData);
static void Presenter_DispMonitorTimeWatch(watch_t watchData);
static void Presenter_DispMonitorStopWatch(watch_t watchData);
static void Presenter_DispLcdHumidity();
static void Presenter_DispMonitorHumidity();

static watch_t dispData = {TIME_WATCH, 12, 0, 0, 0};
static uint8_t temperature = 0;
static uint8_t humidity = 0;

void Presenter_Init()
{
    LCD_Init(&hi2c1);
}

void Presenter_OutData(watch_t watchData)
{
    memcpy(&dispData, &watchData, sizeof(watch_t));
}

void Presenter_OutHumidityData(uint8_t temp, uint8_t humi)
{
    temperature = temp;
    humidity = humi;
}

void Presenter_Excute()
{
    if (dispData.id == TIME_WATCH){
        Presenter_DispTimeWatch(dispData);
    }
    else { // STOP_WATCH
        Presenter_DispStopWatch(dispData);
    }

    // 습도 데이터 표시
    Presenter_DispHumidity();
}

static void Presenter_DispTimeWatch(watch_t watchData)
{
    Presenter_DispFndTimeWatch(watchData);
    Presenter_DispMonitorTimeWatch(watchData);
}

static void Presenter_DispStopWatch(watch_t watchData)
{
    Presenter_DispFndStopWatch(watchData);
    Presenter_DispMonitorStopWatch(watchData);
}

static void Presenter_DispHumidity()
{
    Presenter_DispLcdHumidity();
    Presenter_DispMonitorHumidity();
}

static void Presenter_DispFndTimeWatch(watch_t watchData)
{
    FND_WriteData(watchData.hour*100 + watchData.min);

    FND_WriteDp(FND_DP_1000|FND_DP_10|FND_DP_1, FND_DP_OFF);

    if (watchData.msec < 500) {
        FND_WriteDp(FND_DP_100, FND_DP_ON);
    }
    else {
        FND_WriteDp(FND_DP_100, FND_DP_OFF);
    }
}

static void Presenter_DispFndStopWatch(watch_t watchData)
{
    FND_WriteData((watchData.min % 10 * 1000) + (watchData.sec * 10) + (watchData.msec/100));

    FND_WriteDp(FND_DP_100|FND_DP_1, FND_DP_OFF);

    if (watchData.msec%100 < 50) {
        FND_WriteDp(FND_DP_10, FND_DP_ON);
    }
    else {
        FND_WriteDp(FND_DP_10, FND_DP_OFF);
    }

    if (watchData.msec < 500) {
        FND_WriteDp(FND_DP_1000, FND_DP_ON);
    }
    else {
        FND_WriteDp(FND_DP_1000, FND_DP_OFF);
    }
}

static void Presenter_DispLcdHumidity()
{
    char temp_str[16];
    char humi_str[16];

    sprintf(temp_str, "Temp: %2d\n", temperature);
    sprintf(humi_str, "Humi: %2d", humidity);

    LCD_writeStringXY(0, 0, temp_str);
    LCD_writeStringXY(1, 0, humi_str);
}

static void Presenter_DispMonitorTimeWatch(watch_t watchData)
{
    char str[50];
    sprintf(str,"Time Watch : %02d:%02d:%02d.%03d\n", watchData.hour, watchData.min, watchData.sec, watchData.msec);
    HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

static void Presenter_DispMonitorStopWatch(watch_t watchData)
{
    char str[50];
    sprintf(str,"Stop Watch : %02d:%02d:%02d.%03d\n", watchData.hour, watchData.min, watchData.sec, watchData.msec);
    HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

static void Presenter_DispMonitorHumidity()
{
    char str[50];
    sprintf(str,"Humidity : Temp=%d°C, Humi=%d%%\n", temperature, humidity);
    HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

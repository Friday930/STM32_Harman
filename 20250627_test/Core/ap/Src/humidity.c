/*
 * humidity.c
 *
 *  Created on: Jun 27, 2025
 *      Author: kccistc
 */

#include "humidity.h"

static DHT11_Dev dht_11;

extern TIM_HandleTypeDef htim2;

void Humidity_Init(){
	DHT11_init(&dht_11, GPIOA, GPIO_PIN_9, &htim2);
}

int Humidity_Read(){
	int result = DHT11_read(&dht_11);

	return result;
}

uint8_t Humidity_GetTemperature(){
	return dht_11.temperature;
}

uint8_t Humidity_GetHumidity(){
	return dht_11.humidity;
}

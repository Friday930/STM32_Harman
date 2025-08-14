/*
 * Controller.h
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */

#ifndef AP_CONTROLLER_H_
#define AP_CONTROLLER_H_

#include "Humidity.h"

enum {NO_CONTROL, HUMIDITY_READ};
enum {HUMIDITY_NO_ACT, HUMIDITY_ACT};

typedef struct {
    int id;
    int data;
} inputData_TypeDef;

void Controller_SetInputData(inputData_TypeDef inputData);
void Controller_Excute();

#endif /* AP_CONTROLLER_H_ */

/*
 * Controller.h
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */

#ifndef AP_CONTROLLER_H_
#define AP_CONTROLLER_H_

#include "Distance.h"

enum {NO_CONTROL, DISTANCE_READ};
enum {DISTANCE_NO_ACT, DISTANCE_ACT};

typedef struct {
    int id;
    int data;
} inputData_TypeDef;

void Controller_SetInputData(inputData_TypeDef inputData);
void Controller_Excute();

#endif /* AP_CONTROLLER_H_ */

/*
 * MSTask.h
 *
 *  Created on: Apr 26, 2026
 *      Author: Payam Ghasemi
 */

#ifndef INC_MSTASK_H_
#define INC_MSTASK_H_


#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "gpio.h"
#include "MainTask.h"
#include <stdlib.h>
#include "cmsis_gcc.h"

extern TaskHandle_t xSteppMotorHandle;
//extern Hole_MSs[11];

void MS_Task(void *argument);

typedef struct
{
	uint8_t LeftDown;
	uint8_t LeftUp;
	uint8_t RightDown;
	uint8_t RightUp;
}limit_SWs_t;

extern limit_SWs_t limit_SWs;


#endif /* INC_MSTASK_H_ */

/*
 * LedTask.h
 *
 *  Created on: Apr 23, 2026
 *      Author: Payam Ghasemi
 */

#ifndef INC_LEDTASK_H_
#define INC_LEDTASK_H_

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "gpio.h"
#include "MainTask.h"
#include <stdlib.h>

void LedTask(void *argument);
extern osThreadId_t LedTaskHandle;

#endif /* INC_LEDTASK_H_ */

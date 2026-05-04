/*
 * MainTask.h
 *
 *  Created on: Apr 21, 2026
 *      Author: Payam Ghasemi
 */

#ifndef INC_MAINTASK_H_
#define INC_MAINTASK_H_

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "gpio.h"

void MainTask(void *argument);

extern int LUp ;
extern int LDown;
extern int RUp ;
extern int RDown;
extern uint8_t Hole_MSs[11];




#endif /* INC_MAINTASK_H_ */

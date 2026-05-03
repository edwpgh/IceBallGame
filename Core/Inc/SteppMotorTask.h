/*
 * SteppMotorTask.h
 *
 *  Created on: Apr 21, 2026
 *      Author: Payam Ghasemi
 */

#ifndef INC_STEPPMOTORTASK_H_
#define INC_STEPPMOTORTASK_H_

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "gpio.h"
#include "MainTask.h"
#include "tim.h"
#include "MSTask.h"
#include "max7219.h"


 void SteppMotorTask(void *argument);



#endif /* INC_STEPPMOTORTASK_H_ */

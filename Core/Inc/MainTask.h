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
#include "DFPLAYER_MINI.h"
#include "LedTask.h"
#include "defines.h"
#include "SteppMotorTask.h"

void MainTask(void *argument);
extern osThreadId_t MainHandle;
void DF_Choose(uint8_t);
extern int LUp ;
extern int LDown;
extern int RUp ;
extern int RDown;
extern int State;
extern int Ball;
extern int LoadTheBall;
extern int Level;
extern int Bonus;
extern int Score;
extern int Win_mode;
extern int LoseMode;
extern int Ball_Load;
extern int Finish_Game_Lose;
extern int Score_Effect;
extern uint8_t Hole_MSs[11];






#endif /* INC_MAINTASK_H_ */

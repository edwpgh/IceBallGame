/*
 * MainTask.c
 *
 *  Created on: Apr 21, 2026
 *      Author: Payam Ghasemi
 */

#include "MainTask.h"

/* USER CODE END Header_MainTask */
int LUp;
int LDown;
int RUp;
int RDown;

void MainTask(void *argument)
{

  /* USER CODE BEGIN MainTask */

  /* Infinite loop */
  while(1)
  {
	  if(HAL_GPIO_ReadPin(LUp_GPIO_Port, LUp_Pin) == 0 )
		  LUp = 1;
	  else
		  LUp = 0;
	  if(HAL_GPIO_ReadPin(LDown_GPIO_Port, LDown_Pin) == 0 )
		  LDown = 1;
	  else
		  LDown = 0;
	  if(HAL_GPIO_ReadPin(RDown_GPIO_Port, RDown_Pin) == 0 )
		  RDown = 1;
	  else
		  RDown = 0;
	  if(HAL_GPIO_ReadPin(RUp_GPIO_Port, RUp_Pin) == 0 )
		  RUp = 1;
	  else
		  RUp = 0;


    osDelay(1);
  }
  /* USER CODE END MainTask */
}


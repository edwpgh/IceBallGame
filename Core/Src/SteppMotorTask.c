/*
 * SteppMotorTask.c
 *
 *  Created on: Apr 21, 2026
 *      Author: Payam Ghasemi
 */

#include "SteppMotorTask.h"


/* USER CODE END Header_SteppMotorTask */
 void SteppMotorTask(void *argument)
{
  /* USER CODE BEGIN SteppMotorTask */
  /* Infinite loop */
	 HAL_TIM_OC_Start(&htim3, TIM_CHANNEL_2);
	 HAL_TIM_OC_Start(&htim3, TIM_CHANNEL_3);

  for(;;)
  {
	if(RDown == 1 && limit_SWs.RightDown != 0)
	{
		HAL_TIM_OC_Start(&htim3, TIM_CHANNEL_2);
		HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
		HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 0);
	}
	else if(RUp == 1 && limit_SWs.RightUp != 0)
	{
		HAL_TIM_OC_Start(&htim3, TIM_CHANNEL_2);
		HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
	    HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 1);
	}
	else
	{
		HAL_TIM_OC_Stop(&htim3, TIM_CHANNEL_2);
	    HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
	}

	if(LDown == 1 && limit_SWs.LeftDown != 0)
	{
		HAL_TIM_OC_Start(&htim3, TIM_CHANNEL_3);
		HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
		HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 1);
	}
	else if(LUp == 1 && limit_SWs.LeftUp != 0)
	{
		HAL_TIM_OC_Start(&htim3, TIM_CHANNEL_3);
		HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
		HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 0);
	}
	else
	{
		HAL_TIM_OC_Stop(&htim3, TIM_CHANNEL_3);
		HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
	}
    osDelay(1);
  }
  /* USER CODE END SteppMotorTask */
}


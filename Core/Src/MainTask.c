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
int StartButton;
int State = 0;

void Update_MS_Stepper(void)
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
	if(HAL_GPIO_ReadPin(StartButton_GPIO_Port, StartButton_Pin) == 0)
		StartButton = 1;
	else
		StartButton = 0;

}
void MainTask(void *argument)
{


  /* USER CODE BEGIN MainTask */
	  DF_Init(50);
	  DF_Choose(1);
	  /* Infinite loop */
	  while(1)
	  {
		  Update_MS_Stepper();

		  if(State == 0) ////////// Demo Mode
		  {
//			  DemoMode_LED();
			  if(StartButton == 1)
			  {
				  xTaskNotify(SteppMotorHandle, LOAD_THE_BALL, eSetBits);
				  vTaskDelay(50);	// Debounce
				  while(StartButton == 0)	// Wait to release start btn
					  vTaskDelay(1);
				  State = 1;
			  }
		  }
		  else if(State == 1)
		  {


		  }




//     DF_Choose(1);
    osDelay(1);
  }
  /* USER CODE END MainTask */
}


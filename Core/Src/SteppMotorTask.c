/*
 * SteppMotorTask.c
 *
 *  Created on: Apr 21, 2026
 *      Author: Payam Ghasemi
 */

#include "SteppMotorTask.h"
///////////////      1  2  3  4  5
uint8_t Digit[8] = { 1, 8, 4, 7, 2, 5, 3, 6};
uint8_t TxData[4] = { 0x11, 0x22, 0x33, 0x44};
/* USER CODE END Header_SteppMotorTask */
 void SteppMotorTask(void *argument)
{
  /* USER CODE BEGIN SteppMotorTask */
  /* Infinite loop */
	 max7219_Init(0x08);
	 HAL_TIM_OC_Start(&htim3, TIM_CHANNEL_2);
	 HAL_TIM_OC_Start(&htim3, TIM_CHANNEL_3);
	 max7219_Decode_On();

	 max7219_PrintDigit(1, 1, false);
	 max7219_PrintDigit(2, 8, false);
	 max7219_PrintDigit(3, 4, false);
	 max7219_PrintDigit(4, 7, false);
	 max7219_PrintDigit(5, 2, false); /////
	 max7219_PrintDigit(6, 5, false);
	 max7219_PrintDigit(7, 3, false);
	 max7219_PrintDigit(8, 6, false);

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
	//////////////////////////////////////////
//	HAL_GPIO_WritePin(CS_MAX7219_GPIO_Port, CS_MAX7219_Pin, GPIO_PIN_RESET);
//	HAL_SPI_Transmit(&hspi2, TxData, 4, 100);
//	HAL_GPIO_WritePin(CS_MAX7219_GPIO_Port, CS_MAX7219_Pin, GPIO_PIN_SET);

    osDelay(1);
  }
  /* USER CODE END SteppMotorTask */
}


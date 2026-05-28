/*
 * SteppMotorTask.c
 *
 *  Created on: Apr 21, 2026
 *      Author: Payam Ghasemi
 */

#include "SteppMotorTask.h"

//uint8_t TxData[4] = { 0x11, 0x22, 0x33, 0x44}; Test SPI
/* USER CODE END Header_SteppMotorTask */

void DownStepperRight(void)
{

	while(limit_SWs.RightDown != 0)	// Wait for limit switch
	{
		HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
		HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
		HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 0);
		vTaskDelay(1);
	}
	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_3);
	HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 0);

}

void DownStepperLeft(void)
{

	while(limit_SWs.RightDown != 0)	// Wait for limit switch
	{
		HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
		HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
		HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 1);
		vTaskDelay(1);
	}
	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
	HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 0);

}

void Drop_SteppMotor(void)
{
	//	HAL_TIM_Base_Start(&htim3);

	uint8_t right_active = 1;
	uint8_t left_active  = 1;


	//	for(int i =0 ; i<1000 ; i++)
	//	{

	//	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);


	HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
	HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);



	HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 1);
	HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 0);

	//	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 250);
	//	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 250);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	osDelay(1);
	//	while((limit_SWs.LeftDown != 0) || (limit_SWs.RightDown != 0))
	while(right_active || left_active)
	{

		if(left_active && limit_SWs.LeftDown == 0)
		{
			HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_3);
			HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 0);
			HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 0);
			left_active = 0;
		}

		if(right_active && limit_SWs.RightDown == 0)
		{
			HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
			HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 0);
			HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 1);
			right_active = 0;

		}


		vTaskDelay(1);
	}



}


void LiftTheBall(void)
{

	//	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 250);
	//	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 250);
	vTaskDelay(200);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
	HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 0);
	vTaskDelay(150);
	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_3);
	HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 0);

	vTaskDelay(600);

	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
	HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
	HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 0);
	HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 1);

	vTaskDelay(1300);

	HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 0);
	HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 0);
	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_3);


}





//	 for(int i = 0; i < 200; i++)
//	 {
//		 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
//		 HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
//		 HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 0);
//		 vTaskDelay(1);
//	 }
//	 HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_3);
//	 HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 0);
//	 vTaskDelay(1000);
//	 for(int i = 0; i < 1300; i++)
//	 {
//		 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
//		 HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
//		 HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 0);
//		 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
//		 HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
//		 HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 1);
//		 vTaskDelay(1);
//	 }
//	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
//	 HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 0);
//	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
//	 HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 0);





void SteppMotorTask(void *argument)
{
	/* USER CODE BEGIN SteppMotorTask */
	/* Infinite loop */

	//	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
	//	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	//	 max7219_Decode_On();

	//	 max7219_PrintDigit(Digit[1], 1, false);
	//	 max7219_PrintDigit(Digit[2], 2, false);
	//	 max7219_PrintDigit(Digit[3], 3, false);
	//	 max7219_PrintDigit(Digit[4], 4, false);
	//	 max7219_PrintDigit(Digit[5], 5, false); /////
	//	 max7219_PrintDigit(Digit[6], 6, false);
	//	 max7219_PrintDigit(Digit[7], 7, false);
	//	 max7219_PrintDigit(Digit[8], 8, false);
	uint32_t NotifyValue;
	//	 __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 250);
	//	 __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 250);
	//	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
	//	 HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	for(;;)
	{

		// ................... Handle Notifs ...................
		xTaskNotifyWait(0, ULONG_MAX, &NotifyValue, 0);
		if((NotifyValue & LOAD_THE_BALL))
		{
			Ball_Load = 0;
			Drop_SteppMotor();
			LiftTheBall();


			xTaskNotify(MainHandle, LOAD_COMPLETE, eSetBits);
		}
		if((NotifyValue & BONUS_EFFECT_COMPLETE))
		{
			LiftTheBall();
			vTaskDelay(10);
			xTaskNotify(MainHandle, LOAD_COMPLETE, eSetBits);
		}
		if((NotifyValue & DROP_THE_MOTORS))
		{
			Ball_Load = 0;
			Drop_SteppMotor();
			vTaskDelay(10);
		}


		//	  if((NotifyValue & LOAD_THE_BALL) && Level_Passed == 1)
		//	  {
		//		  Drop_SteppMotor();
		//
		//
		//	  }

		// ................... Handle States ...................
		if(State == 2)   /////////// control motor
		{
			//		  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 250);
			//		  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 250);
			if(RDown == 1 && limit_SWs.RightDown != 0)
			{
				HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
				HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
				HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 0);
			}
			else if(RUp == 1 && limit_SWs.RightUp != 0)
			{
				HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
				HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
				HAL_GPIO_WritePin(RDIR_GPIO_Port, RDIR_Pin, 1);
			}
			else
			{
				HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
				HAL_GPIO_WritePin(RENA_GPIO_Port, RENA_Pin, 1);
			}

			if(LDown == 1 && limit_SWs.LeftDown != 0)
			{
				HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
				HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
				HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 1);
			}
			else if(LUp == 1 && limit_SWs.LeftUp != 0)
			{
				HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
				HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
				HAL_GPIO_WritePin(LDIR_GPIO_Port, LDIR_Pin, 0);
			}
			else
			{
				HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_3);
				HAL_GPIO_WritePin(LENA_GPIO_Port, LENA_Pin, 1);
			}
		}






		//////////////////////////////////////////
		//	HAL_GPIO_WritePin(CS_MAX7219_GPIO_Port, CS_MAX7219_Pin, GPIO_PIN_RESET);
		//	HAL_SPI_Transmit(&hspi2, TxData, 4, 100);
		//	HAL_GPIO_WritePin(CS_MAX7219_GPIO_Port, CS_MAX7219_Pin, GPIO_PIN_SET);


		//     PlayDisplay();
		osDelay(1);
	}
	/* USER CODE END SteppMotorTask */
}



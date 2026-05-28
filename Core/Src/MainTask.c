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
int Ball;
int Level;
int Score;
int Bonus;
int LoadTheBall;
int Victory;
int Last_Level;
int Ball_Load;
int Level_Passed;
int LoseMode;
int music;
int Finish_Game_Lose;
int Finish_Game_Win;
int Score_Effect;

static TickType_t LastBunusTick = 0;

void MyDFEvent(DF_EventType e)
{
    if(e == DF_EVENT_TRACK_FINISHED)
    {
        DF_Choose(1); // replay demo
    }
}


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
	uint32_t NotifyValue;

//		  DF_Choose(1);
	DF_Init(50);

	/* Infinite loop */
//	DF_Choose(2);
	while(1)
	{
		Update_MS_Stepper();

//		DF_Choose(1);

		if(State == 0) ////////// Demo Mode
		{
			//			  DemoMode_LED();



			if(StartButton == 1)
			{
				xTaskNotify(SteppMotorHandle, LOAD_THE_BALL, eSetBits);
				vTaskDelay(50);	// Debounce
				while(HAL_GPIO_ReadPin(StartButton_GPIO_Port, StartButton_Pin) == 0)	// Wait to release start btn
					vTaskDelay(1);
				Ball = 3;
				Level = 1;
				State = 1;
				Bonus = 100;
				Score = 0;
				Last_Level = 0;
				Ball_Load = 0;
				music = 1;
				Score_Effect = 1;
				Ball_Load = 1;
//				DF_Pause();

			}
		}
		else if(State == 1)	/////// Loding the ball
		{

			if(xTaskNotifyWait(0, ULONG_MAX, &NotifyValue, 0))
			{
				if(NotifyValue & LOAD_COMPLETE)
					State = 2;
			}

		}
		else if(State == 2)	/////////// Playing game ...
		{
//			DF_Choose(1);
//			if(music == 1)
//			{
//				DF_Choose(1);
//				music = 0;
//			}
			if(xTaskNotifyWait(0, ULONG_MAX, &NotifyValue, 0))
			{
				if(NotifyValue & LOAD_COMPLETE)
					Ball_Load = 1;
			}
			if(Hole_MSs[0] == 0)
			{

				xTaskNotify(SteppMotorHandle, LOAD_THE_BALL, eSetBits);
				vTaskDelay(50);

				//				  if(Last_Level == Level)
				//					  Ball--;

				//				  Last_Level = Level;
//				if(Level_Passed == 0)
//				{
					Ball--;
					LoseMode = 1;

//
//				}

				Level_Passed = 0;
			}
			while(Hole_MSs[0] == 0)
				vTaskDelay(50);


			if(Hole_MSs[Level] == 0)
			{

//				xTaskNotify(SteppMotorHandle, LOAD_THE_BALL, eSetBits);
//				vTaskDelay(50);
				xTaskNotify(SteppMotorHandle, DROP_THE_MOTORS, eSetBits);
				vTaskDelay(50);




				int remaining = Bonus;   /////////// Bonus efect Display

				int step = remaining / (4000 / 30);
				if(step == 0)
					step = 1;
				if(remaining < 50)
					step = remaining;

				while(remaining > 0)
				{

					int add;

					if(remaining >= step)
					{
						add = step;
					}
					else
					{
						add = remaining;
					}

					Score = Score + add;
					remaining -= add;
					Bonus = remaining;
					if(remaining < 10)
					{
						Score_Effect = 1;
					}

					vTaskDelay(30);
				}
				if(Score_Effect == 1)
				{
					xTaskNotify(SteppMotorHandle, BONUS_EFFECT_COMPLETE, eSetBits);
					vTaskDelay(10);
				}


				Level++;
				Level_Passed = 1;
				Bonus = Level * 100;
				if(Level == 10)
					Bonus = 999;
				vTaskDelay(200);

			}
			if(Ball_Load == 1)
			{

				if(xTaskGetTickCount() - LastBunusTick >= 2000 )
				{
					LastBunusTick = xTaskGetTickCount();
					int dec;    ////////   decrement

					if(Bonus > 500)
						dec = 10;
					else if(Bonus == 999)
						dec = 9;
					else if(Bonus < 500)
						dec = 5;

					if(Bonus > dec)
						Bonus = Bonus - dec;
					else
						Bonus = 0;
				}

			}
			if(Ball == 0)
			{
				Finish_Game_Lose = 1;
				osDelay(2000);
				State = 0;
				DF_Pause();
			}
			if(Level == 11)
			{

			}

		}
		osDelay(1);
	}
}
/* USER CODE END MainTask */



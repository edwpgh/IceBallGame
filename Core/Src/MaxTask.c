/*
 * MaxTask.c
 *
 *  Created on: May 4, 2026
 *      Author: Payam Ghasemi
 */


#include "MaxTask.h"



///////////////      1  2  3  4  5  6  7  8  9     Digit map
uint8_t Digit[9] = { 0, 1, 5, 7, 3, 6, 8, 4, 2};
uint8_t BallNumber = 2 ;
uint16_t BonusNumber = 200;
uint16_t ScoreNumber;
//uint8_t UpdateSeg;

void MAX_Reset(void)   /////////// Reset the 7seg
{
	max7219_Decode_Off();
	max7219_Clean();
	max7219_Decode_On();
}

void BallNum(uint8_t Ball)
{
	max7219_Decode_On();
	max7219_PrintDigit(Digit[1], Ball, false);
}
void BonusNum(uint16_t Bonus)
{
	int Y =  Bonus % 10;
	int D = (Bonus / 10) % 10;
	int S = (Bonus / 100) % 10;
	max7219_Decode_On();
	max7219_PrintDigit(Digit[2], S, false);
	max7219_PrintDigit(Digit[3], D, false);
	max7219_PrintDigit(Digit[4], Y, false);
}
void ScoreNum(uint16_t Score)
{
	int Y =  Score % 10;
	int D = (Score / 10) % 10;
	int S = (Score / 100) % 10;
	int H = (Score / 1000) % 10;
	max7219_Decode_On();
	max7219_PrintDigit(Digit[5], H, false);
	max7219_PrintDigit(Digit[6], S, false);
	max7219_PrintDigit(Digit[7], D, false);
	max7219_PrintDigit(Digit[8], Y, false);

}
void PlayDisplay(void)          ///////////// effect for Load the Ball
{
	max7219_Decode_Off();

		max7219_PrintDigit(Digit[5], LETTER_P, false);
		max7219_PrintDigit(Digit[6], LETTER_L, false);
		max7219_PrintDigit(Digit[7], LETTER_A, false);
		max7219_PrintDigit(Digit[8], LETTER_Y, false);
		osDelay(500);


}

void Ice_Ball_Effect(void)    ///////////// effect for demo mode
{
	max7219_Decode_Off();

	max7219_PrintDigit(Digit[2], LETTER_I, false);
	max7219_PrintDigit(Digit[3], LETTER_C, false);
	max7219_PrintDigit(Digit[4], LETTER_E, false);
	max7219_PrintDigit(Digit[5], LETTER_B, false);
	max7219_PrintDigit(Digit[6], LETTER_A, false);
	max7219_PrintDigit(Digit[7], LETTER_L, false);
	max7219_PrintDigit(Digit[8], LETTER_L, false);
	vTaskDelay(500);
	for(int j = 0; j < 9 ; j++)
		max7219_PrintDigit(Digit[j], BLANK, false);
	vTaskDelay(500);
}

void OOPS_Effect(void)       ////////// efect for player Lose
{
	MAX_Reset();
	max7219_Decode_Off();
	max7219_PrintDigit(Digit[5], LETTER_O, false);
	max7219_PrintDigit(Digit[6], LETTER_O, false);
	max7219_PrintDigit(Digit[7], LETTER_P, false);
	max7219_PrintDigit(Digit[8], LETTER_S, false);
	osDelay(2000);

//		for(int j = 5; j < 9 ; j++)
//			max7219_PrintDigit(Digit[j], BLANK, false);
//		vTaskDelay(500);
}
void LoseEffect(void)
{
	MAX_Reset();
	max7219_Decode_Off();
	for(int i = 0 ; i < 4 ; i++)
	{

		max7219_PrintDigit(Digit[2], LETTER_Y, false);
		max7219_PrintDigit(Digit[3], LETTER_O, false);
		max7219_PrintDigit(Digit[4], LETTER_U, false);
		max7219_PrintDigit(Digit[5], LETTER_L, false);
		max7219_PrintDigit(Digit[6], LETTER_O, false);
		max7219_PrintDigit(Digit[7], LETTER_S, false);
		max7219_PrintDigit(Digit[8], LETTER_E, false);
		osDelay(500);
		max7219_Clean();
		osDelay(500);
	}




}


void MaxTask(void *argument)
{
	max7219_Init(0x08);

	while(1)
	{
		if(State == 0)
		{
			Ice_Ball_Effect();
		}
		else if(State == 2)
		{
			if(LoseMode == 0 && Finish_Game_Lose == 0)
			{
			max7219_Decode_On();
			BallNum(Ball);
			BonusNum(Bonus);
			ScoreNum(Score);
			}
			if(LoseMode == 1)
			{
				OOPS_Effect();
				LoseMode = 0;
			}
			if(Finish_Game_Lose == 1)
			{
				LoseEffect();
				Finish_Game_Lose = 0;
			}

		}
		else if(State == 1)
		{
			PlayDisplay();
		}

		osDelay(1);
	}
}


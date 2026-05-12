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
void PlayDisplay(void)
{
//	max7219_Decode_Off();
	for(int i = 15; i > 7; i--)
	{
		max7219_PrintDigit(Digit[i - 7], LETTER_I, false);
		max7219_PrintDigit(Digit[i - 6], LETTER_C, false);
		max7219_PrintDigit(Digit[i - 5], LETTER_E, false);
		max7219_PrintDigit(Digit[i - 4], MINUS   , false);
		max7219_PrintDigit(Digit[i - 3], LETTER_B, false);
		max7219_PrintDigit(Digit[i - 2], LETTER_A, false);
		max7219_PrintDigit(Digit[i - 1], LETTER_L, false);
		max7219_PrintDigit(Digit[i],     LETTER_L, false);
		max7219_PrintDigit(Digit[i + 1], BLANK, false);

			for(int y = 1; y < 5 ; y++)
				max7219_PrintDigit(Digit[y], BLANK, false);


		        osDelay(500);
	}
	for(int j = 5; j < 9 ; j++)
				max7219_PrintDigit(Digit[j], BLANK, false);
}
void Ice_Ball_Effect(void)
{

	for(int i = 2; i < 5; i++)
		max7219_PrintDigit(Digit[i], BLANK, false);
	osDelay(400);
	max7219_PrintDigit(Digit[2], LETTER_I, false);
	max7219_PrintDigit(Digit[3], LETTER_C, false);
	max7219_PrintDigit(Digit[4], LETTER_E, false);
	osDelay(400);


}


void MaxTask(void *argument)
{
	max7219_Init(0x08);

	while(1)
	{
		HAL_GPIO_TogglePin(ASK_LED_GPIO_Port, ASK_LED_Pin);
		osDelay(100);
//		if(UpdateSeg == 1)
//		{
//			BallNum(BallNumber);
//			BonusNum(BonusNumber);
//			ScoreNum(ScoreNumber);
//			Ice_Ball_Effect();
			PlayDisplay();

//		}
	}
}


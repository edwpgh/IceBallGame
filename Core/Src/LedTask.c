/*
 * LedTask.c
 *
 *  Created on: Apr 23, 2026
 *      Author: Payam Ghasemi
 */
#include "LedTask.h"

#define CLK_MR  	HAL_GPIO_WritePin(SR_LED_MR_GPIO_Port, SR_LED_MR_Pin, 0);osDelay(1);HAL_GPIO_WritePin(SR_LED_MR_GPIO_Port, SR_LED_MR_Pin, 1)
#define CLK_SR  	HAL_GPIO_WritePin(SR_LED_CLK_GPIO_Port, SR_LED_CLK_Pin, 1);osDelay(1);HAL_GPIO_WritePin(SR_LED_CLK_GPIO_Port, SR_LED_CLK_Pin, 0)
#define SR_LATCH  	HAL_GPIO_WritePin(SR_LED_LACH_GPIO_Port, SR_LED_LACH_Pin, 1);osDelay(1);HAL_GPIO_WritePin(SR_LED_LACH_GPIO_Port, SR_LED_LACH_Pin, 0)

// ........................... 1, 2, 3, 4,  5, 6,  7,  8,  9, 10   // --> Hole number (Hole - 1)
uint8_t hole_to_bit_map[10] = {4, 9, 5, 10, 7, 14, 11, 12, 13, 6}; // --> Bit to hole mapped
uint8_t LED_Bilnk[10] = {0};
uint16_t Ring = 0;
uint8_t WinState = 0 ;
uint8_t leds[10]={1,2,3,4,5,6,7,8,9,10};

uint16_t toggle = 0;
void init_SR(void)
{
	HAL_GPIO_WritePin(SR_LED_LACH_GPIO_Port, SR_LED_LACH_Pin, 0);
	HAL_GPIO_WritePin(SR_LED_CLK_GPIO_Port, SR_LED_CLK_Pin, 0);
	HAL_GPIO_WritePin(SR_LED_MR_GPIO_Port, SR_LED_MR_Pin, 1);
	HAL_GPIO_WritePin(SR_LED_SER_GPIO_Port, SR_LED_SER_Pin, 0);
}

uint16_t Hole = 0;

void SR_Write(uint16_t data)     /////// SR send Data
{
//	CLK_MR;
//	for(int i = 0; i<16; i++)
//	{
//		 uint8_t bit = (data >> (15 - i)) & 0x01;
//		HAL_GPIO_WritePin(SR_LED_SER_GPIO_Port, SR_LED_SER_Pin, bit);
//		CLK_SR;
//	}
//	SR_LATCH;

	CLK_MR;
	for(int i = 0; i<=16; i++)
	{
		HAL_GPIO_WritePin(SR_LED_SER_GPIO_Port, SR_LED_SER_Pin, data & 0x01);
		CLK_SR;
		data = data >> 1;
	}
	SR_LATCH;
}



void GenerateShuffle(uint8_t *array, uint8_t size)
{
	for(int i = size - 1; i > 0; i--)
	{
		int j = rand() % (i + 1);

		uint8_t temp = array[i];
		array[i] = array[j];
		array[j] = temp;

	}
}

void LED_on(int Hole_number)	// 0 --> All OFF, 1..10 --> turn that LED On and others OFF.
{
//	uint16_t mask = 1 << hole_to_bit_map[Hole_number];
//	SR_Write(mask);
	uint16_t Ring;

	if(Hole_number != 0)
		Ring = 0x01 << hole_to_bit_map[Hole_number - 1];
	else
		Ring = 0;

	SR_Write(Ring);
}
void DemoMode_LED(void)  ////// Demo mode effect for standby
{
	GenerateShuffle(leds, 10);

	for(int i = 0; i < 10; i++)
	{
		LED_on(leds[i]);
		osDelay(100);
	}
}
void LoseMode_LED(void) //////// for Lose mode ((((((don't forget Break!!!!!)))))))
{
	for(int i = 0;i < 5;i++)
	{
		SR_Write(0xFFFF);
		osDelay(500);
		SR_Write(0x0000);
		osDelay(500);
	}

}
void WinMode_LED(void)
{
	for(int i = 10;i>=0; i--)
			{
				LED_on(i);
				osDelay(500);
			}
}
void LedTask(void *argument)
{

	init_SR();


	// test for shift register

	CLK_MR;
//	HAL_GPIO_WritePin(SR_LED_SER_GPIO_Port, SR_LED_SER_Pin, 1);
//	CLK_SR;
//	CLK_SR;
//	CLK_SR;
//	HAL_GPIO_WritePin(SR_LED_SER_GPIO_Port, SR_LED_SER_Pin, 0);
//	CLK_SR;CLK_SR;CLK_SR;CLK_SR;
//	SR_LATCH;
	// .......................


	while(1)
	{
        if(State == 0)
        {
        	DemoMode_LED();
        }
        else if(State == 2)
        {
        	LED_on(Level);
        }


//		if(Hole != 0 && WinState == 0)
//		{
//			uint16_t mask = 0x01 << hole_to_bit_map[Hole - 1];
//			toggle ^=1;
//			if(toggle == 1)
//			Ring = mask;
//			else
//			toggle = 0;
//		}
//		else
//			Ring = 0;

//		if(WinState == 1)
//		{

//		GenerateShuffle(leds, 10);
//
//		Ring = 0;
 ////////////////////////////////////////////////// For demo mode
//		GenerateShuffle(leds, 10);
//
//		for(int i = 0; i < 10; i++)
//		{
//			LED_on(leds[i]);
//			osDelay(100);
//		}
///////////////////////////////////////////////////

//		}
//		WinMode_LED();
//		LoseMode_LED();
//		DemoMode_LED();

		osDelay(1);
	}
}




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

// ........................... 1, 2, 3, 4,  5, 6,  7,  8,  9, 10   // --> Hole number
uint8_t hole_to_bit_map[10] = {4, 9, 5, 10, 7, 14, 11, 12, 13, 6}; // --> Bit to hole mapped

void init_SR(void)
{
	HAL_GPIO_WritePin(SR_LED_LACH_GPIO_Port, SR_LED_LACH_Pin, 0);
	HAL_GPIO_WritePin(SR_LED_CLK_GPIO_Port, SR_LED_CLK_Pin, 0);
	HAL_GPIO_WritePin(SR_LED_MR_GPIO_Port, SR_LED_MR_Pin, 1);
	HAL_GPIO_WritePin(SR_LED_SER_GPIO_Port, SR_LED_SER_Pin, 0);
}

uint16_t Hole = 0;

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
    uint16_t Ring = 0;

	while(1)
	{
		if(Hole != 0)
			Ring = 0x01 << hole_to_bit_map[Hole - 1];
		else
			Ring = 0;

        CLK_MR;
        for(int i = 0; i<=16; i++)
        {
        	HAL_GPIO_WritePin(SR_LED_SER_GPIO_Port, SR_LED_SER_Pin, Ring & 0x01);
        	CLK_SR;
        	Ring = Ring >> 1;
        }
        SR_LATCH;

		osDelay(100);
	}
}




/*
 * MSTask.c
 *
 *  Created on: Apr 26, 2026
 *      Author: Payam Ghasemi
 */
#include "MSTask.h"



int bit;
uint16_t OutBit;
uint16_t SWstatus;
int16_t MS_Num = -1;
//////////////////////      None  Exit     1      2      3      4      5      6      7      8      9     10     LD     RD      LU    RU     OP     DP
//uint16_t Bit_to_MS[18] = {0xffff,0xbfff,0xdfff,0xd7ff,0xff7f,0xfff7,0xffdf,0xfffd,0xffbf,0xfffe,0xfffb,0xffef,0xfbff,0xfdff,0xfeff,0x7fff,0x7eff,0xf9ff};

// .........................0, 1, 2, 3, 4,  5, 6, 7,  8,  9, 10,11, 12,13,14, 15		// Bit num
int16_t Bit_to_MS_map[16]={8, 6, 9, 4, 10, 5, 7, 3, -1, -1, -1, 2, -1, 1, 0, -1};	// Hole or LimitSws num (-1 means not hole ...)
uint8_t Hole_MSs[11];	// Hole's MicroSwitches Status

#define LD_SW_BIT_NUM	10
#define LU_SW_BIT_NUM	8
#define RD_SW_BIT_NUM	9
#define RU_SW_BIT_NUM	15


limit_SWs_t limit_SWs;

#define  MS_SR_CLK   HAL_GPIO_WritePin(MS_SR_CP_GPIO_Port, MS_SR_CP_Pin, 0);__NOP();__NOP();__NOP(); HAL_GPIO_WritePin(MS_SR_CP_GPIO_Port, MS_SR_CP_Pin, 1)
#define  MS_SR_Latch HAL_GPIO_WritePin(MS_SR_PL_GPIO_Port, MS_SR_PL_Pin, 0);__NOP();__NOP();__NOP(); HAL_GPIO_WritePin(MS_SR_PL_GPIO_Port, MS_SR_PL_Pin, 1)


void init_MS_SR(void)
{
	HAL_GPIO_WritePin(MS_SR_PL_GPIO_Port, MS_SR_PL_Pin, 1);
	HAL_GPIO_WritePin(MS_SR_CP_GPIO_Port, MS_SR_CP_Pin, 1);
	HAL_GPIO_WritePin(MS_SR_Out_GPIO_Port, MS_SR_Out_Pin, 0);
}
void MS_SR_Read(void)
{
	MS_SR_Latch;
	for(int i = 0; i < 16; i++)
	{
		//			OutBit <<= 1;

		if(HAL_GPIO_ReadPin(MS_SR_Out_GPIO_Port, MS_SR_Out_Pin))
			OutBit |= (0x01 << i);
		else
			OutBit &= (~(0x01 << i));

		MS_SR_CLK;
	}

}

void MS_Task(void *argument)
{

	OutBit = 0;

	while(1)
	{
		MS_SR_Read();





//		for(int i = 0; i<18; i++)
//		{
//			if(OutBit == Bit_to_MS_T[i])
//			{
//				MS_Num = i;
//			    break;
//			}
//		}

		for(int i = 0; i<16; i++)
		{
			if(i == RD_SW_BIT_NUM)
				limit_SWs.RightDown = OutBit & 0x01;
			else if(i == RU_SW_BIT_NUM)
				limit_SWs.RightUp = OutBit & 0x01;
			else if(i == LD_SW_BIT_NUM)
				limit_SWs.LeftDown = OutBit & 0x01;
			else if(i == LU_SW_BIT_NUM)
				limit_SWs.LeftUp = OutBit & 0x01;
			else if(Bit_to_MS_map[i] != -1)
			{
				Hole_MSs[Bit_to_MS_map[i]] = (OutBit & 0x01);
				// Place your code here, we are in a Hole
				// i means map array index
				// bit_to_MS_map[i] is Hole number
				// (OutBit & 0x01)  -->  is the Hole's MicroSwitches status
				// initiate Hole_MSs[Hole_number] in Here ...

			}

			OutBit >>= 1;
		}






//		for(int i = 0;i<16 ;i++)
//		{
//			if(Bit_to_MS_T[i] == 0)
//
//		}
//
//        if(Bit_to_MS_T[12] == MS_Num)
//       		limit_SWs.LeftDown = 0;
//       	else
//       		limit_SWs.LeftDown = 1;
//
//        if(Bit_to_MS_T[11] == MS_Num)
//        	limit_SWs.RightDown = 0;
//        else
//        	limit_SWs.RightDown = 1;
//
//        if(Bit_to_MS_T[15] == MS_Num)
//        	limit_SWs.LeftUp = 0;
//        else
//        	limit_SWs.LeftUp = 1;
//
//        if(Bit_to_MS_T[10] == MS_Num)
//        	limit_SWs.RightUp = 0;
//        else
//        	limit_SWs.RightUp = 1;
		/////////////////////////////////


		osDelay(1);

	}

}



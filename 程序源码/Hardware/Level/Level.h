#ifndef __Level_H
#define __Level_H

#include "Control.h"

//void Level_Init(void);
uint16_t Level_GetValue(uint8_t ADC_Channel);
int Levellimit(int16_t x);		//ÏÞ·ùº¯Êý
	
#endif

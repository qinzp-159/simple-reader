#ifndef __LIGHTSENSOR_H
#define __LIGHTSENSOR_H

#include "Control.h"

void LightSensor_Init(void);
uint16_t LightSensor_GetValue(uint8_t ADC_Channel);
int Lightlimit(uint16_t x);//ÏÞ·ùº¯Êý

#endif

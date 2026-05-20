#ifndef __PH_H
#define __PH_H

#include "Control.h"                   // Device header

//void PH_Init(void);
uint16_t PH_AD_GetValue(uint8_t ADC_Channel);
u16 PH_Get_Adc_Average(u8 ch,u8 times);
float Get_PH_value(void);

#endif

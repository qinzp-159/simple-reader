#ifndef __ADC_H
#define __ADC_H

#include "Control.h"                   // Device header

void MY_ADC_Init(void);
uint16_t MY_ADC_GetValue(uint8_t ADC_Channel);

#endif

#ifndef __HCSR04_H
#define __HCSR04_H

#include "Control.h"

#define Echo GPIO_Pin_7
#define Trig GPIO_Pin_0

void HCSR_Init(void);
void HCSR04_distance(void);
void distance_show(void);

#endif 

#ifndef __OXYGEN_H
#define __OXYGEN_H

#include "Control.h"

void OxygenSensor_Init(void);
float OxygenSensor_ReadVoltage(void);
float OxygenSensor_ReadConcentration(void);
void Oxygen_Show(void);

#endif

#ifndef __Fan_H
#define __Fan_H

#include "Control.h"

typedef struct
{
	_Bool Wind_Status;

} WIND_INFO;

#define WindON		0
#define WindOFF		1

extern WIND_INFO wind_info;

void Fan_Init(void);
void Fan_ON(void);
void Fan_OFF(void);
void Fan_Turn(void);
void Wind_Set(_Bool status);
#endif

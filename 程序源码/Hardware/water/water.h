#ifndef __water_H
#define __water_H

#include "Control.h"

typedef struct
{
	_Bool water_Status;
} WATER_INFO;

#define WATERON		1
#define WATEROFF	0

extern WATER_INFO water_info;

void water_init(void);
void water_on(void);
void water_off(void);
void water_Turn(void);
void water_Set(_Bool status);

#endif

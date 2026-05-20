#ifndef __BEEP_H
#define __BEEP_H

#include "Control.h"

typedef struct
{
	_Bool Beep1_Status;
	_Bool Beep2_Status;

} BEEP_INFO;

#define BeepON		1
#define BeepOFF		0

extern BEEP_INFO Beep_info;

void Beep_Init(void);
void Beep_ON(void);
void Beep_OFF(void);
void Beep_Turn(void);
void Beep_Set(_Bool status);

#endif

#ifndef __Atomization_H
#define __Atomization_H

#include "Control.h"

typedef struct
{
	_Bool Atomization_Status;

} Atomization_INFO;

#define AtomizationON		1
#define AtomizationOFF		0

extern Atomization_INFO Atomization_info;

void Atomization_Init(void);
void Atomization_ON(void);
void Atomization_OFF(void);
void Atomization_Turn(void);
void Atomization_Set(_Bool status);

#endif

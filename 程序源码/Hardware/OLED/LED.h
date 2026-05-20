#ifndef __LED_H
#define __LED_H

#include "Control.h"

typedef struct
{
	_Bool LED1_Status;
	_Bool LED2_Status;
	_Bool LED3_Status;
	_Bool Led_Status;


} LED_INFO;

#define LedON		0
#define LedOFF		1

#define LED_ON		1

#define LED_OFF	0

extern LED_INFO led_info;

void LED_Init(void);
void LED1_ON(void);
void LED1_OFF(void);
void LED2_ON(void);
void LED2_OFF(void);
void LED_Turn(void);
void LED1_Set(_Bool status);
void Led_Set(_Bool status);

#endif

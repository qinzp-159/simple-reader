#ifndef __SERVO_H
#define __SERVO_H

#include "Control.h"

typedef struct
{
	_Bool servo_Status;

} SERVO_INFO;

extern SERVO_INFO servo_info;
extern uint8_t Servo_angle;
void Servo_Init(void);
void PWM_SetCompare1(uint16_t Compare);
void Servo1_SetAngle(float Angle);
void set_angle(uint16_t Angle);

#endif

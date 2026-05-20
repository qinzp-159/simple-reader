#ifndef _BLOOD_H
#define _BLOOD_H

#include "Control.h"                  // Device header

#define  SP_Data_num  0

typedef enum
{
	BLD_NORMAL,				//正常
	BLD_ERROR,				//侦测错误
	
}BloodState;				//血液状态

typedef struct
{
	int 			heart;	//心率数据
	float 			SpO2;	//血氧数据
}BloodData;


void blood_data_translate2(void);
void blood_data_update2(void);
void blood_Loop(void);

#endif



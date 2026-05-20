#include "water.h"

WATER_INFO water_info={0};

void water_init(void)
{
	GPIO_InitTypeDef     GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	water_off();
}          
 
void water_on(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_7);
}
 
void water_off(void)
{ 
	GPIO_ResetBits(GPIOA,GPIO_Pin_7);
}

void water_Turn(void)
{
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_7) == 0)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_7);
	}
	else
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_7);
	}
}

void water_Set(_Bool status)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_7,status == WATERON ? Bit_SET : Bit_RESET);
	water_info.water_Status=status;
}

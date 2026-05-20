#include "Atomization.h"

Atomization_INFO Atomization_info = {0};

void Atomization_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB ,&GPIO_InitStructure);	
}

void Atomization_ON(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_6);
}

void Atomization_OFF(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_6);
}

void Atomization_Turn(void)
{
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_6) == 0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_6);
	}
	else
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_6);
	}
}

void Atomization_Set(_Bool status)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_6,status == AtomizationON ? Bit_SET : Bit_RESET);

	Atomization_info.Atomization_Status = status;
}


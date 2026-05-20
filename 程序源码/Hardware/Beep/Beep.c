#include "Beep.h"

BEEP_INFO Beep_info = {0,0};

void Beep_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA ,&GPIO_InitStructure);	
	Beep_OFF();
}

void Beep_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_4);
}

void Beep_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_4);
}

void Beep_Turn(void)
{
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4) == 0)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_4);
	}
	else
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_4);
	}
}

void Beep_Set(_Bool status)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_4,status == BeepON ? Bit_SET : Bit_RESET);

	Beep_info.Beep1_Status = status;
}


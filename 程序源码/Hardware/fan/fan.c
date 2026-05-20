#include "Fan.h"

WIND_INFO wind_info;

void Fan_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB ,&GPIO_InitStructure);	
	Fan_OFF();
}

void Fan_ON(void)//风扇关闭
{
	GPIO_SetBits(GPIOB,GPIO_Pin_7);
}

void Fan_OFF(void)//风扇打开
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_7);
}

void Fan_Turn(void)//风扇状态转变
{
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_7) == 0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_7);
	}
	else
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_7);
	}
}

void Wind_Set(_Bool status)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_7,status == WindON ? Bit_RESET : Bit_SET);

	wind_info.Wind_Status = status;
}

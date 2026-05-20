#include "LED.h"

LED_INFO led_info = {0,0,0};

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14|GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB ,&GPIO_InitStructure);	

	LED1_OFF();
}

void LED1_ON(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_14);
}

void LED1_OFF(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_14);
}

void LED2_ON(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_15);
}

void LED2_OFF(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_15);
}


void LED_Turn(void)
{
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14) == 0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_14);
	}
	else
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_14);
	}
}

void LED1_Set(_Bool status)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_14,status == LedON ? Bit_SET : Bit_RESET);

	led_info.LED1_Status = status;
}

void Led_Set(_Bool status)
{
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_14, status == LED_ON ? Bit_RESET : Bit_SET);		//如果status等于LED_ON，则返回Bit_SET，否则返回Bit_RESET
	
	led_info.Led_Status = status;

}
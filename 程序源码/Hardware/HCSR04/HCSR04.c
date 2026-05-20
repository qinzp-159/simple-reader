#include "HCSR04.h"

uint32_t Count,Distance;

void HCSR_Init(void)
{
	//配置GPIO
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	//配置时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period=30000-1;		//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler=72-1;		//PSC
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStructure);
	
	GPIO_ResetBits(GPIOA,Trig);
}

void HCSR04_distance(void)
{
	GPIO_SetBits(GPIOA,Trig);
	delay_us(12);
	GPIO_ResetBits(GPIOA,Trig);
	while(!GPIO_ReadInputDataBit(GPIOA,Echo));
	TIM_Cmd(TIM4,ENABLE);			//开启时钟
	while(GPIO_ReadInputDataBit(GPIOA,Echo));
	TIM_Cmd(TIM4,DISABLE);			//关闭时钟
	Count=TIM4->CNT;				//将定时器2的计数值赋给Count
	TIM_SetCounter(TIM4,0);			//清空定时器计数
	Distance=Count*17/100;			//计算实际距离（此处声速取340m/s）
}

void distance_show(void)
{
	OLED_ShowString(3,1,"Distance:");
	OLED_ShowNum(3,10,Distance,4);
	OLED_ShowString(3,14,"mm");		//显示测距结果：mm
}

#include "Infrared.h"                  // Device header

void Infrared_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	//开启GPIOB的时钟
															//使用各个外设前必须开启时钟，否则对外设的操作无效
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;					//定义结构体变量
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;	//GPIO模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;	//GPIO引脚，赋值为第6号引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		//GPIO速度，赋值为50MHz
	GPIO_Init(GPIOB, &GPIO_InitStructure);					//将赋值后的构体变量传递给GPIO_Init函数
															//函数内部会自动根据结构体的参数配置相应寄存器
															//实现GPIOB的初始化
}

uint8_t IR_GetNum(void)
{
	uint8_t IRNum = 0;										//定义变量，默认值为0
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==1)  //检测引脚是否输出高电平
	{
		IRNum=1;
	}
	return IRNum;
}

uint8_t IR_GetNum1(void)
{
	uint8_t IRNum = 0;										//定义变量，默认值为0
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==1)  //检测引脚是否输出高电平
	{
		IRNum=1;
	}
	return IRNum;
}

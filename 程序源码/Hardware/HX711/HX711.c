#include "HX711.h"                  // Device header

uint32_t weight;		      //实际重量值
uint32_t pi_weight;		        //皮重
uint32_t weightData[10]={0};
float weight1=0.00;
float HX711_xishu=410.0;
float pre_xishu=0.0;
float mpu6050_xishu=0.0;

void HX711_GPIO_Init(void)      //初始化hx711  
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	HX711_GPIO_APBxClkCmd(HX711_GPIO_CLK, ENABLE);    //使能对应时钟
 
	GPIO_InitStructure.GPIO_Pin = HX711_SCK_GPIO_PIN;	//配置SCK引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;    //配置输出模式-推完输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;    //配置速度频率
	GPIO_Init(HX711_SCK_GPIO_PORT, &GPIO_InitStructure);    //初始化配置
	
	GPIO_InitStructure.GPIO_Pin = HX711_DATA_GPIO_PIN;    //配置DOUT引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;    //配置输入模式-浮空输入
	GPIO_Init(HX711_DATA_GPIO_PORT, &GPIO_InitStructure);    //初始化配置
	pi_weight=Read_HX711();
}
 
void HX711_Data_Out(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	HX711_GPIO_APBxClkCmd(HX711_GPIO_CLK, ENABLE);
 
	GPIO_InitStructure.GPIO_Pin = HX711_DATA_GPIO_PIN;	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(HX711_DATA_GPIO_PORT, &GPIO_InitStructure);
}
 
void HX711_Data_In(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	HX711_GPIO_APBxClkCmd(HX711_GPIO_CLK, ENABLE);
 
	GPIO_InitStructure.GPIO_Pin = HX711_DATA_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(HX711_DATA_GPIO_PORT, &GPIO_InitStructure);
	
}
 
u32 Read_HX711(void)
{
	uint8_t i;
	uint32_t value = 0;
	
	/**
	数据手册写到，当数据输出管脚 DOUT 为高电平时，表明A/D 转换器还未准备好输出数据，此时串口时
	钟输入信号 PD_SCK 应为低电平，所以下面设置引脚状态。
	**/
	HX711_Data_Out();
	HX711_DATA=1; //初始状态DT引脚为高电平
	delay_us(1);
	HX711_SCK=0; //初始状态SCK引脚为低电平
	HX711_Data_In();
	/**
	等待DT引脚变为高电平
	**/
	while(HX711_DATA);
	delay_us(1);
	
	/**
	当 DOUT 从高电平变低电平后，PD_SCK 应输入 25 至 27 个不等的时钟脉冲
	25个时钟脉冲 ---> 通道A 增益128
	26个时钟脉冲 ---> 通道B 增益32
	27个时钟脉冲 ---> 通道A 增益64
	**/
	for(i=0; i<24; i++) //24位输出数据从最高位至最低位逐位输出完成
	{
		HX711_SCK=1;
		delay_us(1);
		HX711_SCK=0;
		if(HX711_DATA == 0)
		{
			value = value << 1;
			value |= 0x00;
		}
		if(HX711_DATA == 1)
		{
			value = value << 1;
			value |= 0x01;
		}
		delay_us(1);
	}
	
	//第 25至 27 个时钟脉冲用来选择下一次 A/D 转换的输入通道和增益
	HX711_SCK=1;; 
	value = value^0x800000; 
	delay_us(1); 
	HX711_SCK=0; 
	delay_us(1);  
	return value; 	
}

void Get_Weight(void)	  //获取被测物体重量
{			 														   
//	weight=Read_HX711()-pi_weight;			     //测得的重量值减去皮重
//	weight=weight/22;//重量转换函数，传感器型号不同此函数要适当修改（修改HX711_xishu的大小）			
//	if((weight<3)||(weight>100000)){weight=0;}
	for(int i=0;i<5;i++)
	{
		weight=Read_HX711()-pi_weight;			     //测得的重量值减去皮重
		weight=weight/(HX711_xishu+pre_xishu+mpu6050_xishu);//重量转换函数，传感器型号不同此函数要适当修改（修改HX711_xishu的大小）			
		if((weight<3)||(weight>100000)){weight=0;}
		weightData[i]=weight;
		
	}
	int max = weightData[0];
	for(int i=0;i<5;i++)
	{
		if(weightData[i]>max)
		{
			max=weightData[i];
		}
	}
	weight=max;
	weight1=(float)weight/1000.00;
}


#include "PH.h"  

//void PH_Init(void)
//{
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
//	
//	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
//	
//	GPIO_InitTypeDef GPIO_InitStructure;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOA, &GPIO_InitStructure);
//		
////	ADC_InitTypeDef ADC_InitStructure;
////	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
////	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
////	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
////	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
////	ADC_InitStructure.ADC_ScanConvMode = DISABLE;
////	ADC_InitStructure.ADC_NbrOfChannel = 1;
////	ADC_Init(ADC1, &ADC_InitStructure);
////	
////	ADC_Cmd(ADC1, ENABLE);
////	
////	ADC_ResetCalibration(ADC1);
////	while (ADC_GetResetCalibrationStatus(ADC1) == SET);
////	ADC_StartCalibration(ADC1);
////	while (ADC_GetCalibrationStatus(ADC1) == SET);
//}
  
uint16_t PH_AD_GetValue(uint8_t ADC_Channel)
{
	ADC_RegularChannelConfig(ADC1, ADC_Channel, 1, ADC_SampleTime_55Cycles5);
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	return ADC_GetConversionValue(ADC1);
}

//获取通道ch的转换值，取times次,然后平均 
//ch:通道编号
//times:获取次数
//返回值:通道ch的times次转换结果平均值
u16 PH_Get_Adc_Average(u8 ch,u8 times)
{
	u32 temp_val=0;
	u8 t;
	for(t=0;t<times;t++)
	{
		temp_val+=PH_AD_GetValue(ch);
		delay_ms(1);
	}
	return temp_val/times;
} 

float Get_PH_value(void)
{
	float ph;
	ph = PH_Get_Adc_Average(ADC_Channel_0,10)*3.3/4096-0.25;
	ph = -5.9647*ph+22.255;
    return ph;
}

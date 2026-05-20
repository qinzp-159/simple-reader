#include "OXYGEN.h"
#include "stm32f10x_adc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"

void OxygenSensor_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef ADC_InitStructure;
    
    // 使能GPIOA和ADC1时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    
    // 配置PA0为模拟输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // ADC配置
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfChannel = 1;
    ADC_Init(ADC1, &ADC_InitStructure);
    
    // 配置ADC通道0，采样时间为239.5周期
    ADC_RegularChannelConfig(ADC1, ADC_Channel_7, 1, ADC_SampleTime_239Cycles5);
    
    // 使能ADC
    ADC_Cmd(ADC1, ENABLE);
    
    // ADC校准
    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));
    
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));
}

float OxygenSensor_ReadVoltage(void)
{
    uint16_t adc_value;
    float voltage;
    adc_value = MY_ADC_GetValue(ADC_Channel_7);
    // 计算电压值 (3.3V参考电压, 12位ADC)
    voltage = (float)adc_value * 3.3f / 4095.0f;
    return voltage;
}

float OxygenSensor_ReadConcentration(void)
{
    float voltage = OxygenSensor_ReadVoltage();
    float concentration;
    
    // 根据您的传感器规格修改这个转换公式
    // 这里是一个示例转换，您需要根据实际传感器特性调整
    // 假设2.04V对应20.9%氧气浓度（空气中正常含量）
    concentration = (voltage * 30.0f) / 3.0f;
    
    return concentration;
}

float concentration;

void Oxygen_Show(void)
{
	//读取氧气浓度
    concentration = OxygenSensor_ReadConcentration();
	OLED_ShowString(3,1,"O2:");
	OLED_ShowFloatNum(3,4,concentration,5);
	OLED_ShowChar(3,9,'%');
}

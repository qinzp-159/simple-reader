#include "Remote.h"

uint16_t ADC_ConvertedValue[4];
int RemoteJIAO;
//进行ADC初始化 配置DMA请求等
//三个结构体与初始化 分别为引脚 ADC 与DMA通道
void Retome_Init(void)
{
	GPIO_InitTypeDef GPIO_lnitstructure;
	ADC_InitTypeDef ADC_lnitstructure;
	DMA_InitTypeDef DMA_InitStruct;	
	
	RCC_AHBPeriphClockCmd(DMA_CLOCK, ENABLE);//开时钟
	ADC1_RCC_APBxCmd(RCC_APB2Periph_ADC1,ENABLE);//开时钟
	ADC1_GPIO_RCC_APBxCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB,ENABLE);
	
	//第一个遥感
	GPIO_lnitstructure.GPIO_Pin=ADC_Pin_X | ADC_Pin_Y;
	GPIO_lnitstructure.GPIO_Mode=GPIO_Mode_AIN; //设置为模拟输入
	GPIO_Init(ADC1_GPIO_Base1, &GPIO_lnitstructure);

	//第二个遥感
	GPIO_lnitstructure.GPIO_Pin=ADC_Pin_X | ADC_Pin_Y;
	GPIO_lnitstructure.GPIO_Mode=GPIO_Mode_AIN; //设置为模拟输入
	GPIO_Init(ADC1_GPIO_Base2, &GPIO_lnitstructure);
	
	
	//清除之前的配置
	DMA_DeInit(ADC_DMA_CHANNEL);
	//储存器地址
	DMA_InitStruct.DMA_PeripheralBaseAddr=  (uint32_t)(&( ADCx->DR ));//取地址 把ADC的数据寄存器作为源 发送给
	//外设地址
    DMA_InitStruct.DMA_MemoryBaseAddr= (uint32_t)ADC_ConvertedValue;//传输给变量 uin32表示取地址
	//数据大小
	DMA_InitStruct.DMA_BufferSize=NumChannel;
	//传输方向 储存器到 外设  DMA_DIR_PeripheralDST意味着 外设作为目标地址
	DMA_InitStruct.DMA_DIR=DMA_DIR_PeripheralSRC;
	//储存器地址递增
	DMA_InitStruct.DMA_MemoryInc=DMA_MemoryInc_Enable;
	//外设器地址递增
	DMA_InitStruct.DMA_PeripheralInc=DMA_PeripheralInc_Disable;
	//内存数据单位
	DMA_InitStruct.DMA_MemoryDataSize=DMA_MemoryDataSize_HalfWord; //砍一半 就是十六位了 因为ADC的精准度就是16位
	//外设数据单位
	DMA_InitStruct.DMA_PeripheralDataSize=DMA_PeripheralDataSize_HalfWord;
	//DMA模式 一次传输或者循环 一次传输
	DMA_InitStruct.DMA_Mode=DMA_Mode_Circular;
	//DMA优先级 随意
	DMA_InitStruct.DMA_Priority=DMA_Priority_High;
	//使能内存到内存的传输
	DMA_InitStruct.DMA_M2M=DMA_M2M_Disable;
	
	
	DMA_Init(DMA_CHANNEL, &DMA_InitStruct);
	DMA_Cmd(DMA_CHANNEL, ENABLE);
	
	/*ADC工作参数配置*/
	//持续转换
	ADC_lnitstructure.ADC_ContinuousConvMode= ENABLE;
	//数据对齐方向
	ADC_lnitstructure.ADC_DataAlign= ADC_DataAlign_Right;
	//外部启动源
	ADC_lnitstructure.ADC_ExternalTrigConv=ADC_ExternalTrigConv_None;
	//工作模式
	ADC_lnitstructure.ADC_Mode= ADC_Mode_Independent;
	//通道开启数量
	ADC_lnitstructure.ADC_NbrOfChannel=NumChannel;
	//扫描模式
	ADC_lnitstructure.ADC_ScanConvMode= ENABLE;
	
	ADC_Init(ADCx, &ADC_lnitstructure);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div8);
	// 配置 ADC 时钟Ｎ狿 CLK2 的 8 分频，即 9MHz
	
	//配置通道转换顺序 以及时间 参数分别代表 ADCx 通道号 顺序 时间
	ADC_RegularChannelConfig(ADCx, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADCx, ADC_Channel_1, 2, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADCx, ADC_Channel_8, 3, ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADCx, ADC_Channel_9, 4, ADC_SampleTime_55Cycles5);
	//使能DMA请求
	ADC_DMACmd(ADCx, ENABLE);
	//使能ADC转换 开启转换
	ADC_Cmd(ADCx, ENABLE);
	
	
	//注意 要先校准
	ADC_ResetCalibration(ADCx);
	// 等待校准寄存器初始化完成
	while (ADC_GetResetCalibrationStatus(ADCx));
	// ADC 开始校准
	ADC_StartCalibration(ADCx);
	while (ADC_GetCalibrationStatus(ADCx));//等待校准完成
	ADC_SoftwareStartConvCmd(ADCx, ENABLE);//软件触发
}


void GetRemoteValue(void)
{ 
	//第一个遥感
	if(((int)(ADC_ConvertedValue[0])>=1500)&&((int)(ADC_ConvertedValue[0])<=3500))
	{
		if(((int)(ADC_ConvertedValue[1])>=3000)&&((int)(ADC_ConvertedValue[1])<=3200))
		{
			Serial1_Printf("1 no");
			RemoteJIAO = 0;
		}
		else if(((int)(ADC_ConvertedValue[1])>=4000)&&((int)(ADC_ConvertedValue[1])<=4100))
		{
			Serial1_Printf("1 qian");
			RemoteJIAO = 45;
		}
			
		else if(((int)(ADC_ConvertedValue[1])>=0)&&((int)(ADC_ConvertedValue[1])<=200))
		{
			Serial1_Printf("1 hou");
			RemoteJIAO = -45;
		}
	}
		
		
	else if(((int)(ADC_ConvertedValue[0])>=0)&&((int)(ADC_ConvertedValue[0])<=200))
	{
		if(((int)(ADC_ConvertedValue[1])>=3000)&&((int)(ADC_ConvertedValue[1])<=3500))
		{
			Serial1_Printf("1 zuo");
			RemoteJIAO = 90;
		}
	}	
	else if(((int)(ADC_ConvertedValue[0])>=4000))
	{
		if(((int)(ADC_ConvertedValue[1])>=3000))
		{
			Serial1_Printf("1 you");
			RemoteJIAO = -90;
		}
	}

	//第二个遥感
	if(((int)(ADC_ConvertedValue[2])>=1500)&&((int)(ADC_ConvertedValue[2])<=3500))
	{
		if(((int)(ADC_ConvertedValue[3])>=3000)&&((int)(ADC_ConvertedValue[3])<=3200))
		{
			Serial1_Printf("2 no");
			RemoteJIAO = 0;
		}
		else if(((int)(ADC_ConvertedValue[3])>=4000)&&((int)(ADC_ConvertedValue[3])<=4100))
		{
			Serial1_Printf("2 hou");
			RemoteJIAO = -135;
		}
			
		else if(((int)(ADC_ConvertedValue[3])>=0)&&((int)(ADC_ConvertedValue[3])<=200))
		{
			Serial1_Printf("2 qian");
			RemoteJIAO = 135;
		}
	}
		
		
	else if(((int)(ADC_ConvertedValue[2])>=0)&&((int)(ADC_ConvertedValue[2])<=200))
	{
		if(((int)(ADC_ConvertedValue[3])>=3000)&&((int)(ADC_ConvertedValue[3])<=3500))
		{
			Serial1_Printf("2 zuo");
			RemoteJIAO = -15;
		}
	}	
	else if(((int)(ADC_ConvertedValue[2])>=4000))
	{
		if(((int)(ADC_ConvertedValue[3])>=3000))
		{
			Serial1_Printf("2 you");
			RemoteJIAO = 15;
		}
	}
	delay_ms(50);
//	return Value;
}


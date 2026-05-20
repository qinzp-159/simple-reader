#ifndef __REMOTE_H
#define __REMOTE_H

#include "Control.h"

//定义ADC
#define	ADCx 						ADC1
#define ADC1_RCC_APBxCmd			RCC_APB2PeriphClockCmd
#define ADC1_CLK					RCC_APB2Periph_ADC1

#define ADC1_GPIO_CLK 				RCC_APB2Periph_GPIOB
#define ADC1_GPIO_Base1 			GPIOA
#define ADC1_GPIO_Base2 			GPIOB
#define ADC1_GPIO_RCC_APBxCmd		RCC_APB2PeriphClockCmd

//定义通道 

#define NumChannel                   4
#define ADC_Pin_X                    GPIO_Pin_0
#define ADC_Pin_Y                    GPIO_Pin_1

#define ADC_Pin_X_CHANNEL1			 ADC_Channel_0
#define ADC_Pin_Y_CHANNEL2			 ADC_Channel_1
#define ADC_Pin_X_CHANNEL3			 ADC_Channel_8
#define ADC_Pin_Y_CHANNEL4			 ADC_Channel_9

#define ADC_DMA_CHANNEL 			 DMA1_Channel1

//定义DMA
#define   BUFFER_SIZE 32
#define   DMA_CHANNEL  DMA1_Channel1      //用通道1 ADC1对应DMA1
#define   DMA_CLOCK    RCC_AHBPeriph_DMA1 
#define   USART_DR_ADDRESS (USART1_BASE+0x04)
//TC flag
#define   DMA_FLAG_TC  DMA1_FLAG_TC4

#define XY_STAY_X    3000   //3000-3200以内
#define XY_STAY_Y    3000	//3000-3200以内

#define XY_UP_X		 3000	//3000-3200以内
#define XY_UP_Y		 0		//0-100以内

#define XY_Down_X	 3000	//3000-3200以内
#define XY_Down_Y	 4000	//4000-4200以内

#define XY_left_X	 0		//0-100以内
#define XY_left_Y 	 3000	//3000-3200以内

#define XY_Right_X	 4000	//4000-4200以内
#define XY_Right_Y 	 3000	//3000-3200以内

void ADC_DMA_Config(void);
void Retome_Init(void);
void GetRemoteValue(void);
#endif

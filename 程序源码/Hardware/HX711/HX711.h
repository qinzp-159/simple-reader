#ifndef __HX711_H
#define __HX711_H

#include "Control.h"

#define  HX711_DATA  PBin(0)       //这里使用的DOUT引脚是B0
#define  HX711_SCK   PBout(1)      //这里使用的SCK引脚是B1
 
 
// USART GPIO 引脚宏定义
#define  HX711_GPIO_CLK            RCC_APB2Periph_GPIOB
#define  HX711_GPIO_APBxClkCmd     RCC_APB2PeriphClockCmd
	
#define  HX711_DATA_GPIO_PORT      GPIOB
#define  HX711_DATA_GPIO_PIN       GPIO_Pin_0
#define  HX711_SCK_GPIO_PORT       GPIOB   
#define  HX711_SCK_GPIO_PIN        GPIO_Pin_1
 
extern uint32_t weight;
extern uint16_t eatweight;	
void HX711_GPIO_Init(void);
uint32_t Read_HX711(void);
void Get_Tare(void);

void Get_Weight(void);





#endif

#ifndef _IIC_H
#define _IIC_H

#include "Control.h"                  // Device header

#define IIC_SCL_CLK2 						RCC_APB2Periph_GPIOA
#define IIC_SCL_PORT2 						GPIOA
#define IIC_SCL_GPIO_Pin2 				GPIO_Pin_6
#define IIC_SDA_CLK2 						RCC_APB2Periph_GPIOA
#define IIC_SDA_PORT2 						GPIOA
#define IIC_SDA_GPIO_Pin2 				GPIO_Pin_7

#define IIC_SCL_12 			GPIO_SetBits(IIC_SCL_PORT2,IIC_SCL_GPIO_Pin2)
#define IIC_SCL_02 			GPIO_ResetBits(IIC_SCL_PORT2,IIC_SCL_GPIO_Pin2)
#define IIC_SDA_12 			GPIO_SetBits(IIC_SDA_PORT2,IIC_SDA_GPIO_Pin2)
#define IIC_SDA_02 			GPIO_ResetBits(IIC_SDA_PORT2,IIC_SDA_GPIO_Pin2)
#define	IIC_SDA_READ2		GPIO_ReadInputDataBit(IIC_SDA_PORT2,IIC_SDA_GPIO_Pin2)

void IIC_GPIO_INIT2(void);
void IIC_Start2(void);
void IIC_Stop2(void);
void IIC_Send_Byte2(uint8_t byte);
void I2C_Ack2(uint8_t a);
uint8_t IIC_Receive_Byte2(void);

uint8_t IIC_Read_Byte2(uint8_t device_addr,uint8_t register_addr);
uint8_t IIC_Write_Byte2(uint8_t device_addr,uint8_t register_addr,uint8_t data);

uint8_t IIC_Read_Array2(uint8_t device_addr,u16 register_addr,uint8_t *Data,u16 Num);
uint8_t IIC_Write_Array2(uint8_t device_addr,u16 register_addr,u8 *Data,u16 Num);

extern uint8_t ack2;

#endif

#ifndef DHT11_H
#define DHT11_H
 
#include "control.h"

#define DT GPIO_Pin_5  //端口号

//PB0
#define DHT11_IO_IN()  {GPIOA->CRL&=0XFF0FFFFF;GPIOA->CRL|=8<<20;}
#define DHT11_IO_OUT() {GPIOA->CRL&=0XFF0FFFFF;GPIOA->CRL|=3<<20;} 
//此处修改参考CSDN博客
//https://blog.csdn.net/qq_39400113/article/details/112070047

//IO操作函数   
#define	DHT11_DQ_OUT PAout(5)
#define	DHT11_DQ_IN  PAin(5) 

u8 DHT11_Init(void);//初始化DHT11
u8 DHT11_Read_Data(u8 *temp,u8 *humi);//读取数据
u8 DHT11_Read_Byte(void);//读取一个字节
u8 DHT11_Read_Bit(void);//读取一位
u8 DHT11_Check(void);//检测DHT11
void DHT11_Rst(void);//复位DHT11   
void DHT11_Show(void);

#endif


#ifndef __DS3231_H
#define __DS3231_H

#include "Control.h"

// ==================== DS3231 基本定义 ====================
// DS3231 I2C地址（固定）
#define DS3231_ADDR    0xD0  

// DS3231 寄存器地址定义
#define DS3231_SEC     0x00  // 秒寄存器
#define DS3231_MIN     0x01  // 分寄存器
#define DS3231_HOUR    0x02  // 小时寄存器
#define DS3231_WEEK    0x03  // 星期寄存器
#define DS3231_DATE    0x04  // 日期寄存器
#define DS3231_MONTH   0x05  // 月份寄存器
#define DS3231_YEAR    0x06  // 年份寄存器
#define DS3231_TEMP_M  0x11  // 温度整数部分
#define DS3231_TEMP_L  0x12  // 温度小数部分

// ==================== I2C 引脚定义（PA0=SCL，PA1=SDA） ====================
#define I2C_SCL_PIN    GPIO_Pin_0
#define I2C_SDA_PIN    GPIO_Pin_1
#define I2C_GPIO_PORT  GPIOA
#define I2C_GPIO_CLK   RCC_APB2Periph_GPIOA

// I2C 软件模拟函数宏定义
#define I2C_SCL_HIGH()  GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN)
#define I2C_SCL_LOW()   GPIO_ResetBits(I2C_GPIO_PORT, I2C_SCL_PIN)
#define I2C_SDA_HIGH()  GPIO_SetBits(I2C_GPIO_PORT, I2C_SDA_PIN)
#define I2C_SDA_LOW()   GPIO_ResetBits(I2C_GPIO_PORT, I2C_SDA_PIN)
#define I2C_SDA_READ()  GPIO_ReadInputDataBit(I2C_GPIO_PORT, I2C_SDA_PIN)

// ==================== 数据结构定义 ====================
typedef struct
{
    uint8_t Second;  // 秒 0-59
    uint8_t Minute;  // 分 0-59
    uint8_t Hour;    // 时 0-23（24小时制）
    uint8_t Week;    // 星期 1-7（1=周一，7=周日）
    uint8_t Date;    // 日期 1-31
    uint8_t Month;   // 月份 1-12
    uint8_t Year;    // 年份 0-99（对应2000-2099）
    float   Temp;    // 温度（DS3231内置温度传感器）
} DS3231_TimeTypeDef;

// ==================== 函数声明 ====================
// 初始化函数
void DS3231_I2C_Init(void);          // I2C引脚初始化（PA0/PA1）
// 时间操作函数
void DS3231_WriteTime(DS3231_TimeTypeDef *Time);  // 写入时间
void DS3231_ReadTime(DS3231_TimeTypeDef *Time);   // 读取时间
float DS3231_ReadTemp(void);                      // 读取温度
// 辅助转换函数
uint8_t BCD2DEC(uint8_t bcd);                     // BCD转十进制
uint8_t DEC2BCD(uint8_t dec);                     // 十进制转BCD

void DS3231_Show(void);

#endif

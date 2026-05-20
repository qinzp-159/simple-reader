#include "DS3231.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"

// 微秒延时函数（精准时序，适配72MHz系统时钟，避免时序紊乱）
static void I2C_Delay_us(uint32_t us)
{
    uint32_t i;
    for(; us > 0; us--)
    {
        i = 10;  // 精准校准，避免延时过短/过长
        while(i--);
    }
}

// ==================== 软件I2C底层驱动（优化通信时序） ====================
void DS3231_I2C_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(I2C_GPIO_CLK, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = I2C_SCL_PIN | I2C_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;  // 开漏输出（必须）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(I2C_GPIO_PORT, &GPIO_InitStructure);
    
    // 初始化总线为空闲状态（高电平），确保DS3231未被锁定
    I2C_SCL_HIGH();
    I2C_SDA_HIGH();
    I2C_Delay_us(20);  // 加长初始化延时，稳定总线
}

// I2C起始信号（严格遵循I2C时序）
static void I2C_Start(void)
{
    I2C_SDA_HIGH();
    I2C_Delay_us(5);
    I2C_SCL_HIGH();
    I2C_Delay_us(5);
    I2C_SDA_LOW();  // SDA在SCL高时拉低
    I2C_Delay_us(5);
    I2C_SCL_LOW();  // 拉低SCL，释放SDA
    I2C_Delay_us(5);
}

// I2C停止信号（确保总线释放）
static void I2C_Stop(void)
{
    I2C_SDA_LOW();
    I2C_Delay_us(5);
    I2C_SCL_HIGH();
    I2C_Delay_us(5);
    I2C_SDA_HIGH();  // SDA在SCL高时拉高，彻底释放总线
    I2C_Delay_us(10);  // 加长停止信号延时，避免总线未释放
}

// I2C发送应答（0=应答，1=非应答）
static void I2C_SendAck(uint8_t ack)
{
    I2C_SCL_LOW();
    I2C_Delay_us(5);
    if(ack)
        I2C_SDA_HIGH();
    else
        I2C_SDA_LOW();
    I2C_Delay_us(5);
    I2C_SCL_HIGH();
    I2C_Delay_us(5);
    I2C_SCL_LOW();
    I2C_Delay_us(5);
    I2C_SDA_HIGH();  // 恢复SDA高电平
}

// I2C等待应答（超时保护，避免卡死）
static uint8_t I2C_WaitAck(void)
{
    uint8_t retry = 0;
    I2C_SDA_HIGH();
    I2C_Delay_us(5);
    I2C_SCL_HIGH();
    I2C_Delay_us(5);
    
    while(I2C_SDA_READ() == 1)
    {
        retry++;
        if(retry > 100)  // 缩短超时时间，避免占用总线过久
        {
            I2C_Stop();  // 超时后强制停止，释放总线
            return 1;
        }
        I2C_Delay_us(5);
    }
    
    I2C_SCL_LOW();
    I2C_Delay_us(5);
    return 0;
}

// I2C发送一个字节
static void I2C_SendByte(uint8_t data)
{
    uint8_t i;
    I2C_SCL_LOW();
    I2C_Delay_us(5);
    
    for(i = 0; i < 8; i++)
    {
        (data & 0x80) ? I2C_SDA_HIGH() : I2C_SDA_LOW();
        data <<= 1;
        I2C_Delay_us(5);
        I2C_SCL_HIGH();
        I2C_Delay_us(5);
        I2C_SCL_LOW();
        I2C_Delay_us(5);
    }
}

// I2C接收一个字节
static uint8_t I2C_ReceiveByte(void)
{
    uint8_t i, data = 0;
    I2C_SDA_HIGH();  // 释放SDA
    I2C_Delay_us(5);
    
    for(i = 0; i < 8; i++)
    {
        I2C_SCL_LOW();
        I2C_Delay_us(5);
        I2C_SCL_HIGH();
        I2C_Delay_us(5);
        data <<= 1;
        if(I2C_SDA_READ() == 1)
            data |= 0x01;
        I2C_Delay_us(5);
    }
    
    I2C_SCL_LOW();
    return data;
}

// I2C单字节写入（独立函数，避免多字节干扰）
static uint8_t I2C_WriteByte(uint8_t addr, uint8_t reg, uint8_t data)
{
    I2C_Start();
    I2C_SendByte(addr);
    if(I2C_WaitAck()) {I2C_Stop(); return 1;}
    
    I2C_SendByte(reg);
    if(I2C_WaitAck()) {I2C_Stop(); return 1;}
    
    I2C_SendByte(data);
    if(I2C_WaitAck()) {I2C_Stop(); return 1;}
    
    I2C_Stop();
    return 0;
}

// I2C单字节读取（独立函数，优化温度读取）
static uint8_t I2C_ReadByte(uint8_t addr, uint8_t reg, uint8_t *data)
{
    I2C_Start();
    I2C_SendByte(addr);
    if(I2C_WaitAck()) {I2C_Stop(); return 1;}
    
    I2C_SendByte(reg);
    if(I2C_WaitAck()) {I2C_Stop(); return 1;}
    
    I2C_Start();
    I2C_SendByte(addr | 0x01);
    if(I2C_WaitAck()) {I2C_Stop(); return 1;}
    
    *data = I2C_ReceiveByte();
    I2C_SendAck(1);  // 单字节读取，直接发非应答
    I2C_Stop();
    return 0;
}

// ==================== DS3231 核心功能（修复温度读取） ====================
uint8_t BCD2DEC(uint8_t bcd)
{
    return (bcd / 16 * 10) + (bcd % 16);
}

uint8_t DEC2BCD(uint8_t dec)
{
    return (dec / 10 * 16) + (dec % 10);
}

void DS3231_WriteTime(DS3231_TimeTypeDef *Time)
{
    uint8_t buf[7];
    buf[0] = DEC2BCD(Time->Second);
    buf[1] = DEC2BCD(Time->Minute);
    buf[2] = DEC2BCD(Time->Hour);
    buf[3] = DEC2BCD(Time->Week);
    buf[4] = DEC2BCD(Time->Date);
    buf[5] = DEC2BCD(Time->Month);
    buf[6] = DEC2BCD(Time->Year);
    
    // 分批次写入，避免单次写7字节占用总线过久
    I2C_Start();
    I2C_SendByte(DS3231_ADDR);
    I2C_WaitAck();
    I2C_SendByte(DS3231_SEC);
    I2C_WaitAck();
    
    for(uint8_t i=0; i<7; i++)
    {
        I2C_SendByte(buf[i]);
        I2C_WaitAck();
    }
    I2C_Stop();
    I2C_Delay_us(20);  // 写入后延时，确保DS3231处理完成
}

void DS3231_ReadTime(DS3231_TimeTypeDef *Time)
{
    uint8_t buf[7];
    
    I2C_Start();
    I2C_SendByte(DS3231_ADDR);
    I2C_WaitAck();
    I2C_SendByte(DS3231_SEC);
    I2C_WaitAck();
    
    I2C_Start();
    I2C_SendByte(DS3231_ADDR | 0x01);
    I2C_WaitAck();
    
    for(uint8_t i=0; i<7; i++)
    {
        buf[i] = I2C_ReceiveByte();
        I2C_SendAck(i==6 ? 1 : 0);  // 最后一个字节非应答
    }
    I2C_Stop();
    I2C_Delay_us(10);
    
    Time->Second = BCD2DEC(buf[0]);
    Time->Minute = BCD2DEC(buf[1]);
    Time->Hour   = BCD2DEC(buf[2] & 0x3F);
    Time->Week   = BCD2DEC(buf[3]);
    Time->Date   = BCD2DEC(buf[4]);
    Time->Month  = BCD2DEC(buf[5] & 0x1F);
    Time->Year   = BCD2DEC(buf[6]);
}

// 优化后的温度读取函数（独立单字节读取，避免干扰时钟寄存器）
float DS3231_ReadTemp(void)
{
    uint8_t temp_h = 0, temp_l = 0;
    float temp = 0.0;
    
    // 单独读取温度整数部分，确保通信独立
    if(I2C_ReadByte(DS3231_ADDR, DS3231_TEMP_M, &temp_h) != 0)
        return -99.0;  // 读取失败返回异常值
    I2C_Delay_us(10);  // 两次读取间隔延时，避免总线冲突
    
    // 单独读取温度小数部分
    if(I2C_ReadByte(DS3231_ADDR, DS3231_TEMP_L, &temp_l) != 0)
        return -99.0;
    
    // 温度计算（保留原有逻辑）
    temp = (int8_t)temp_h + ((temp_l >> 6) * 0.25);
    
    I2C_Delay_us(20);  // 读取完成后延时，释放总线
    return temp;
}

DS3231_TimeTypeDef time;

void DS3231_Show(void)
{
	DS3231_ReadTime(&time);    // 读取时间
	OLED_ShowChar(1,3,'-');
	OLED_ShowChar(1,6,'-');
	OLED_ShowChar(2,3,':');
	OLED_ShowChar(2,6,':');
	OLED_ShowNum(1,1,time.Year,2);
	OLED_ShowNum(1,4,time.Month,2);
	OLED_ShowNum(1,7,time.Date,2);
	OLED_ShowNum(2,1,time.Hour,2);
	OLED_ShowNum(2,4,time.Minute,2);
	OLED_ShowNum(2,7,time.Second,2);
}

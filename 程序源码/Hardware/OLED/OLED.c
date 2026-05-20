#include "OLED.h"
#include "OLED_Font.h"

/* 内部延时函数：适配72MHz主频，约2us延时 */
static void OLED_I2C_Delay(void)
{
    uint8_t i;
    for(i = 0; i < 10; i++);  // 可根据实际主频调整：8MHz则改为i<2
}

/* I2C引脚初始化（开漏输出） */
void OLED_I2C_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;    // I2C必需开漏输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
	
    // 初始化为高电平
    OLED_W_SCL(1);
    OLED_W_SDA(1);
}

/* I2C起始信号（带稳定延时） */
void OLED_I2C_Start(void)
{
    OLED_W_SDA(1);
    OLED_I2C_Delay();
    OLED_W_SCL(1);
    OLED_I2C_Delay();
    OLED_W_SDA(0);
    OLED_I2C_Delay();
    OLED_W_SCL(0);
    OLED_I2C_Delay();
}

/* I2C停止信号（带稳定延时） */
void OLED_I2C_Stop(void)
{
    OLED_W_SDA(0);
    OLED_I2C_Delay();
    OLED_W_SCL(1);
    OLED_I2C_Delay();
    OLED_W_SDA(1);
    OLED_I2C_Delay();
}

/* I2C发送一个字节（带时序延时） */
void OLED_I2C_SendByte(uint8_t Byte)
{
    uint8_t i;
    for (i = 0; i < 8; i++)
    {
        OLED_W_SDA(Byte & (0x80 >> i));  // 高位先行
        OLED_I2C_Delay();                // 数据稳定后再采样
        OLED_W_SCL(1);
        OLED_I2C_Delay();                // SCL高电平采样延时
        OLED_W_SCL(0);
        OLED_I2C_Delay();                // 准备下一位
    }
    // 额外时钟（不处理应答）
    OLED_W_SCL(1);
    OLED_I2C_Delay();
    OLED_W_SCL(0);
    OLED_I2C_Delay();
}

/* OLED写命令 */
void OLED_WriteCommand(uint8_t Command)
{
    OLED_I2C_Start();
    OLED_I2C_SendByte(OLED_I2C_ADDR);    // 从机地址
    OLED_I2C_SendByte(0x00);            // 写命令标志
    OLED_I2C_SendByte(Command); 
    OLED_I2C_Stop();
}

/* OLED写数据 */
void OLED_WriteData(uint8_t Data)
{
    OLED_I2C_Start();
    OLED_I2C_SendByte(OLED_I2C_ADDR);    // 从机地址
    OLED_I2C_SendByte(0x40);            // 写数据标志
    OLED_I2C_SendByte(Data);
    OLED_I2C_Stop();
}

/* 设置光标位置：Y(0~7)，X(0~127) */
void OLED_SetCursor(uint8_t Y, uint8_t X)
{
    OLED_WriteCommand(0xB0 | Y);                    // 设置页地址（Y）
    OLED_WriteCommand(0x10 | ((X & 0xF0) >> 4));    // 设置列地址高4位
    OLED_WriteCommand(0x00 | (X & 0x0F));           // 设置列地址低4位
}

/* OLED清屏 */
void OLED_Clear(void)
{  
    uint8_t i, j;
    for (j = 0; j < 8; j++)
    {
        OLED_SetCursor(j, 0);
        for(i = 0; i < 128; i++)
        {
            OLED_WriteData(0x00);
        }
    }
}

/* 显示单个字符：Line(1~4)，Column(1~16) */
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char)
{      	
    uint8_t i;
    // 上半部分
    OLED_SetCursor((Line - 1) * 2, (Column - 1) * 8);
    for (i = 0; i < 8; i++)
    {
        OLED_WriteData(OLED_F8x16[Char - ' '][i]);
    }
    // 下半部分
    OLED_SetCursor((Line - 1) * 2 + 1, (Column - 1) * 8);
    for (i = 0; i < 8; i++)
    {
        OLED_WriteData(OLED_F8x16[Char - ' '][i + 8]);
    }
}

/* 显示字符串 */
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String)
{
    uint8_t i;
    for (i = 0; String[i] != '\0'; i++)
    {
        OLED_ShowChar(Line, Column + i, String[i]);
    }
}

/* 次方函数（内部使用） */
static uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
    uint32_t Result = 1;
    while (Y--)
    {
        Result *= X;
    }
    return Result;
}

/* 显示十进制正数：Length(1~10) */
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    uint8_t i;
    for (i = 0; i < Length; i++)							
    {
        OLED_ShowChar(Line, Column + i, Number / OLED_Pow(10, Length - i - 1) % 10 + '0');
    }
}

/* 显示十进制带符号数：Length(1~10) */
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length)
{
    uint8_t i;
    uint32_t Number1;
    if (Number >= 0)
    {
        OLED_ShowChar(Line, Column, '+');
        Number1 = Number;
    }
    else
    {
        OLED_ShowChar(Line, Column, '-');
        Number1 = -Number;
    }
    for (i = 0; i < Length; i++)							
    {
        OLED_ShowChar(Line, Column + i + 1, Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0');
    }
}

/* 显示十六进制正数：Length(1~8) */
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    uint8_t i, SingleNumber;
    for (i = 0; i < Length; i++)							
    {
        SingleNumber = Number / OLED_Pow(16, Length - i - 1) % 16;
        if (SingleNumber < 10)
        {
            OLED_ShowChar(Line, Column + i, SingleNumber + '0');
        }
        else
        {
            OLED_ShowChar(Line, Column + i, SingleNumber - 10 + 'A');
        }
    }
}

/* 显示二进制正数：Length(1~16) */
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    uint8_t i;
    for (i = 0; i < Length; i++)							
    {
        OLED_ShowChar(Line, Column + i, Number / OLED_Pow(2, Length - i - 1) % 2 + '0');
    }
}

/* 显示浮点数（小数点后两位）：Length包含小数位 */
void OLED_ShowFloatNum(uint8_t Line, uint8_t Column, float Number, uint8_t Length)
{
    uint8_t i,j=0;
    int32_t Number1 = Number * 1000;  // 放大1000倍避免精度丢失
    
    if (Number < 0) Number1 = -Number1;
    
    // 显示整数部分
    for (i = 0; i < Length-3; i++)							
    {
        OLED_ShowChar(Line, Column + i, Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0');
        j++;
    }
    // 显示小数点
    OLED_ShowChar(Line,Column+Length-3, '.');
    // 显示小数部分（后两位）
    for (i = 1; i < 3; i++)							
    {
        OLED_ShowChar(Line, Column+Length-3 + i, Number1 / OLED_Pow(10, Length - j - 1) % 10 + '0');
        j++;
    }
}

/* OLED初始化（延长上电延时，提升兼容性） */
void OLED_Init(void)
{
    uint32_t i, j;
	
    // 延长上电延时：适配不同屏的启动时间
    for (i = 0; i < 5000; i++)			
    {
        for (j = 0; j < 2000; j++);
    }
	
    OLED_I2C_Init();			// 引脚初始化
	
    // OLED初始化命令集
    OLED_WriteCommand(0xAE);	// 关闭显示
    OLED_WriteCommand(0xD5);	// 设置时钟分频比
    OLED_WriteCommand(0x80);
    OLED_WriteCommand(0xA8);	// 设置多路复用率
    OLED_WriteCommand(0x3F);
    OLED_WriteCommand(0xD3);	// 设置显示偏移
    OLED_WriteCommand(0x00);
    OLED_WriteCommand(0x40);	// 设置显示开始行
    OLED_WriteCommand(0xA1);	// 左右正常显示
    OLED_WriteCommand(0xC8);	// 上下正常显示
    OLED_WriteCommand(0xDA);	// COM引脚配置
    OLED_WriteCommand(0x12);
    OLED_WriteCommand(0x81);	// 对比度设置
    OLED_WriteCommand(0xCF);
    OLED_WriteCommand(0xD9);	// 预充电周期
    OLED_WriteCommand(0xF1);
    OLED_WriteCommand(0xDB);	// VCOMH设置
    OLED_WriteCommand(0x30);
    OLED_WriteCommand(0xA4);	// 整屏显示开启
    OLED_WriteCommand(0xA6);	// 正常显示（非反色）
    OLED_WriteCommand(0x8D);	// 充电泵使能
    OLED_WriteCommand(0x14);
    OLED_WriteCommand(0xAF);	// 开启显示
		
    OLED_Clear();				// 清屏
}
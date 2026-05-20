#include "MPU6050.h"                  // Device header
#include "MPU6050_Reg.h"
#include "math.h"

#define MPU6050_ADDRESS		0xD0		//MPU6050的I2C从机地址

// 步数统计相关配置（可根据实际硬件调试）
#define ACC_THRESHOLD      1.2f        // 步数检测阈值（单位：g，建议1.0~1.5）
#define STEP_INTERVAL      300         // 最小步间隔（单位：ms，过滤连续误触发）
#define SAMPLE_INTERVAL    20          // 数据采样间隔（单位：ms）

// 定时器2计时全局变量（核心替换点）
static __IO uint32_t TIM2_Counter = 0; // 定时器2毫秒计数器

// 步数统计全局变量
static uint32_t step_count = 0;        // 总步数
static uint32_t last_step_time = 0;    // 上一次计步的时间（ms）
static float last_acc_mag = 0.0f;      // 上一次的合加速度值

/**
  * 函    数：获取定时器2的毫秒级时间
  * 返 回 值：从定时器初始化到现在的毫秒数
  */
uint32_t Get_TIM2_ms(void)
{
    return TIM2_Counter;
}
/**
  * 函    数：MPU6050写寄存器
  * 参    数：RegAddress 寄存器地址，范围：参考MPU6050手册的寄存器描述
  * 参    数：Data 要写入寄存器的数据，范围：0x00~0xFF
  * 返 回 值：无
  */
void MPU6050_WriteReg(uint8_t RegAddress, uint8_t Data)
{
	MyI2C_Start();						//I2C起始
	MyI2C_SendByte(MPU6050_ADDRESS);	//发送从机地址，读写位为0，表示即将写入
	MyI2C_ReceiveAck();					//接收应答
	MyI2C_SendByte(RegAddress);			//发送寄存器地址
	MyI2C_ReceiveAck();					//接收应答
	MyI2C_SendByte(Data);				//发送要写入寄存器的数据
	MyI2C_ReceiveAck();					//接收应答
	MyI2C_Stop();						//I2C终止
}

/**
  * 函    数：MPU6050读寄存器
  * 参    数：RegAddress 寄存器地址，范围：参考MPU6050手册的寄存器描述
  * 返 回 值：读取寄存器的数据，范围：0x00~0xFF
  */
uint8_t MPU6050_ReadReg(uint8_t RegAddress)
{
	uint8_t Data;
	
	MyI2C_Start();						//I2C起始
	MyI2C_SendByte(MPU6050_ADDRESS);	//发送从机地址，读写位为0，表示即将写入
	MyI2C_ReceiveAck();					//接收应答
	MyI2C_SendByte(RegAddress);			//发送寄存器地址
	MyI2C_ReceiveAck();					//接收应答
	
	MyI2C_Start();						//I2C重复起始
	MyI2C_SendByte(MPU6050_ADDRESS | 0x01);	//发送从机地址，读写位为1，表示即将读取
	MyI2C_ReceiveAck();					//接收应答
	Data = MyI2C_ReceiveByte();			//接收指定寄存器的数据
	MyI2C_SendAck(1);					//发送应答，给从机非应答，终止从机的数据输出
	MyI2C_Stop();						//I2C终止
	
	return Data;
}

/**
  * 函    数：MPU6050初始化
  * 参    数：无
  * 返 回 值：无
  */
void MPU6050_Init(void)
{
	MyI2C_Init();									//先初始化底层的I2C
	
	/*MPU6050寄存器初始化，需要对照MPU6050手册的寄存器描述配置，此处仅配置了部分重要的寄存器*/
	MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x01);		//电源管理寄存器1，取消睡眠模式，选择时钟源为X轴陀螺仪
	MPU6050_WriteReg(MPU6050_PWR_MGMT_2, 0x00);		//电源管理寄存器2，保持默认值0，所有轴均不待机
	MPU6050_WriteReg(MPU6050_SMPLRT_DIV, 0x09);		//采样率分频寄存器，配置采样率
	MPU6050_WriteReg(MPU6050_CONFIG, 0x06);			//配置寄存器，配置DLPF
	MPU6050_WriteReg(MPU6050_GYRO_CONFIG, 0x18);	//陀螺仪配置寄存器，选择满量程为±2000°/s
	MPU6050_WriteReg(MPU6050_ACCEL_CONFIG, 0x18);	//加速度计配置寄存器，选择满量程为±16g
}

/**
  * 函    数：MPU6050获取ID号
  * 参    数：无
  * 返 回 值：MPU6050的ID号
  */
uint8_t MPU6050_GetID(void)
{
	return MPU6050_ReadReg(MPU6050_WHO_AM_I);		//返回WHO_AM_I寄存器的值
}

/**
  * 函    数：MPU6050获取数据
  * 参    数：AccX AccY AccZ 加速度计X、Y、Z轴的数据，使用输出参数的形式返回，范围：-32768~32767
  * 参    数：GyroX GyroY GyroZ 陀螺仪X、Y、Z轴的数据，使用输出参数的形式返回，范围：-32768~32767
  * 返 回 值：无
  */
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, 
						int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ)
{
	uint8_t DataH, DataL;								//定义数据高8位和低8位的变量
	
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_XOUT_H);		//读取加速度计X轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_XOUT_L);		//读取加速度计X轴的低8位数据
	*AccX = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
	
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_YOUT_H);		//读取加速度计Y轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_YOUT_L);		//读取加速度计Y轴的低8位数据
	*AccY = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
	
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_ZOUT_H);		//读取加速度计Z轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_ZOUT_L);		//读取加速度计Z轴的低8位数据
	*AccZ = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
	
	DataH = MPU6050_ReadReg(MPU6050_GYRO_XOUT_H);		//读取陀螺仪X轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_GYRO_XOUT_L);		//读取陀螺仪X轴的低8位数据
	*GyroX = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
	
	DataH = MPU6050_ReadReg(MPU6050_GYRO_YOUT_H);		//读取陀螺仪Y轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_GYRO_YOUT_L);		//读取陀螺仪Y轴的低8位数据
	*GyroY = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
	
	DataH = MPU6050_ReadReg(MPU6050_GYRO_ZOUT_H);		//读取陀螺仪Z轴的高8位数据
	DataL = MPU6050_ReadReg(MPU6050_GYRO_ZOUT_L);		//读取陀螺仪Z轴的低8位数据
	*GyroZ = (DataH << 8) | DataL;						//数据拼接，通过输出参数返回
}

void MPU6050_GetAngle(float *Roll, float *Pitch)
{
    int16_t AccX, AccY, AccZ;
    float accX, accY, accZ;
    
    // 1. 获取加速度计原始数据
    MPU6050_GetData(&AccX, &AccY, &AccZ, NULL, NULL, NULL);
    
    // 2. 将原始数据转换为实际加速度值（单位：g）
    // 因为配置的是±16g量程，灵敏度为2048 LSB/g（手册参数）
    accX = (float)AccX / 2048.0f;
    accY = (float)AccY / 2048.0f;
    accZ = (float)AccZ / 2048.0f;
    
    // 3. 计算横滚角Roll（绕X轴）：θ = arctan(AccY / √(AccX² + AccZ²))
    *Roll = atan2(accY, sqrt(accX*accX + accZ*accZ)) * 180.0f / 3.1415926;
    
    // 4. 计算俯仰角Pitch（绕Y轴）：θ = arctan(-AccX / √(AccY² + AccZ²))
    *Pitch = atan2(-accX, sqrt(accY*accY + accZ*accZ)) * 180.0f / 3.1415926;
}

/**
  * 函    数：计算合加速度（三维加速度的模）
  * 返 回 值：合加速度（单位：g）
  */
static float MPU6050_GetAccMagnitude(void)
{
    int16_t AccX, AccY, AccZ;
    float accX, accY, accZ;
    
    MPU6050_GetData(&AccX, &AccY, &AccZ, NULL, NULL, NULL);
    
    // 转换为实际加速度值
    accX = (float)AccX / 2048.0f;
    accY = (float)AccY / 2048.0f;
    accZ = (float)AccZ / 2048.0f;
    
    // 计算合加速度 √(X²+Y²+Z²)
    return sqrt(accX*accX + accY*accY + accZ*accZ);
}

/**
  * 函    数：步数统计更新（需周期性调用，建议20ms一次）
  * 参    数：无
  * 返 回 值：无
  */
void MPU6050_StepCounter_Update(void)
{
    float current_acc_mag = MPU6050_GetAccMagnitude();
    uint32_t current_time = Get_TIM2_ms();  // 替换为定时器2的时间函数
    
    // 1. 检测峰值：当前加速度>阈值，且为上升沿（当前>上一次）
    if (current_acc_mag > ACC_THRESHOLD && current_acc_mag > last_acc_mag)
    {
        // 2. 步间隔保护：避免短时间重复计步
        if (current_time - last_step_time > STEP_INTERVAL)
        {
            step_count++;                  // 步数+1
            last_step_time = current_time; // 更新计步时间
        }
    }
    
    // 保存当前加速度，用于下一次对比
    last_acc_mag = current_acc_mag;
}

/**
  * 函    数：获取当前累计步数
  * 参    数：无
  * 返 回 值：总步数
  */
uint32_t MPU6050_GetStepCount(void)
{
    return step_count;
}

/**
  * 函    数：重置步数统计
  * 参    数：无
  * 返 回 值：无
  */
void MPU6050_ResetStepCount(void)
{
    step_count = 0;
    last_step_time = 0;
    last_acc_mag = 0.0f;
}

// 定时器2中断服务函数
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
    {
        TIM2_Counter++;  // 每1ms计数器+1
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update); // 清除中断标志
    }
}

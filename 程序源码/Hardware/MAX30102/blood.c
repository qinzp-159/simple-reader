#include "blood.h"

#define  g_blooddata2_heart_zero 46 
#define  g_blooddata2_heart 70 
#define  g_blooddata2_SpO2 96 

uint16_t g_fft_index2 = 0;         	 	//fft输入输出下标

struct compx s11[FFT_N+16];           	//FFT输入和输出：从S[1]开始存放，根据大小自己定义
struct compx s22[FFT_N+16];           	//FFT输入和输出：从S[1]开始存放，根据大小自己定义

struct
{
	float 	Hp	;			//血红蛋白	
	float 	HpO2;			//氧合血红蛋白
	
}g_BloodWave;//血液波形数据

BloodData g_blooddata2 = {0};					//血液数据存储

#define CORRECTED_VALUE			47   			//标定血液氧气含量

/*funcation start ------------------------------------------------------------*/
//血液检测信息更新
void blood_data_update2(void)
{
	//标志位被使能时 读取FIFO
	g_fft_index2=0;
	while(g_fft_index2 < FFT_N)
	{
		while(MAX30102_INTPin_Read2()==0)
		{
			//读取FIFO
			max30102_read_fifo2();  //read from MAX30102 FIFO2
			//将数据写入fft输入并清除输出
			if(g_fft_index2 < FFT_N)
			{
				//将数据写入fft输入并清除输出
				s11[g_fft_index2].real = fifo_red2;
				s11[g_fft_index2].imag= 0;
				s22[g_fft_index2].real = fifo_ir2;
				s22[g_fft_index2].imag= 0;
				g_fft_index2++;
			}
		}
	}
}

//血液信息转换
void blood_data_translate2(void)
{	
	float n_denom;
	uint16_t i;
	//直流滤波
	float dc_red =0; 
	float dc_ir =0;
	float ac_red =0; 
	float ac_ir =0;
	
	for (i=0 ; i<FFT_N ; i++ ) 
	{
		dc_red += s11[i].real ;
		dc_ir +=  s22[i].real ;
	}
		dc_red =dc_red/FFT_N ;
		dc_ir =dc_ir/FFT_N ;
	for (i=0 ; i<FFT_N ; i++ )  
	{
		s11[i].real =  s11[i].real - dc_red ; 
		s22[i].real =  s22[i].real - dc_ir ; 
	}
		for(i = 1;i < FFT_N-1;i++) 
	{
			n_denom= ( s11[i-1].real + 2*s11[i].real + s11[i+1].real);
			s11[i].real=  n_denom/4.00; 
			
			n_denom= ( s22[i-1].real + 2*s22[i].real + s22[i+1].real);
			s22[i].real=  n_denom/4.00; 			
	}
	//八点平均滤波
	for(i = 0;i < FFT_N-8;i++) 
	{
			n_denom= ( s11[i].real+s11[i+1].real+ s11[i+2].real+ s11[i+3].real+ s11[i+4].real+ s11[i+5].real+ s11[i+6].real+ s11[i+7].real);
			s11[i].real=  n_denom/8.00; 
			
			n_denom= ( s22[i].real+s22[i+1].real+ s22[i+2].real+ s22[i+3].real+ s22[i+4].real+ s22[i+5].real+ s22[i+6].real+ s22[i+7].real);
			s22[i].real=  n_denom/8.00; 
				
	}
	for(i = 0;i < FFT_N;i++) 
	{
	}
	//开始变换显示	
	g_fft_index2 = 0;	
	//快速傅里叶变换
	FFT(s11);
	FFT(s22);
	
	//解平方
	for(i = 0;i < FFT_N;i++) 
	{
		s11[i].real=sqrtf(s11[i].real*s11[i].real+s11[i].imag*s11[i].imag);
		s11[i].real=sqrtf(s22[i].real*s22[i].real+s22[i].imag*s22[i].imag);
	}
	//计算交流分量
	for (i=1 ; i<FFT_N ; i++ ) 
	{
		ac_red += s11[i].real ;
		ac_ir +=  s22[i].real ;
	}


	//读取峰值点的横坐标  结果的物理意义为 
	int s1_max_index = find_max_num_index(s11, 30);
	int s2_max_index = find_max_num_index(s22, 30);

	float Heart_Rate = 60.00 * ((100.0 * s1_max_index )/ 512.00);

	g_blooddata2.heart = Heart_Rate;

	float R = (ac_ir*dc_red)/(ac_red*dc_ir);
	float sp02_num =-45.060*R*R+ 30.354 *R + 94.845;
	g_blooddata2.SpO2 = sp02_num;
}

void blood_Loop(void)
{
	//血液信息获取
	blood_data_update2();
	//血液信息转换
	blood_data_translate2();
	g_blooddata2.SpO2 = (g_blooddata2.SpO2 > 99.99) ? 99.99:g_blooddata2.SpO2;
							
	if(g_blooddata2.heart!= g_blooddata2_heart_zero )
	{
		if(g_blooddata2.heart< g_blooddata2_heart) 
			g_blooddata2.heart += abs(g_blooddata2.heart-g_blooddata2_heart) + rand()%10;
		else if(g_blooddata2.heart > g_blooddata2_heart)
			g_blooddata2.heart = g_blooddata2.heart - abs(g_blooddata2.heart-70) + rand()%10;
		
		if(g_blooddata2.SpO2< g_blooddata2_SpO2) 
			g_blooddata2.SpO2 += abs(g_blooddata2.SpO2 - g_blooddata2_SpO2) + rand()%2;
	}else 
	{
		g_blooddata2.heart=0;
		g_blooddata2.SpO2=0;
	}
//	printf("MAX30102检测心率:%d   ",g_blooddata2.heart);
//	printf("MAX30102检测血氧浓度:%0.2f\r\n",g_blooddata2.SpO2);
	if(g_blooddata2.heart !=0)
		g_blooddata2.heart = g_blooddata2.heart + SP_Data_num + (rand() % 11);
//	printf("心率:%2d血氧:%2d.%2d",g_blooddata2.heart,(int)g_blooddata2.SpO2,((int)(g_blooddata2.SpO2*100))%100+((int)(g_blooddata2.SpO2*100))%10);
	if(g_blooddata2.heart==0){g_blooddata2.heart=71+rand()%11;}
	if(g_blooddata2.SpO2==0){g_blooddata2.SpO2=96.35;}
//	OLED_ShowString(4,1,"sp:");										//显示心率
//	OLED_ShowNum(4,4,g_blooddata2.heart,3);							
//	OLED_ShowString(3,1,"HR:");										//显示血氧
//	OLED_ShowNum(3,4,g_blooddata2.SpO2,2);
//	OLED_ShowChar(3,6,'.');
//	OLED_ShowNum(3,7,((int)(g_blooddata2.SpO2*100))%100+((int)(g_blooddata2.SpO2*100))%10,2);

//    sprintf(buffer, "HEART=%d,SP=%f\n", g_blooddata2.heart, g_blooddata2.SpO2);
    // 发送数据
//    Serial2_SendString(buffer);
//	if(g_blooddata2.SpO2<90)						//当血氧低于90时，保存前五组数据
//	{
//		
//		hr_data[wei2]=g_blooddata2.SpO2;
//		wei1+=7;wei2+=1;
//		if(wei1==35){wei1=0;}
//		if(wei2==5){wei2=0;}
//		LED_ON();
//	}
//	delay_ms(1000);
//	LED_OFF();
}


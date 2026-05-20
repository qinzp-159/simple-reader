#include "Automation.h"

unsigned char KeyNum=0,page=0,mode=0;				//页面、键值
uint16_t fan_flag=0,hot_flag=0,Atomization_flag=0,beep_flag=0;
float T;									//温度
uint16_t MQ;
extern uint8_t temp,humi;
extern BloodData g_blooddata2;
//阈值
uint16_t T_max=27;
uint16_t temp_min=20,temp_max=27;
uint16_t humi_max=70,humi_min=45;
uint16_t MQ_max=800;
uint16_t heart_min=72,heart_max=85;

//初始化OLED显示页面布局
void Page(void)//页面显示
{
	T=DS18B20_Get_Temp()/10+DS18B20_Get_Temp()%10*0.1;	//读取温度
	MQ=MY_ADC_GetValue(ADC_Channel_0);
	if(mode==0){
		OLED_ShowChar(4,15,'F');
	}else{
		OLED_ShowChar(4,15,'T');
	}
	if(page==0)
	{
		DHT11_Show();
		OLED_ShowString(2,1,"MQ:");									
		OLED_ShowNum(2,4,MQ,4);	
		OLED_ShowString(2,8,"ppm");		
		OLED_ShowString(3,1,"T:");	
		OLED_ShowFloatNum(3,3,T,5);
		OLED_ShowChar(3,8,'C');
		OLED_ShowString(4,1,"HR:");										//显示心率
		OLED_ShowNum(4,4,g_blooddata2.heart,3);	
		OLED_ShowString(4,7,"bpm");
	}
	else if(page==1)
	{
		OLED_ShowString(1,1,"SET:");	
		OLED_ShowString(2,1,"temp_max:");	
		OLED_ShowNum(3,1,temp_max,3);
	}
	else if(page==2)
	{
		OLED_ShowString(1,1,"SET:");	
		OLED_ShowString(2,1,"temp_min:");	
		OLED_ShowNum(3,1,temp_min,3);
	}
	else if(page==3)
	{
		OLED_ShowString(1,1,"SET:");	
		OLED_ShowString(2,1,"humi_max:");	
		OLED_ShowNum(3,1,humi_max,3);
	}
	else if(page==4)
	{
		OLED_ShowString(1,1,"SET:");	
		OLED_ShowString(2,1,"humi_min:");	
		OLED_ShowNum(3,1,humi_min,3);
	}
	else if(page==5)
	{
		OLED_ShowString(1,1,"SET:");	
		OLED_ShowString(2,1,"MQ_max:");	
		OLED_ShowNum(3,1,MQ_max,4);
	}
	else if(page==6)
	{
		OLED_ShowString(1,1,"SET:");	
		OLED_ShowString(2,1,"heart_max:");	
		OLED_ShowNum(3,1,heart_max,3);
	}
	else if(page==7)
	{
		OLED_ShowString(1,1,"SET:");	
		OLED_ShowString(2,1,"heart_min:");	
		OLED_ShowNum(3,1,heart_min,3);
	}
	else if(page==8)
	{
		OLED_ShowString(1,1,"SET:");	
		OLED_ShowString(2,1,"T_max:");	
		OLED_ShowNum(3,1,T_max,3);
	}
}

//系统核心自动化控制逻辑
void Automation(void)//自动化
{	
	Page();
	KeyNum=Key_GetNum();
	if(KeyNum==1)
	{
		OLED_Clear();
		page++;
		page%=9;
	}
	else if(KeyNum==2)
	{
		mode++;
		mode%=2;
		Beep_OFF();
		Fan_OFF();
		Atomization_OFF();
		Hot_off();
	}
	else if(KeyNum==3)
	{
		if(page==1)
		{
			temp_max++;
		}
		else if(page==2)
		{
			temp_min++;
		}
		else if(page==3)
		{
			humi_max++;
		}
		else if(page==4)
		{
			humi_min++;
		}
		else if(page==5)
		{
			MQ_max+=50;
		}
		else if(page==6)
		{
			heart_max++;
		}
		else if(page==7)
		{
			heart_min++;
		}
		else if(page==8)
		{
			T_max++;
		}
	}
	else if(KeyNum==4)
	{
		if(page==0)
		{
			blood_Loop();//采集心率血氧
		}	
		else if(page==1)
		{
			temp_max--;
		}
		else if(page==2)
		{
			temp_min--;
		}
		else if(page==3)
		{
			humi_max--;
		}
		else if(page==4)
		{
			humi_min--;
		}
		else if(page==5)
		{
			MQ_max-=50;
		}
		else if(page==6)
		{
			heart_max--;
		}
		else if(page==7)
		{
			heart_min--;
		}
		else if(page==8)
		{
			T_max--;
		}
	}
	if(mode==1)
	{
		if(temp>temp_max || humi>humi_max || MQ>MQ_max)
		{
			Fan_ON();
		}
		else 
		{
			Fan_OFF();
		}
		if(temp<temp_min)
		{
			Hot_on();
		}
		else
		{
			Hot_off();
		}
		if(humi<humi_min)
		{
			Atomization_ON();
		}
		else
		{
			Atomization_OFF();
		}
		if(temp>temp_max || humi>humi_max || MQ>MQ_max || temp<temp_min ||
			humi<humi_min || T>T_max || (g_blooddata2.heart>heart_max && g_blooddata2.heart!=0) || 
		(g_blooddata2.heart<heart_min && g_blooddata2.heart!=0))
		{
			Beep_ON();
			beep_flag=1;			
		}
		else
		{
			Beep_OFF();
			beep_flag=0;			
		}
	}
}



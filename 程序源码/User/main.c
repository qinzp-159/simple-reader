#include "Control.h"// 引入控制层头文件，包含硬件驱动（OLED、LED、传感器等）、OneNet通信、自动化控制等函数声明

// 宏定义：ESP8266连接NLECloud平台MQTT服务器的AT指令​
// 指令功能：建立TCP连接，目标服务器为新大陆物联网云平台MQTT地址（mqtt.nlecloud.com），端口1883（MQTT协议标准端口）
#define ESP8266_ONENET_INFO		"AT+CIPSTART=\"TCP\",\"mqtt.nlecloud.com\",1883\r\n"

void SendordceiveESP8266(void);// 函数声明：ESP8266与OneNet平台的数据收发处理函数（后续实现具体逻辑）

// 函数名称：Hardware_Init​
// 函数功能：初始化系统所有硬件外设，为数据采集、显示、控制、通信做准备
void Hardware_Init(void)
{
	OLED_Init();					//OLED初始化
	OLED_ShowString(3,4,"Waitting...");
	Key_Init();						//按键初始化
	Beep_Init();
	Uart1_Init(115200); 			//串口初始化
	Uart2_Init(115200); 			//串口初始化
	Uart3_Init(38400); 			//串口初始化
	USART_SendData(USART3, 0x8A); //向PPG模块发送启动采集命令
}

// 函数名称：OneNet_Init​
// 函数功能：初始化ESP8266模块并完成OneNet云平台接入，建立云端数据传输通道
void OneNet_Init(void)
{
	ESP8266_Init();					//初始化ESP8266模块（配置WiFi账号密码、使能透传模式等基础参数）
	OLED_Clear();					//清除OLED上的"Waiting..."提示，准备显示ESP8266初始化结果
	OLED_ShowString(2,1,"ESP8266_Init OK");
	while(ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT"))
	delay_ms(500);
	while(OneNet_DevLink())			//内部实现设备ID、密钥验证，建立MQTT连接
	delay_ms(500);
	OneNET_Subscribe();    //订阅主题，上接命令
	OLED_Clear();
}

//数据
char beep_flag=0,page=0,KeyNum,flag=0;
extern char Heart_rate,Blood_oxygen,Low_tension,High_pressure;
//阈值
char SBP_max=140,SBP_min=100,DBP_max=100,DBP_min=70;

//负责初始化系统
int main()
{
	Hardware_Init();  	//调用硬件初始化函数，完成所有外设启动
	OneNet_Init(); 		//初始化ESP8266并接入
	while(1) 			//无限循环执行，持续处理设备控制、数据收发、自动化逻辑
	{	
		SendordceiveESP8266();	//调用ESP8266数据收发函数：向OneNet上传传感器数据，同时接收云端控制指令
		Healthy_Data();
		KeyNum=Key_GetNum();
		if(KeyNum==1)
		{
			OLED_Clear();
			page++;
			page%=2;
		}
		else if(KeyNum==2)
		{
			OLED_Clear();
			flag++;
			flag%=4;
		}
		else if(KeyNum==3)
		{
			if(flag==0){
				SBP_max++;
			}else if(flag==1){
				SBP_min++;
			}else if(flag==2){
				DBP_max++;
			}else if(flag==3){
				DBP_min++;
			}
		}
		else if(KeyNum==4)
		{
			if(flag==0){
				SBP_max--;
			}else if(flag==1){
				SBP_min--;
			}else if(flag==2){
				DBP_max--;
			}else if(flag==3){
				DBP_min--;
			}
		}
		if(page==0)
		{
			OLED_ShowString(1,1,"Heart:");
			OLED_ShowString(2,1,"Blood:");
			OLED_ShowString(3,1,"SBP:");
			OLED_ShowString(4,1,"DBP:");
			OLED_ShowNum(1,7,Heart_rate,3);
			OLED_ShowNum(2,7,Blood_oxygen,3);
			OLED_ShowNum(3,5,High_pressure,3);
			OLED_ShowNum(4,5,Low_tension,3);
			OLED_ShowString(1,10,"bpm");
			OLED_ShowChar(2,10,'%');
			OLED_ShowString(3,8,"mmHg");
			OLED_ShowString(4,8,"mmHg");
		}
		else if(page==1)
		{
			OLED_ShowChar(flag+1,1,'!');
			OLED_ShowString(1,2,"SBP_max:");
			OLED_ShowString(2,2,"SBP_min:");
			OLED_ShowString(3,2,"DBP_max:");
			OLED_ShowString(4,2,"DBP_min:");
			OLED_ShowNum(1,10,SBP_max,3);
			OLED_ShowNum(2,10,SBP_min,3);
			OLED_ShowNum(3,10,DBP_max,3);
			OLED_ShowNum(4,10,DBP_min,3);
		}
		if(High_pressure>SBP_max || (High_pressure<SBP_min && High_pressure!=0) ||
			Low_tension>DBP_max || (Low_tension<DBP_min && Low_tension!=0))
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

void SendordceiveESP8266(void)		//向平台发送信息
{
	static unsigned short timeCount = 0;	//发送间隔变量
	static unsigned char *dataPtr = NULL;
	if(++timeCount >= 20)					//发送间隔1s
	{
		OneNet_SendData();					//发送数据	
		timeCount=0;
		ESP8266_Clear();
	}
	//接收控制指令与数据
	dataPtr = ESP8266_GetIPD(0);
	if(dataPtr != NULL)
		OneNet_RevPro(dataPtr);
	delay_ms(10);
}

#ifndef __CONTROL_H
#define __CONTROL_H

//系统库
#include "stm32f10x.h"
#include "stm32f10x_conf.h"
#include "stm32f10x_it.h"

//C语言库函数
#include "stdbool.h" 
#include "stdio.h"	
#include <stdarg.h>
#include "string.h"	 
#include "math.h"
#include "stdlib.h" 

//用户定义库
#include "sys.h"
#include "Delay.h"
#include "LED.h"
#include "Key.h"
#include "OLED.h" //OLED库函数
#include "Uart1.h" //蓝牙
#include "Uart2.h" //ESP8266
#include "Uart3.h"
#include "Timer.h"
#include "Beep.h"

//网络设备
#include "esp8266.h"

//协议文件
#include "onenet.h"
#include "mqttkit.h"

//算法
#include "base64.h"
#include "hmac_sha1.h"
#include "cJSON.h"

#endif 

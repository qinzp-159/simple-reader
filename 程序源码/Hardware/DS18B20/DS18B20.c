#include "ds18b20.h"					 		   

void DS18B20_Rst(void)	   
{                 
	DS18B20_IO_OUT(); //SET PA8 OUTPUT
	Clr_DS18B20_DQ_OUT; 
	delay_us(750);    
	Set_DS18B20_DQ_OUT; //DQ=1 
	delay_us(15);     //15US
}

u8 DS18B20_Check(void) 	   
{   
	u8 retry=0;
	DS18B20_IO_IN();//SET PA8 INPUT	 
	while (DS18B20_DQ_IN&&retry<200)
	{
		retry++;
		delay_us(1);
	};	 
	if(retry>=200)return 1;
	else retry=0;
	while (!DS18B20_DQ_IN&&retry<240)
	{
		retry++;
		delay_us(1);
	};
	if(retry>=240)return 1;	    
	return 0;
}
	
u8 DS18B20_Read_Bit(void) 	// read one bit
{
	u8 data;
	DS18B20_IO_OUT();//SET PA8 OUTPUT
	Clr_DS18B20_DQ_OUT; 
	delay_us(2);
	Set_DS18B20_DQ_OUT; 
	DS18B20_IO_IN();//SET PA8 INPUT
	delay_us(12);
	if(DS18B20_DQ_IN)data=1;
	else data=0;	 
	delay_us(50);           
	return data;
}

u8 DS18B20_Read_Byte(void)    // read one byte
{        
	u8 i,j,dat;
	dat=0;
	for (i=1;i<=8;i++) 
	{
		j=DS18B20_Read_Bit();
		dat=(j<<7)|(dat>>1);
	}						    
	return dat;
}

void DS18B20_Write_Byte(u8 dat)     
{             
	u8 j;
	u8 testb;
	DS18B20_IO_OUT();//SET PA0 OUTPUT;
	for (j=1;j<=8;j++) 
	{
		testb=dat&0x01;
		dat=dat>>1;
		if (testb) 
		{
			Clr_DS18B20_DQ_OUT;// Write 1
			delay_us(2);                            
			Set_DS18B20_DQ_OUT;
			delay_us(60);             
		}
		else 
		{
		Clr_DS18B20_DQ_OUT;// Write 0
		delay_us(60);             
		Set_DS18B20_DQ_OUT;
		delay_us(2);                          
		}
	}
}

void DS18B20_Start(void)// ds1820 start convert
{   						               
	DS18B20_Rst();	   
	DS18B20_Check();	 
	DS18B20_Write_Byte(0xcc);// skip rom
	DS18B20_Write_Byte(0x44);// convert
} 
	 
u8 DS18B20_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;	//GPIO

	RCC_APB2PeriphClockCmd(	RCC_APB2Periph_GPIOA, ENABLE );	 

	GPIO_InitStructure.GPIO_Pin = DS18B20_DQ_OUT_PIN;  
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(DS18B20_DQ_OUT_PORT, &GPIO_InitStructure);
	/* Deselect the PA0 Select high */
	GPIO_SetBits(DS18B20_DQ_OUT_PORT,DS18B20_DQ_OUT_PIN);
	DS18B20_Rst();
	return DS18B20_Check();
}  
	
short DS18B20_Get_Temp(void)
{
	u8 temp;
	u8 TL,TH;
	short tem;
	DS18B20_Start ();                    // ds1820 start convert
	DS18B20_Rst();
	DS18B20_Check();	 
	DS18B20_Write_Byte(0xcc);// skip rom
	DS18B20_Write_Byte(0xbe);// convert	    
	TL=DS18B20_Read_Byte(); // LSB   
	TH=DS18B20_Read_Byte(); // MSB  
	if(TH>7)
	{
		TH=~TH;
		TL=~TL; 
		temp=0;
	}
	else temp=1;	  	  
	tem=TH; 
	tem<<=8;    
	tem+=TL;
	tem=(float)tem*0.625;   
	if(temp)return tem; 
	else return -tem;    
} 


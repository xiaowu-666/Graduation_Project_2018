#include "led.h"
#include "key.h"
#include "delay.h"
#include "usart.h"
#include "timer.h"
#include "usart3.h"
#include "myiic.h"
#include "SHT2x.h"
#include "mq.h"
#include "lcd.h"
#include "oled.h"
#include "adc.h"
#include "lsens.h"
#include "gizwits_product.h"
#include "malloc.h"
#include "sdio_sdcard.h"  
#include "w25qxx.h"    
#include "ff.h"  
#include "exfuns.h"  
#include "text.h"


char Str_Buf[32];

void Gizwits_Init(void)
{
	TIM3_Int_Init(9,7999);
	usart3_init(9600);
	userInit();
	gizwitsInit();
}

int main(void)
{
	u8 adcx;
  int key;
	int MQ5,MQ135;
	float Temp,Humi;
	delay_init();
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
  uart_init(115200);
	KEY_Init();
	LED_Init();
	SHT2x_Init();
  Gizwits_Init();
	MQ_Init();
	Lsens_Init(); 
	W25QXX_Init();
	my_mem_init(SRAMIN);		//初始化内部内存池
	OLED_Init();
	exfuns_init();				//为fatfs相关变量申请内存  
 	f_mount(fs[0],"0:",1); 		//挂载SD卡 
 	f_mount(fs[1],"1:",1);
	while(font_init())
	{
	update_font(20,110,16,"0:");
  }
	OLED_Clear();
  Show_Str_Fury(0,0,128,16,(u8*)"温度:      ℃",16);
	Show_Str_Fury(0,16,128,16,(u8*)"湿度:      %",16);
	OLED_Refresh_Gram();
	while(1)
	{
		Temp=SHT2x_GetTempPoll();//获取SHT20 温度
		Humi=SHT2x_GetHumiPoll();//获取SHT20 湿度
		sprintf(Str_Buf,"%6.2f",Temp);
		OLED_ShowString(40,0,(u8*)Str_Buf,16);
		sprintf(Str_Buf,"%6.2f",Humi);
		OLED_ShowString(40,16,(u8*)Str_Buf,16);
		OLED_Refresh_Gram();
		userHandle();//用户数据采集
		gizwitsHandle((dataPoint_t*)&currentDataPoint);//协议处理
		key=KEY_Scan(0);
		MQ5=MQ5_Scan();
		MQ135=MQ135_Scan();
		if(key==KEY1_PRES)
		{
			//printf("WIFI进入AirLink连接模式\r\n");
			gizwitsSetMode(WIFI_AIRLINK_MODE);//Air-link模式接入
		}
		if(key==WKUP_PRES)
		{
			//printf("WIFI复位，请重新配置连接\r\n");
			gizwitsSetMode(WIFI_RESET_MODE);//WIFI复位
		}
		if((MQ5==0)||(MQ135==0))
		{
		  MH1=1;
	    MH2=1;

	    delay_ms(10);
		}
		else
		{
			MH1=0;
		  MH2=0;

      delay_ms(10);
		}
		adcx=Lsens_Get_Val();
		if(adcx>=10)
			GPIO_SetBits(GPIOF,GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3);
		else
			GPIO_ResetBits(GPIOF,GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3);
  }
}





#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "MyRTC.h"
#include "time.h"



void MyRTC_SetTime(void);
void MyRTC_ReadTime(void);



int main(void)
{
    OLED_Init();
    Serial_Init();
    MyRTC_Init();
uint32_t Alarm = RTC_GetCounter() + 10;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
    
    while(1)
	{
	
		RTC_SetAlarm(Alarm);
		
        Serial_SendNum(RTC_GetCounter(),8);
		Serial_SendString(" ");
		Serial_SendString("\n");
		
		Serial_SendNum(Alarm,8);
		Serial_SendString(" ");
		Serial_SendString("\n");
		
        Delay_ms(1000);
		
		PWR_EnterSTANDBYMode();
		
    }
	 
	
}




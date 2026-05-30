#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "MyRTC.h"
#include "time.h"


extern uint16_t RTC_Time[];
void MyRTC_SetTime(void);
void MyRTC_ReadTime(void);



int main(void)
{
    OLED_Init();
    Serial_Init();
    MyRTC_Init();

    
    while(1)
    {
        MyRTC_ReadTime();

        Serial_SendNum(RTC_Time[0], 4);
        Serial_SendString("年");
        
        Serial_SendNum(RTC_Time[1], 2);
        Serial_SendString("月");
        
        Serial_SendNum(RTC_Time[2], 2);
        Serial_SendString("日 ");
        
        Serial_SendNum(RTC_Time[3], 2);
        Serial_SendString(":");
        
        Serial_SendNum(RTC_Time[4], 2);
        Serial_SendString(":");
        
        Serial_SendNum(RTC_Time[5], 2);
        Serial_SendString("\r\n");  
		
	
        
        Delay_ms(1000);
    }
}




#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "key.h"
#include <string.h>
#include "LED.h"


uint8_t KeyNum;
uint8_t Serial_TXPacket[4];
char Serial_RXPacket[100];
uint8_t RXData;
int main(void)
{

	
	
OLED_Init();
OLED_ShowString(1,1,"RXData:");
Serial_Init();

	
	
	
while(1)
{

	
//if(USART_GetFlagStatus(USART1,USART_FLAG_RXNE) == SET)

//{
//	RXData =USART_ReceiveData(USART1);
//	Serial_SendByte(RXData);
//	OLED_ShowHexNum(1,1,RXData,2);

//}

if(Serial_RxFlag == 1)
{

OLED_ShowString(4,1,"                ");
OLED_ShowString(4,1,Serial_RXPacket);
if(strcmp(Serial_RXPacket,"LED_ON") == 0)
	{
	LED1_ON();
	Serial_SendString("LED_ON_OK");
	OLED_ShowString(2,1,"                ");
	OLED_ShowString(2,1,"LED_ON_OK");
	}
else if(strcmp(Serial_RXPacket,"LED_OFF") == 0)
{
	LED1_OFF();
	Serial_SendString("LED_OFF_OK");
	OLED_ShowString(2,1,"                ");
	OLED_ShowString(2,1,"LED_OFF_OK");
}
else
{
OLED_ShowString(1,1,"ERROR_cmd");
}
Serial_RxFlag = 0;
}
	
	
	
}	
}
	


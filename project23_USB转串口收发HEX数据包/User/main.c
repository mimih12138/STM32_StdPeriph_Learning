#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "key.h"


uint8_t KeyNum;
extern uint8_t Serial_TXPacket[4];
extern uint8_t Serial_RXPacket[4];
uint8_t RXData;
int main(void)
{

	
	
OLED_Init();
OLED_ShowString(1,1,"RXData:");
Serial_Init();
Serial_TXPacket[0] = 0x01;	
Serial_TXPacket[1] = 0x02;	
Serial_TXPacket[2] = 0x03;	
Serial_TXPacket[3] = 0x04;	
	
	
	
while(1)
{
KeyNum = Key_GetNum();
if(KeyNum == 1)
{
Serial_TXPacket[0]++;
Serial_TXPacket[1]++;
Serial_TXPacket[2]++;
Serial_TXPacket[3]++;
	

}
	
if (USART_GetFlagStatus(USART1,USART_FLAG_RXNE) == SET)

{
	RXData =USART_ReceiveData(USART1);
	Serial_SendByte(RXData);
	OLED_ShowHexNum(1,1,RXData,2);

}


}	
	
	
}

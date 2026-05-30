#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"



int main(void)
{

OLED_Init();
Serial_Init();
Serial_TXPacket[0] = 0x01;	
Serial_TXPacket[1] = 0x02;	
Serial_TXPacket[2] = 0x03;	
Serial_TXPacket[3] = 0x04;	
Serual_SendPacket();
while(1)
{
if(Serial_GetRxFlag() ==1)
{
OLED_ShowNum(1,1,Serial_RXPacket[0],2);
OLED_ShowNum(1,4,Serial_RXPacket[1],2);
OLED_ShowNum(1,7,Serial_RXPacket[2],2);
OLED_ShowNum(1,11,Serial_RXPacket[3],2);
}

}
}


	
	


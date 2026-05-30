#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"



int main(void)
{

OLED_Init();
Serial_Init();

	
	uint16_t ID = *((__IO uint16_t *)(0x1FFFF7E0));
	Serial_SendNum(ID,5);
	Serial_SendString(" ");
	Serial_SendString("\n");
	Serial_SendNum(ID,5);
	Serial_SendString(" ");
	Serial_SendString("\n");
	Serial_SendNum(ID,5);
	Serial_SendString(" ");
	Serial_SendString("\n");
	Serial_SendNum(ID,5);
while(1)
{
if(Serial_GetRxFlag() ==1)
{

}

}
}


	
	


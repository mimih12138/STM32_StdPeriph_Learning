#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"

uint8_t RxData;

int main(void)
{

OLED_Init();
Serial_Init();

	
	

while (1)
{
	
if(Serial_GetRxFlag() == 1)
{
RxData = Serial_GetRxData();
Serial_SendByte(RxData);
}

Serial_SendString("Running");

__WFI();
}
}
	
	


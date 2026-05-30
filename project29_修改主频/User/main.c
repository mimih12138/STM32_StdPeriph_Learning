#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"



int main(void)
{
Serial_Init();
Serial_SendNum(SystemCoreClock,10);

}


	
	


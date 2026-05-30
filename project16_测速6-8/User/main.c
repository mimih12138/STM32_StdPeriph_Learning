#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "encoder.h"
int main(void)
{
OLED_Init(); 
Timer_Init();
Encoder_Init();
OLED_ShowString(1,1,"CNT:");

while(1)
{

	
OLED_ShowSignedNum(1,1,Encoder_Get(),4);
Delay_ms(1000);
	
}	
	
	
}

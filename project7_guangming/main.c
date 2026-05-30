#include "stm32f10x.h"                  // Device header
#include <Delay.h>
#include <LED.h>
#include <key.h>
#include <light.h>
#include <OLED.h>
//fengmingqi disable : A15 B3 B4
//Delay_ms();
//ruo wo men yong B12
int main()
{
int16_t Num = 0;
light();
OLED_Init();
OLED_ShowString(1,1,"lol");
	
while(1)
{

	if(LightSensor_Get() == 1)
		{Num ++;}

OLED_ShowNum(1,1,Num,5);
Delay_ms(20);
}
}




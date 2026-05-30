#include "stm32f10x.h"                  // Device header
#include <Delay.h>
#include <LED.h>
#include <key.h>
#include "Encoder.h"
#include "OLED.h"
//fengmingqi disable : A15 B3 B4
//Delay_ms();
//ruo wo men yong B12
int main()
{
	int Num = 0;
	
	OLED_Init();
	
	Encoder_Init();
	
	
OLED_ShowString(1,1,"Num:");
while(1)
{
 Num += Encoder_GetNUmber();

OLED_ShowNum(1,5,Num,5);
}




}

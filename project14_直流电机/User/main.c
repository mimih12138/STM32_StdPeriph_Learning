#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Motor.h"
int main(void)
{
OLED_Init();
Timer_Init();
Motor_Init();
Motor_SetSpeed(60);
while(1)
{
for (int i = 0 ; i < 100 ; i++)
	{
	PWM_SetCompare(i);
	Delay_ms(10);
	
		
		
		
	}
}


}

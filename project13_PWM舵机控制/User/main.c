#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Servo.h"
#include "PWM.h"
#include "Key.h"


int main(void)
{
uint16_t Key_Num;
float angle = 0;
OLED_Init();
PWM_Init();

Servo_SetAngle(0);
while(1)
{
	Key_Num = Key_GetNum();
	if(Key_Num == 1)
	{
	angle +=20;
	
	}
	if(angle == 180)
	{
		angle = 0;
	}
	Servo_SetAngle(angle);
	Delay_ms(100);
}


}
		

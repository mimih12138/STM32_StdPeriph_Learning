#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "Timer.h"

void Servo_Init()
{

Timer_Init();
	
}


/*
0 500
180 2500void PWM_SetCompare(uint16_t compare);
*/

void Servo_SetAngle(float angle)
{

PWM_SetCompare2(angle / 180 *2000 +500);

}





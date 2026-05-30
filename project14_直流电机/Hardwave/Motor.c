#include "stm32f10x.h"                  // Device header
#include "Timer.h"

void Motor_Init()
{
GPIO_InitTypeDef GPIO_InitStruct;
GPIO_InitStruct.GPIO_Mode =GPIO_Mode_IPU;
GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 ;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//鍦ㄨ繖閲屾敼绔彛
GPIO_Init(GPIOB,&GPIO_InitStruct);//鍦ㄨ繖閲屾敼绔彛
	
Timer_Init();//设置PWM
}
void Motor_SetSpeed(int8_t speed)
{
	if(speed >= 0)
	{
	GPIO_SetBits(GPIOA,GPIO_Pin_4);
	GPIO_ResetBits(GPIOA,GPIO_Pin_5);
	PWM_SetCompare(speed);
	}
	if(speed < 0)
	{
	GPIO_SetBits(GPIOA,GPIO_Pin_5);
	GPIO_ResetBits(GPIOA,GPIO_Pin_4);
	PWM_SetCompare(-speed);
	}
	
}












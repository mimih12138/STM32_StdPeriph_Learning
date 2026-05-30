#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"

int16_t Num;
void  TIM2_IRQHandler(void);
int main(void)
{

OLED_Init();
Timer_Init();
OLED_ShowString(1,1,"Time:");


while(1)
{

TIM2_IRQHandler();
OLED_ShowNum(1,6,Num,5);
Delay_ms(30);


}	
	
}
	




void  TIM2_IRQHandler(void)
{
	//检查中断标志位置
	if(TIM_GetITStatus(TIM2,TIM_IT_Update) == SET)
	{
		Num++;
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
	
	//中断加1
	
	
}



#include "stm32f10x.h"                  // Device header
#include "Timer.h"
void Timer_Init(void)
{
	
	
	
	
TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;//时基单元的结构
NVIC_InitTypeDef NVIC_InitStruct;
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);//（时钟源：RCC内部时钟）


TIM_InternalClockConfig(TIM2);
TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);
TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//分频（）
TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up ;   //这个玩意在上方(记述方式)
TIM_TimeBaseInitStruct.TIM_Period =7200 -1; //ARR
TIM_TimeBaseInitStruct.TIM_Prescaler = 10000 -1;//PSC
TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;//重复计时器（只有高级有）
TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);

	//以上是时基单元的配置
	//以下是更新中断
TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	//NVIC
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd =ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority =2;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =1;
	NVIC_Init(&NVIC_InitStruct);
	//启动定时器
	TIM_Cmd(TIM2,ENABLE);
//中断函数
//后面在启动函数找到TIM2_IRQHandler



}
/*
void  TIM2_IRQHandler(void)
{
	//检查中断标志位置
	if(TIM_GetITStatus(TIM2,TIM_IT_Update) == SET)
	{
		
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
	
	
	
	
}

*/



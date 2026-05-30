#include "stm32f10x.h"                  // Device header
#include "Timer.h"
exturn uint16_t Num;
void Timer_Init(void)
{
GPIO_InitTypeDef GPIO_InitStruct;
TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;//时基单元的结构
NVIC_InitTypeDef NVIC_InitStruct;
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
GPIO_InitStruct.GPIO_Pin=GPIO_Pin_0;
GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;

	
	
TIM_ETRClockMode2Config(TIM1, TIM_ExtTRGPSC_OFF,TIM_ExtTRGPolarity_NonInverted,0x0F);//外部时钟
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
GPIO_Init(GPIOA,&GPIO_InitStruct);


TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//分频（）
TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up ;   //这个玩意在上方(记述方式)
TIM_TimeBaseInitStruct.TIM_Period =10 -1; //PSC
TIM_TimeBaseInitStruct.TIM_Prescaler = 1 -1;//ARR
TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;//重复计时器（只有高级有）
TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);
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

uint16_t Timer_GetCounter(void)
{
	
	return TIM_GetCounter(TIM2);
}
//给一个获取数值的





/*
void  TIM2_IRQHandler(void)
{
	//检查中断标志位置
	if(TIM_GetITStatus(TIM2,TIM_IT_Update) == SET)
	{
		Num++;
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
	
	
	
	
}

*/



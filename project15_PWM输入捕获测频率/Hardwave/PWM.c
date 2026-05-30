#include "stm32f10x.h"                  // Device header
#include "Timer.h"



//这个其实是PWM的文件，搞错了，凑合看着吧
void PWM_Init(void)
{
TIM_OCInitTypeDef TIM_OCInitStruct;//输出比较单元
TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;//时基单元的结构
NVIC_InitTypeDef NVIC_InitStruct;//NVIC
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);//TIM2
GPIO_InitTypeDef GPIO_Initstruct;
	

	//由于TIM的OC1在PA0上，所以我们要启用GPIOa
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
GPIO_Init(GPIOA,&GPIO_Initstruct);
GPIO_Initstruct.GPIO_Mode = GPIO_Mode_AF_PP;
GPIO_Initstruct.GPIO_Pin = 1;
GPIO_Initstruct.GPIO_Speed =GPIO_Speed_50MHz;
	
	
	
	
	
	

TIM_InternalClockConfig(TIM2);//在TIM上的时基单元的
TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//分频（）
TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up ;   //这个玩意在上方(记数方式)在上升阶段计数一次
TIM_TimeBaseInitStruct.TIM_Period =20000 -1; //PSC
TIM_TimeBaseInitStruct.TIM_Prescaler = 720 -1;//ARR
TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 50;//重复计时器（只有高级有）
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
//PWM的配置：

TIM_OCStructInit(&TIM_OCInitStruct);//一些数据暂不用，直接初始化
TIM_OCInitStruct.TIM_OCMode =TIM_OCMode_PWM1 ;
TIM_OCInitStruct.TIM_OCPolarity =TIM_OCPolarity_High      ;
TIM_OCInitStruct.TIM_OutputNState= TIM_OutputNState_Enable   ;
TIM_OCInitStruct.TIM_Pulse = 0x0000;//CCR

TIM_OC2Init(TIM2,&TIM_OCInitStruct);




TIM_Cmd(TIM2,ENABLE);


}


//更改占空比的函数
void PWM_SetCompare1(uint16_t compare)
{
	TIM_SetCompare1(TIM2,compare);
	
}




/*
void TIM2_IRQHandler(void)
{
	//检查中断标志位置
	if(TIM_GetITStatus(TIM2,TIM_IT_Update) == SET)
	{
		
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}

}
	*/
	

void PWM_PrescaleConfig(uint16_t prescale)//写入
{
TIM_PrescalerConfig(TIM2,prescale,TIM_PSCReloadMode_Immediate);

}




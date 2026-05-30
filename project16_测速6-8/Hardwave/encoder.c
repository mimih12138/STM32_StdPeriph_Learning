#include "stm32f10x.h"                  // Device header

void Encoder_Init(void)
{
	
	
	

//1.配置时基单元（这个部分是结构体的声明）
TIM_ICInitTypeDef TIM_ICInitStruct;
//TIM_OCInitTypeDef TIM_OCInitStruct;//输出比较单元
TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;//时基单元的结构
//NVIC_InitTypeDef NVIC_InitStruct;//NVIC
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);//TIM2
GPIO_InitTypeDef GPIO_Initstruct;
	

	
	
	
	
//由于TIM的OC1在PA0上，所以我们要启用GPIOA
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
GPIO_Initstruct.GPIO_Mode = GPIO_Mode_IPU;
GPIO_Initstruct.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;//TIM3的在pin6与pin7上
GPIO_Initstruct.GPIO_Speed =GPIO_Speed_50MHz;
GPIO_Init(GPIOA,&GPIO_Initstruct);
	
	
	
	
	
	




TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);
TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//分频（）
TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up ;   //这个玩意在上方(记数方式)在上升阶段计数一次
TIM_TimeBaseInitStruct.TIM_Period =1 - 1; //PSC
TIM_TimeBaseInitStruct.TIM_Prescaler = 65536 -1;//ARR
TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 50;//重复计时器（只有高级有）
TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
//以上是时基单元的配置
	
	
	
	
//输入捕获单元
TIM_ICStructInit(&TIM_ICInitStruct);
TIM_ICInitStruct.TIM_Channel = TIM_Channel_1;
TIM_ICInitStruct.TIM_ICFilter =0xf;//信号频率不会变化
TIM_ICInitStruct.TIM_ICPolarity = TIM_ICPolarity_Rising;
TIM_ICInitStruct.TIM_ICPrescaler = TIM_ICPSC_DIV1;
TIM_ICInitStruct.TIM_ICSelection = TIM_ICSelection_DirectTI;  //触发
TIM_ICInit(TIM3,&TIM_ICInitStruct);
//配置TRG1 TIFP1




TIM_ICInitStruct.TIM_Channel = TIM_Channel_2;
TIM_ICInitStruct.TIM_ICFilter =0xf;//信号频率不会变化
TIM_ICInitStruct.TIM_ICPolarity = TIM_ICPolarity_Rising;//与下面一个同寄存器
TIM_ICInitStruct.TIM_ICPrescaler = TIM_ICPSC_DIV1;
TIM_ICInitStruct.TIM_ICSelection = TIM_ICSelection_DirectTI;  //触发
TIM_ICInit(TIM3,&TIM_ICInitStruct);



TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);//那两个东西都是一个寄存器
//上面这玩意是配置编码器接口

TIM_Cmd(TIM3,ENABLE);

}


int16_t Encoder_Get(void)
{
int16_t temp;
temp =TIM_GetCounter(TIM3);
TIM_SetCounter(TIM3,0);
return temp;
	
}

	
	
	
	
	













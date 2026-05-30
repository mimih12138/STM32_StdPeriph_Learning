#include "stm32f10x.h"                  // Device header


void zhongduan_Init()
{
	NVIC_InitTypeDef NVIC_InitStruct;
	EXTI_InitTypeDef EXTI_InitStruct;
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//上拉
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_14;//更改端口的位置
	GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_Init(GPIOB,&GPIO_InitStruct);//更改GPIO口
	//以上都是GPIO配置
	//而我们要开始AFIO的配置
	//GPIO_ETM_MediaInterfaceConfig
	//GPIO_EXTI
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);//AFIO时钟
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource14);//EXTI的更改
	//接下来配置EXTI
	EXTI_Init(&EXTI_InitStruct);
	EXTI_InitStruct.EXTI_Line = EXTI_Line14;//第14个通向NVIC
	EXTI_InitStruct.EXTI_LineCmd =ENABLE;
	EXTI_InitStruct.EXTI_Mode =EXTI_Mode_Interrupt;//中断函数
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;
	//接下来配置NVIC
	NVIC_PriorityGroupConfig( NVIC_PriorityGroup_2);//设置分组第二级
	NVIC_InitStruct.NVIC_IRQChannel =EXTI15_10_IRQn;//EXTI10~15
	NVIC_InitStruct.NVIC_IRQChannelCmd =ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority =1;          //抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =1;					//相应优先级
	NVIC_Init(&NVIC_InitStruct);
	
	
	
	
	
	
	
	
}









#include "stm32f10x.h"                  // Device header
#include "Encoder.h"
uint16_t Encoder_Count;
int16_t Encoder_GetNUmber(void)
{
	int16_t tem;
	tem = Encoder_Count;
	Encoder_Count = 0;
return tem;
}

void Encoder_Init(void)
{

	NVIC_InitTypeDef NVIC_InitStruct;
	EXTI_InitTypeDef EXTI_InitStruct;
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//上拉
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;//更改端口的位置
	GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_Init(GPIOB,&GPIO_InitStruct);//更改GPIO口
	//以上都是GPIO配置
	//而我们要开始AFIO的配置
	//GPIO_ETM_MediaInterfaceConfig
	//GPIO_EXTI
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);//AFIO时钟
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource0);//EXTI的更改
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource1);
	//接下来配置EXTI
	EXTI_Init(&EXTI_InitStruct);
	EXTI_InitStruct.EXTI_Line = EXTI_Line0 | EXTI_Line1;//线路更改
	EXTI_InitStruct.EXTI_LineCmd =ENABLE;
	EXTI_InitStruct.EXTI_Mode =EXTI_Mode_Interrupt;//中断函数
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;
	//接下来配置NVIC
	NVIC_PriorityGroupConfig( NVIC_PriorityGroup_2);//设置分组第二级
	NVIC_InitStruct.NVIC_IRQChannel =EXTI0_IRQn;//EXTI10~15
	NVIC_InitStruct.NVIC_IRQChannelCmd =ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority =1;          //抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =1;					//相应优先级
	NVIC_Init(&NVIC_InitStruct);
	NVIC_PriorityGroupConfig( NVIC_PriorityGroup_2);//设置分组第二级
	NVIC_InitStruct.NVIC_IRQChannel =EXTI1_IRQn;//EXTI10~15
	NVIC_InitStruct.NVIC_IRQChannelCmd =ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority =1;          //抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority =2;					//相应优先级
	NVIC_Init(&NVIC_InitStruct);


}
void EXTI0_IRQHandler(void)
{
	
	if(EXTI_GetITStatus(EXTI_Line0) == SET)
	{
	EXTI_ClearITPendingBit(EXTI_Line0);
	Encoder_Count++;
	}
}
void EXTI1_IRQHandler(void)
{
	
	if(EXTI_GetITStatus(EXTI_Line1) == RESET)
	{
	EXTI_ClearITPendingBit(EXTI_Line1);
	Encoder_Count--;
	}
	
}

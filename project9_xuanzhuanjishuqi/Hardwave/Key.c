#include "stm32f10x.h"   // Device header
#include "Delay.h"


//GPIOB的pin1 or pin2
void Key_Init(void)
{
GPIO_InitTypeDef GPIO_InitStruct;
GPIO_InitStruct.GPIO_Mode =GPIO_Mode_IPU;
GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11 ;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//在这里改端口
GPIO_Init(GPIOB,&GPIO_InitStruct);//在这里改端口
	
	
}

uint8_t KeyNum()
{
uint8_t KeyNum = 0;
if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1 ) == 0)
{
Delay_ms(20);
while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1 ) == 0)
Delay_ms(20);
KeyNum = 1;

	
	
}
if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11 ) == 0)
{
Delay_ms(20);
while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11 ) == 0)
Delay_ms(20);
KeyNum = 2;
	
}
	
	return KeyNum;
}
	


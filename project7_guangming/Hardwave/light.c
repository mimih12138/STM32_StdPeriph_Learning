#include "stm32f10x.h"                  // Device header
#include "light.h"
void light(void)
{
GPIO_InitTypeDef GPIO_InitStruct;
GPIO_InitStruct.GPIO_Mode =GPIO_Mode_IPU;
GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//在这里改端口
GPIO_Init(GPIOB,&GPIO_InitStruct);//在这里改端口	
}


uint8_t LightSensor_Get(void)
{
return GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_13);
}








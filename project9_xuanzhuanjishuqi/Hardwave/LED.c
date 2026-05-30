#include "stm32f10x.h"                  // Device header
//#define ON 0
//#define OFF 1
//在GPIOA端口1
void LED_Init()
{
GPIO_InitTypeDef GPIO_InitStruct;
GPIO_InitStruct.GPIO_Mode =GPIO_Mode_Out_PP;
GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//在这里改端口
GPIO_Init(GPIOA,&GPIO_InitStruct);//在这里改端口
	
	
}
void LED1_ON()
{
GPIO_ResetBits(GPIOA,GPIO_Pin_1);
}

void LED1_OFF()
{
GPIO_SetBits(GPIOA,GPIO_Pin_1);
}
void LED2_ON()
{
GPIO_ResetBits(GPIOA,GPIO_Pin_2);
	
}
void LED2_OFF()
{
GPIO_SetBits(GPIOA,GPIO_Pin_2);
	
}
/*void LEDCmd(uint8_t* GPIOx ,  uint8_t* swich)
{


}

*/

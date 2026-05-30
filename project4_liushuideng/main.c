#include "stm32f10x.h"                  // Device header
#include <Delay.h>
//Delay_ms();
int main()
{
GPIO_InitTypeDef GPIO_InitStruct;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
GPIO_InitStruct.GPIO_Pin = GPIO_Pin_All;
GPIO_InitStruct.GPIO_Speed =GPIO_Speed_50MHz;
GPIO_Init(GPIOA,&GPIO_InitStruct);
	
GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;

while(1)
{
//GPIO_Write(GPIOA,~0x0001);
//Delay_ms(500);
//GPIO_Write(GPIOA,~0x0002);
//Delay_ms(500);
//GPIO_Write(GPIOA,~0x0004);
//Delay_ms(500);
//GPIO_Write(GPIOA,~0x0008);
//Delay_ms(500);
//GPIO_Write(GPIOA,~0x0010);
//Delay_ms(500);
//GPIO_Write(GPIOA,~0x0020);
//Delay_ms(500);
//GPIO_Write(GPIOA,~0x0040);
//Delay_ms(500);
//GPIO_Write(GPIOA,~0x0080);
//Delay_ms(500);
	
GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_RESET);
Delay_ms(1000);
GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_SET);
Delay_ms(1000);

}




}

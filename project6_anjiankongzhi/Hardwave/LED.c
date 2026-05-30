#include "stm32f10x.h"                  // Device header

void LED1_Init()
{
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void LED2_Init()
{
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void LED1_ON()
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_1);
}

void LED1_OFF()
{
    GPIO_SetBits(GPIOB, GPIO_Pin_1);
}

void LED2_ON()
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_11);  // 修正为Pin_11
}

void LED2_OFF()
{
    GPIO_SetBits(GPIOB, GPIO_Pin_11);    // 修正为Pin_11
}







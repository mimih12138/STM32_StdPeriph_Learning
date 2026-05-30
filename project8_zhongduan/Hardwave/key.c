

#include "stm32f10x.h"
#include "Delay.h"

void Key_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;       // 上拉输入
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
}

// -----------------------------
// 按键检测函数（查询法）
//
// 返回值：
// 0：无按键
// 1：PB1 按下
// 2：PB11 按下
// -----------------------------
uint8_t Key_GetNum(void)
{
    uint8_t KeyNum = 0;

    // 检测 PB1
    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
    {
        Delay_ms(20); // 去抖
        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
        {
            KeyNum = 1;
            while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0); // 等待松手
        }
    }

    // 检测 PB11
    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
    {
        Delay_ms(20);
        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
        {
            KeyNum = 2;
            while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0);
        }
    }

    return KeyNum;
}

#include "stm32f10x.h"
#include "Timer.h"

void Timer_Init(void)
{
    TIM_OCInitTypeDef TIM_OCInitStruct;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    GPIO_InitTypeDef GPIO_Initstruct;

    // 启用时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // GPIO配置
    GPIO_Initstruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Initstruct.GPIO_Pin = GPIO_Pin_0;
    GPIO_Initstruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_Initstruct);

    // 时基配置
    TIM_InternalClockConfig(TIM2);
    
    TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);
    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_Period = 100 - 1;     // ARR
    TIM_TimeBaseInitStruct.TIM_Prescaler = 720 - 1;  // PSC
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
    
    // 启用ARR预装载
    TIM_ARRPreloadConfig(TIM2, ENABLE);

    // PWM配置
    TIM_OCStructInit(&TIM_OCInitStruct);
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStruct.TIM_Pulse = 0;  // CCR初始值
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;  // 添加这行
    
    TIM_OC1Init(TIM2, &TIM_OCInitStruct);
    
    // 启用OC预装载
    TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);

    // 启动定时器
    TIM_Cmd(TIM2, ENABLE);
}

void PWM_SetCompare(uint16_t compare)
{
    TIM_SetCompare1(TIM2, compare);
}

// 如果确实需要定时器中断，保留这个函数
/*
void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        // 这里添加中断处理代码
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    }
}
*/







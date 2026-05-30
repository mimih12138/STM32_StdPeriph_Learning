#include "stm32f10x.h"
#include "Timer.h"

void PWM_Init(void)
{
    TIM_OCInitTypeDef TIM_OCInitStruct;  // 修正变量名
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
    GPIO_InitTypeDef GPIO_InitStruct;
    
    // 启用时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    // GPIO配置 - 先配置结构体再初始化
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;  // TIM2_CH2在PA1
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // 时基单元配置
    TIM_InternalClockConfig(TIM2);
    
    // 先使用默认值初始化结构体
    TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);
    
    // 然后修改需要的成员
    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_Period =100 - 1;      // ARR - 自动重装载值
    TIM_TimeBaseInitStruct.TIM_Prescaler = 720 - 1;     // PSC - 预分频器
    // TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 50; // 通用定时器没有重复计数器，删除这行
    
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);
    
    // PWM输出比较配置
    TIM_OCStructInit(&TIM_OCInitStruct);
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;  // 通用定时器用OutputState
    // TIM_OCInitStruct.TIM_OutputNState = TIM_OutputNState_Enable; // 删除这行，通用定时器没有
    TIM_OCInitStruct.TIM_Pulse = 0;  // CCR初始值
    
    TIM_OC2Init(TIM2, &TIM_OCInitStruct);  // 通道2初始化
    
    // 启用预装载
    //TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);
    //TIM_ARRPreloadConfig(TIM2, ENABLE);
    
    // 启动定时器
    TIM_Cmd(TIM2, ENABLE);
}

// 更改占空比的函数 - 修正为通道2
void PWM_SetCompare2(uint16_t compare)
{
    TIM_SetCompare2(TIM2, compare);
}

// 预分频器配置函数
void PWM_PrescaleConfig(uint16_t prescale)
{
    TIM_PrescalerConfig(TIM2, prescale, TIM_PSCReloadMode_Immediate);
}

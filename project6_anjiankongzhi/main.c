#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "key.h"
#include "OLED.h"
int main()
{
    uint8_t Key_Num;  // 改为uint8_t，因为KeyNum函数返回的是uint8_t
	OLED_Init();
    LED1_Init();
    LED2_Init();
    LED1_ON();
    Delay_ms(2000);
    LED1_OFF();
    LED2_ON();
    Delay_ms(2000);
    LED2_OFF();
    Key_Init();
	OLED_ShowString(1,1,"count:");
    while(1)
    {
        Key_Num = KeyNum();  // 去掉void
        if(Key_Num == 1)
        {
            LED1_ON();
            Delay_ms(2000);
            LED1_OFF();
        }
        if(Key_Num == 2)   // 添加按键2的处理
        {
            LED2_ON();
            Delay_ms(2000);
            LED2_OFF();
        }
		OLED_ShowNum(1,7,Key_Num,3);
    }
}


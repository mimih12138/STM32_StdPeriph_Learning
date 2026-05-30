#include "stm32f10x.h"
#include "Delay.h"
#include "LED.h"
#include "key.h"
#include "zhongduan.h"
#include "OLED.h"

uint32_t Num = 0;

int main(void)
{

    LED_Init();
    LED1_OFF();
	Key_Init();
    zhongduan_Init();
    OLED_Init();

    OLED_ShowString(1, 1, "Num:");

    while (1)
    {
        OLED_ShowNum(1, 5, Num, 3);
        Delay_ms(100);
    }
}

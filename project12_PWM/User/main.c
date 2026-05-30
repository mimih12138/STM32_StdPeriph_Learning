#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"

int main(void)
{
OLED_Init();
Timer_Init();
OLED_ShowString(1,1,"Hello");



while(1)
{
    for (int i = 0; i < 100; i++)
    {
        PWM_SetCompare(i);
        OLED_ShowNum(2, 1, i, 3);  
	
        Delay_ms(10);
		
    }
    
    for (int i = 100; i > 0; i--)
    {
        PWM_SetCompare(i);
        OLED_ShowNum(2, 1, i, 3); 
        Delay_ms(10);
		
    }
}
}



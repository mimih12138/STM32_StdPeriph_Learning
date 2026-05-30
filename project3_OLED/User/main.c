#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "oled.h"
#include "delay.h"
#include "sys.h"

   
 int main(void)
{
    delay_init();     // 延时函数初始化
    OLED_Init();      // 初始化OLED
    OLED_Clear();     // 清屏
    OLED_ShowString(0, 0, (u8 *)"Hello OLED", 16, 1); // 显示英文
    OLED_ShowNum(0, 16, 2025, 4, 16, 1);              // 显示数字
    OLED_ShowChinese(0, 32, 0, 16, 1);                // 显示第0个汉字
    while(1)
	{}
}
    

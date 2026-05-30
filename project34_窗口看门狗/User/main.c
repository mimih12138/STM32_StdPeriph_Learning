#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "Key.h"


int main(void)
{
Key_Init();
OLED_Init();
Serial_Init();

	
	
RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG,ENABLE);
WWDG_SetPrescaler(WWDG_Prescaler_8);
WWDG_SetWindowValue(0x40 | 21);        //30ms
WWDG_Enable(54 | 0x40);			//50ms

	
	
	
	
if(RCC_GetFlagStatus(RCC_FLAG_WWDGRST) == SET)
{
	
Serial_SendString("看门狗");
RCC_ClearFlag();

}
else
{
Serial_SendString("Reset");
}




while(1)
{
	Key_GetNum();
	


	Delay_ms(40);
	
	
	WWDG_SetCounter(54 | 0x40);
	
	
	
	
}
}


	
	


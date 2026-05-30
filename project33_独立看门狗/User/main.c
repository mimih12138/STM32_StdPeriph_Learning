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

	
if(RCC_GetFlagStatus(RCC_FLAG_IWDGRST) == SET)
{
Serial_SendString("看门狗");
RCC_ClearFlag();

}
else
{
Serial_SendString("Reset");
}


IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
IWDG_SetPrescaler(IWDG_Prescaler_16);
IWDG_SetReload(2500 - 1);
IWDG_ReloadCounter();
IWDG_Enable();


while(1)
{
	Key_GetNum();
	
	
	IWDG_ReloadCounter();
	Delay_ms(800);
	
	
	
	
	
	
	
}
}


	
	


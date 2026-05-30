#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "Store.h"
#include "key.h"

int main(void)
{
Key_Init();

OLED_Init();
Serial_Init();
//Serial_SendString(" ");
//Serial_SendNum(MyFlash_ReadWord(0x08000000),8);
//Serial_SendString("  ");
//Serial_SendString("\n");
//Serial_SendNum(MyFlash_ReadHalfWord(0x08000000),4);
//Serial_SendString("\n");
//Serial_SendString("   ");
//Serial_SendNum(MyFlash_ReadByte(0x08000000),4);

	
Store_Init();
	
	
	
	
	
	
	
	
	

while(1)
{
uint8_t KeyNum = Key_GetNum();

	
	
	if(KeyNum == 1)
	{
//	Serial_SendString("YES");
//	MyFlash_EraseAllPages();
	Store_Data[1] = 0x1234;
	Store_Data[2] = 0xABCD;
	Store_Save();
	
	}
	else if(KeyNum == 2)
	{
	Serial_SendString("NO");
	MyFlash_ErasePage(0x08000400);
	
	}
	
}
}


	
	


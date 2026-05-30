#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"
#include "key.h"


uint16_t ArrayWrite[] = {1234,2345};
uint16_t ArrayRead[2]; 
uint8_t KeyNum;

int main(void)
{
	
Key_Init();
RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP,ENABLE);
RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
Serial_Init();
	
	
PWR_BackupAccessCmd(ENABLE);
	
	

	

	
	
while(1)
{
	KeyNum = Key_GetNum();
	if(KeyNum == 1)
	{
	ArrayWrite[0]++;
	ArrayWrite[1]++;
	BKP_WriteBackupRegister(BKP_DR1,ArrayWrite[0]);
	BKP_WriteBackupRegister(BKP_DR2,ArrayWrite[1]);
	Serial_SendNum(ArrayWrite[0],4);
		Delay_ms(100);
	Serial_SendString(" ");
	Serial_SendNum(ArrayWrite[1],4);
	Serial_SendString(" ");
		Delay_ms(100);
	ArrayRead[0] = BKP_ReadBackupRegister(BKP_DR1);
	ArrayRead[1] = BKP_ReadBackupRegister(BKP_DR2);
		Delay_ms(100);
	Serial_SendNum(ArrayRead[0],4);
		Serial_SendString(" ");
	Serial_SendNum(ArrayRead[1],4);
		Serial_SendString(" ");
	}

}


}

	
	


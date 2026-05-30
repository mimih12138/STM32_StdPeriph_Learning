#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "W25Q64.h"
#include "serial.h"
uint8_t MID;
uint16_t DID;
uint8_t ArrayWrite[] = {0x01,0x02,0x03,0x04};
uint8_t ArrayRead[4];
int main(void)
{
	/*模块初始化*/
	Serial_Init();
	OLED_Init();		//OLED初始化
	W25Q64_Init();
	
	
	W25Q64_ReadID(&MID,&DID);
	OLED_ShowHexNum(1,1,MID,2);
	OLED_ShowHexNum(1,1,DID,4);
	W25Q64_SectorErase(0x000000);
	W25Q64_PageProgram(0x000000,ArrayWrite,4);
	W25Q64_ReadData(0x000000,ArrayRead,4);
//	Serial_SendNum((uint32_t)MID,2);
//	Serial_SendNum((uint32_t)DID,4);
	
	Serial_SendArray(ArrayWrite,4);
	Serial_SendArray(ArrayRead,4);
	
	
	while (1)
	{
		
	}
}

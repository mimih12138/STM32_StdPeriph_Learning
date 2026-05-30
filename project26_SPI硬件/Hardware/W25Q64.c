#include "stm32f10x.h"                  // Device header
#include "MySPI.h"
#include "W25Q64_Ins.h"
#include "Delay.h"
#include "Serial.h"
void W25Q64_WaitBusy(void);
void W25Q64_Init()
{
MySPI_Init();
}
	
void W25Q64_ReadID(uint8_t *MID  , uint16_t *DID)
{
	W25Q64_WaitBusy();
	MySPI_Start();
	MySPI_SwapByte(W25Q64_JEDEC_ID);//指令：读ID号
	*MID = MySPI_SwapByte(0xFF);//垃圾数值，没有用（厂商ID）
	*DID = MySPI_SwapByte(0xFF);//设备ID(高8位)
	*DID <<= 8 ;//挪到高8位
	*DID |= MySPI_SwapByte(0xFF);//低八位
	MySPI_Stop();
	W25Q64_WaitBusy();
}
void W25Q64_WriteEnable(void)
{
	MySPI_Start();
	MySPI_SwapByte(W25Q64_WRITE_ENABLE);
	MySPI_Stop();
}
	
void W25Q64_WaitBusy(void)
{
	uint32_t Timeout = 100000;	
	MySPI_Start();
	MySPI_SwapByte(W25Q64_READ_STATUS_REGISTER_1);//改寄存器最低位是BUSY
	while((MySPI_SwapByte(W25Q64_DUMMY_BYTE) & 0x01) == 0x01)
	{Timeout--;
	if(Timeout <= 0 ){
	Serial_SendString("Time out");
	break;}
	MySPI_Stop();}
}
void W25Q64_PageProgram(uint32_t Address,uint8_t *DataArray,uint16_t count)
{
	
	W25Q64_WriteEnable();	
	uint16_t i;
	MySPI_Start();
	MySPI_SwapByte(W25Q64_PAGE_PROGRAM);
//地址有
	MySPI_SwapByte(Address >> 16);
	MySPI_SwapByte(Address >> 8);
	MySPI_SwapByte(Address);
	for(i = 0 ; i <count ; i ++)
	{MySPI_SwapByte(DataArray[i]);}
	MySPI_Stop();
	W25Q64_WaitBusy();
	
}	

void W25Q64_SectorErase(uint32_t Address)
{
	W25Q64_WriteEnable();
	MySPI_Start();
	MySPI_SwapByte(W25Q64_SECTOR_ERASE_4KB);	
	MySPI_SwapByte(Address >> 16);
	MySPI_SwapByte(Address >> 8);
	MySPI_SwapByte(Address);
	MySPI_Stop();
	W25Q64_WaitBusy();
	
}

void W25Q64_ReadData(uint32_t Address,uint8_t *DataArray,uint32_t count)
{
	W25Q64_WaitBusy();
	uint32_t i;
	MySPI_Start();
	MySPI_SwapByte(W25Q64_READ_DATA);
	//地址有
	MySPI_SwapByte(Address >> 16);
	MySPI_SwapByte(Address >> 8);
	MySPI_SwapByte(Address);
	for (i = 0 ; i < count; i ++)
	  	{
		DataArray[i] = MySPI_SwapByte(W25Q64_DUMMY_BYTE);
		}
		MySPI_Stop();
}






















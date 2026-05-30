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
    Serial_Init();
    OLED_Init();
    W25Q64_Init();
    
    // 首先验证芯片ID读取
    W25Q64_ReadID(&MID, &DID);
    Serial_SendString("MID: ");
    Serial_SendNum(MID, 2);
    Serial_SendString(", DID: ");
    Serial_SendNum(DID, 4);
    Serial_SendString("\r\n");
    
    // 正常W25Q64的ID应该是：MID=0xEF, DID=0x4017
    if(MID == 0xEF && DID == 0x4017) {
        Serial_SendString("W25Q64 ID Verified OK\r\n");
    } else {
        Serial_SendString("W25Q64 ID Error!\r\n");
        while(1); // 停止执行
    }
    
    // 继续后续操作...
}


#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "MPU6050.h"
#include "Serial.h"
int main(void)
{
OLED_Init();
Serial_Init();
MPU6050_Init();
uint8_t ID = MPU6050_ReadRag(0x75);
OLED_ShowHexNum(1,1,ID,2);
Delay_ms(2000);
MPU6050_WriteReg(0x19,0xAA);
ID = MPU6050_ReadRag(0x19);

Serial_SendNum(ID,10);
OLED_ShowHexNum(2,1,ID,3);
while(1)
{
Serial_SendNum(ID,10);
Delay_ms(1000);

}
	
	
}

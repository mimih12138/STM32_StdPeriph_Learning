#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "serial.h"



int main(void)
{
//uint8_t MyArray[] = {0x42,0x43,0x44,0x45};
OLED_Init();
//char string[100];
Serial_Init();
int16_t a = 0;
	
Serial_SendByte(0x41);//目前只能打印一个数
//Serial_SendArray(MyArray,4);
////Serial_SendString("Hello world");
//Serial_SendNum(1934,4);
//	

//printf("Num=%d\r\n",666);

//sprintf(string,"Num=%d\r\n",666);
//Serial_SendString(string);
//Serial_SendByte('a');
//	
//	
//Serial_Printf("你好，世界");
while(1)
{
 while(a < 1000)
 {
	 a+=10;
	Delay_ms(10);
	 Serial_SendByte(a);
 }
 while(a > -1000)
 {
	 a-=10;
	Delay_ms(10);
	 Serial_SendByte(a);
 }

}	
	
	
}

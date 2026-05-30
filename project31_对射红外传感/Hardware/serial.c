#include "stm32f10x.h"                  
#include <stdio.h>
#include <stdarg.h>
uint8_t Serial_RxData;
uint8_t Serial_RxFlag;
uint8_t Serial_TXPacket[4];
uint8_t Serial_RXPacket[4];
void Serial_Init(void)
{
	
	
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStruct;
	NVIC_InitTypeDef NVIC_InitStructure;
    
    // 时钟使能 - USART1 和 GPIOA 都在 APB2
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 配置 TX 引脚 (PA9) - 复用推挽输出
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置 RX 引脚 (PA10) - 浮空输入或上拉/下拉输入
	//接收函数
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;  // 浮空输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // USART 配置
    USART_InitStruct.USART_BaudRate = 9600;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;  // 启用收发
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	//接收有查询和中断两种状态
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);
    
	
    USART_Init(USART1, &USART_InitStruct);
    USART_Cmd(USART1, ENABLE);
	
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	
	NVIC_InitStructure.NVIC_IRQChannel =USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd =ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority =1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;
	
	
	NVIC_Init(&NVIC_InitStructure);
	
	
	
	
}

// 修正函数名拼写
void Serial_SendByte(uint8_t Byte)
{
    USART_SendData(USART1, Byte);
    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) != SET);
}

void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
    uint16_t i;
    for (i = 0; i < Length; i++)
    {
        Serial_SendByte(Array[i]);
    }
}

void Serial_SendString(char *String)
{
    for (int i = 0; String[i] != 0; i++)
    {
        Serial_SendByte(String[i]);
    }
}

uint32_t Serial_Pow(uint32_t X, uint32_t Y)
{
    uint32_t result = 1;
    while(Y--)
    {
        result *= X;
    }
    return result;
}

void Serial_SendNum(uint32_t Number, uint8_t Length)
{
    uint8_t i;
    for(i = 0; i < Length; i++)
    {
        Serial_SendByte(Number / Serial_Pow(10, Length - 1 - i) % 10 + '0');
    }
}

int fputc(int ch, FILE *f)
{
    Serial_SendByte(ch);
    return ch;
}
void Serial_Printf(char *format,...)
{
	char string[100];
	va_list arg;
	va_start (arg,format);
	vsprintf(string,format,arg);
	va_end(arg);
	Serial_SendString(string);
	
}

uint8_t Serial_GetRxFlag(void)
{

if(Serial_RxFlag == 1)
{
	Serial_RxFlag = 0;
	return 1;
}
return 0; 
}

 

void USART1_IRQHandler(void)//中断
{
	
static uint8_t RxState = 0;
static uint8_t pRxPacket = 0;
uint8_t RxData = USART_ReceiveData(USART1);	
if(USART_GetITStatus(USART1,USART_IT_RXNE) == SET)
{

USART_ClearITPendingBit(USART1,USART_IT_RXNE);


		if(RxState == 0)
		{
		 if(RxData == 0xFF)
		 {
			 RxState = 1;
			 pRxPacket = 0;
		 }
		}
		else if(RxState == 1)
		{
		Serial_RXPacket[pRxPacket] = RxData;
		pRxPacket++;
		if(pRxPacket >= 4)
		{
			RxState = 2;
		}
		}
		else if(RxState == 2)
		{
			if(RxData == 0xFE)
			{
				Serial_RxFlag = 1;
				RxState = 0;
			}
			
		}

}
}
//加上包头包尾
void Serual_SendPacket(void)
{
Serial_SendByte(0xFF);
Serial_SendArray(Serial_TXPacket,4);
Serial_SendByte(0xFE);

}

uint8_t Serial_GetRxData(void)
{
    // 等待直到接收到数据（RXNE标志置位）
    while (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == RESET)
    {
        // 可以在这里添加超时检测，避免永久阻塞
        // 如果需要非阻塞版本，可以移除while循环并返回特定值表示无数据
    }
    
    // 读取并返回接收到的数据
    return (uint8_t)USART_ReceiveData(USART1);
}


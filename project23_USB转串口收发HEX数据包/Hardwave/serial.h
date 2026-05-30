#ifndef __serial_H
#define __serial_H

#include <stdio.h>
void Serial_Init(void);
void Serial_SendByte(uint8_t Byte);
void Serial_SendArray(uint8_t *Array, uint16_t Length);
void Serial_SendString(char *String);
void Serial_SendNum(uint32_t Number, uint8_t Length);
int fputc(int ch, FILE *f);
void Serial_Printf(char *format,...);
uint8_t Serial_GetRxFlag(void);
uint8_t Serial_GetRxData(void);
extern uint8_t Serial_RxData;
extern uint8_t Serial_RxFlag;
extern uint8_t Serial_TXPacket[4];
extern uint8_t Serial_RXPacket[4];








#endif

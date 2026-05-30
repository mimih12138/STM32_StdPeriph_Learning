#include "stm32f10x.h"                  // Device header
#include "MyI2C.h"
#include "MPU6050_Reg.h"
#define MPU_ADDRESS 0xD0

void MPU6050_WriteReg(uint8_t RagAddress , uint8_t Data )
{
MyI2C_Start();
MyI2C_SendByte(MPU_ADDRESS);
MyI2C_ReceiveAck();
MyI2C_SendByte(RagAddress);
MyI2C_ReceiveAck();
MyI2C_SendByte(Data);
MyI2C_ReceiveAck();
MyI2C_Stop();
}

uint8_t MPU6050_ReadRag(uint8_t RagAddress)
{
uint8_t DATA;
MyI2C_Start();
MyI2C_SendByte(MPU_ADDRESS);
MyI2C_ReceiveAck();
MyI2C_SendByte(RagAddress);
MyI2C_ReceiveAck();

MyI2C_Start();
MyI2C_SendByte(MPU_ADDRESS | 0x01);
MyI2C_ReceiveAck();
DATA = MyI2C_Receive();
MyI2C_SendByte(1);
MyI2C_Stop();

return DATA;
}


void MPU6050_Init()
{
MyI2C_Init();
MPU6050_WriteReg(MPU6050_PWR_MGMT_1,0x01);//给电源管理寄存器
MPU6050_WriteReg(MPU6050_PWR_MGMT_2,0x00);
MPU6050_WriteReg(MPU6050_SMPLRT_DIV,0x09);//采样率分频
MPU6050_WriteReg(MPU6050_CONFIG,0x06);//配置寄存器，数字低通滤波器
MPU6050_WriteReg(MPU6050_GYRO_CONFIG,0x18);//陀螺仪
MPU6050_WriteReg(MPU6050_ACCEL_CONFIG,0x18);//加速度
}
void MPU6050_GetData(int16_t *AccX,int16_t *AccY,int16_t *AccZ,int16_t *GyroX,int16_t *GyroY,int16_t *GyroZ)
{
uint8_t DATAH,DATAL;
DATAH = MPU6050_ReadRag(MPU6050_ACCEL_XOUT_H);
DATAL = MPU6050_ReadRag(MPU6050_ACCEL_XOUT_L);
*AccX = (DATAH << 8) | DATAL;//这是什么

DATAH = MPU6050_ReadRag(MPU6050_ACCEL_YOUT_H);
DATAL = MPU6050_ReadRag(MPU6050_ACCEL_YOUT_L);
*AccY = (DATAH << 8) | DATAL;//这是什么
	
DATAH = MPU6050_ReadRag(MPU6050_ACCEL_ZOUT_H);
DATAL = MPU6050_ReadRag(MPU6050_ACCEL_ZOUT_L);
*AccZ = (DATAH << 8) | DATAL;
	
DATAH = MPU6050_ReadRag(MPU6050_GYRO_XOUT_H);
DATAL = MPU6050_ReadRag(MPU6050_GYRO_XOUT_L);
*GyroX = (DATAH << 8) | DATAL;

DATAH = MPU6050_ReadRag(MPU6050_GYRO_YOUT_H);
DATAL = MPU6050_ReadRag(MPU6050_GYRO_YOUT_L);
*GyroY = (DATAH << 8) | DATAL;
	
DATAH = MPU6050_ReadRag(MPU6050_GYRO_ZOUT_H);
DATAL = MPU6050_ReadRag(MPU6050_GYRO_ZOUT_L);
*GyroZ = (DATAH << 8) | DATAL;
}




uint8_t MPU6050_GetID(void)
{

return MPU6050_ReadRag(MPU6050_WHO_AM_I);

}



#include "stm32f10x.h"                  // Device header
#include "MPU6050_Reg.h"
#define MPU_ADDRESS 0xD0

void MPU6050_WriteReg(uint8_t RagAddress , uint8_t Data )
{

	I2C_GenerateSTART(I2C2,ENABLE);
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_MODE_SELECT)!=SUCCESS);
	
	I2C_Send7bitAddress(I2C2,MPU_ADDRESS,I2C_Direction_Transmitter);
	//不用应答
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED)!=SUCCESS);
	
	I2C_SendData(I2C2,RagAddress);
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_BYTE_TRANSMITTING)!=SUCCESS);
	
	I2C_SendData(I2C2,Data);
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_BYTE_TRANSMITTED)!=SUCCESS);
	
	I2C_GenerateSTOP(I2C2,ENABLE);
}

uint8_t MPU6050_ReadRag(uint8_t RagAddress)
{
//uint8_t DATA;
//MyI2C_Start();
//MyI2C_SendByte(MPU_ADDRESS);
//MyI2C_ReceiveAck();
//MyI2C_SendByte(RagAddress);
//MyI2C_ReceiveAck();

//MyI2C_Start();
//MyI2C_SendByte(MPU_ADDRESS | 0x01);
//MyI2C_ReceiveAck();
//DATA = MyI2C_Receive();
//MyI2C_SendByte(1);
//MyI2C_Stop();
//return DATA;
	uint32_t Timeout = 10000;
	I2C_GenerateSTART(I2C2,ENABLE); 
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_MODE_SELECT)!=SUCCESS)
	{
		Timeout--;
		if(Timeout <= 0)
		{break;}
	}
	
	I2C_Send7bitAddress(I2C2,MPU_ADDRESS,I2C_Direction_Transmitter);
	//不用应答
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED)!=SUCCESS)
		{
		Timeout--;
		if(Timeout <= 0)
		{break;}
	}
	
	
	I2C_SendData(I2C2,RagAddress);
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_BYTE_TRANSMITTING)!=SUCCESS)
		{
		Timeout--;
		if(Timeout <= 0)
		{break;}
	}
	
	
	I2C_GenerateSTART(I2C2,ENABLE);
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_MODE_SELECT)!=SUCCESS)
		{
		Timeout--;
		if(Timeout <= 0)
		{break;}
	}
	
	
	I2C_Send7bitAddress(I2C2,MPU_ADDRESS,I2C_Direction_Receiver);
	while(I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED)!=SUCCESS)
		{
		Timeout--;
		if(Timeout <= 0)
		{break;}
		}
	
	uint8_t DATA = I2C_ReceiveData(I2C2);
	
	I2C_AcknowledgeConfig(I2C2,ENABLE);
	
	
	return DATA;
}


void MPU6050_Init()
{
	I2C_InitTypeDef I2C_InitStructure;
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10|GPIO_Pin_11;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_Init(GPIOB, &GPIO_InitStruct);


	
	I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
	I2C_InitStructure.I2C_AcknowledgedAddress =  I2C_AcknowledgedAddress_7bit;
	I2C_InitStructure.I2C_ClockSpeed = 50000;
	I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_16_9;
	I2C_InitStructure. I2C_Mode = I2C_Mode_I2C;
	I2C_InitStructure.I2C_OwnAddress1 = 0x00;
	I2C_Init(I2C2,&I2C_InitStructure);
	
	I2C_Cmd(I2C2,ENABLE);
	
RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2,ENABLE);
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);	
	





	
	
	
	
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


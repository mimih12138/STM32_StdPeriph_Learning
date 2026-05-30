#include "stm32f10x.h"                  // Device header

void AD_Init(void)
{
GPIO_InitTypeDef GPIO_InitStrct;
ADC_InitTypeDef ADC_InitStrct;


RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
RCC_ADCCLKConfig(RCC_PCLK2_Div6);
//ADC1 ADCCLK
	
	
GPIO_InitStrct.GPIO_Mode =GPIO_Mode_AIN;//ADC专属（模拟输入）
GPIO_InitStrct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
GPIO_InitStrct.GPIO_Speed =GPIO_Speed_50MHz;
GPIO_Init(GPIOA,&GPIO_InitStrct);
	
	
	
//在通道接入规则组
//这个可以复制多次来填充部分



//结构体初始话ADC
ADC_InitStrct.ADC_Mode = ADC_Mode_Independent; //独立或双ADC
ADC_InitStrct.ADC_DataAlign =ADC_DataAlign_Right ;
ADC_InitStrct.ADC_ExternalTrigConv =ADC_ExternalTrigConv_None ;//控制外部出发的玩意（这个是软件触发）
ADC_InitStrct.ADC_ContinuousConvMode =DISABLE;//次数
ADC_InitStrct.ADC_ScanConvMode =DISABLE;//扫描模式，若想搞连续扫描：enable
ADC_InitStrct.ADC_NbrOfChannel = 1;



ADC_Init(ADC1,&ADC_InitStrct);




ADC_Cmd(ADC1,ENABLE);


//校准
ADC_ResetCalibration(ADC1);
while(ADC_GetResetCalibrationStatus(ADC1) == SET)//判断这个玩意的状态，复位成功后再继续
{}

ADC_StartCalibration(ADC1);//奶奶的启动!
while(ADC_GetCalibrationStatus(ADC1) == SET)//等待校准完成
{}	


//ADC_SoftwareStartConvCmd(ADC1,ENABLE);//软件（若改成连续就挪到外面）
}
	
uint16_t AD_GetValue(uint8_t ADC_Channel)
{
	ADC_RegularChannelConfig(ADC1, ADC_Channel, 1, ADC_SampleTime_239Cycles5);	//在每次转换前，根据函数形参灵活更改规则组的通道1
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);					//软件触发AD转换一次
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);	//等待EOC标志位，即等待AD转换结束
	return ADC_GetConversionValue(ADC1);					//读数据寄存器，得到AD转换的结果
}







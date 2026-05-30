#include "stm32f10x.h"                  // Device header


uint16_t AD_Value[4];

void AD_Init(void)
{
DMA_InitTypeDef DMA_InitStructure;	
GPIO_InitTypeDef GPIO_InitStrct;
ADC_InitTypeDef ADC_InitStrct;

RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
RCC_ADCCLKConfig(RCC_PCLK2_Div6);
//ADC1 ADCCLK
	
	
GPIO_InitStrct.GPIO_Mode =GPIO_Mode_AIN;//ADC专属（模拟输入）
GPIO_InitStrct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
GPIO_InitStrct.GPIO_Speed =GPIO_Speed_50MHz;
GPIO_Init(GPIOA,&GPIO_InitStrct);
	
	
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3, ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 4, ADC_SampleTime_239Cycles5);
//在通道接入规则组
//这个可以复制多次来填充部分



//结构体初始话ADC
ADC_InitStrct.ADC_Mode = ADC_Mode_Independent; //独立或双ADC
ADC_InitStrct.ADC_DataAlign =ADC_DataAlign_Right ;
ADC_InitStrct.ADC_ExternalTrigConv =ADC_ExternalTrigConv_None ;//控制外部出发的玩意（这个是软件触发）
ADC_InitStrct.ADC_ContinuousConvMode =ENABLE;//次数(连续或不连续)
ADC_InitStrct.ADC_ScanConvMode =ENABLE;//扫描模式，若想搞连续扫描：enable
ADC_InitStrct.ADC_NbrOfChannel = 4;//点了几份菜



ADC_Init(ADC1,&ADC_InitStrct);


 // 你的实现代码
   
    
    
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;//ADC的DR寄存器
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)AD_Value;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.DMA_BufferSize = 4;//次数
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;	
      
   
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
	
    
    // 调用标准库的DMA初始化函数
    DMA_Init(DMA1_Channel1, &DMA_InitStructure);
    DMA_Cmd(DMA1_Channel1, ENABLE);

//开启ADC到DMA的通道

ADC_DMACmd(ADC1,ENABLE);

ADC_Cmd(ADC1,ENABLE);


//校准
ADC_ResetCalibration(ADC1);
while(ADC_GetResetCalibrationStatus(ADC1) == SET)//判断这个玩意的状态，复位成功后再继续
{}

ADC_StartCalibration(ADC1);//奶奶的启动!
while(ADC_GetCalibrationStatus(ADC1) == SET)//等待校准完成
{}	


ADC_SoftwareStartConvCmd(ADC1,ENABLE);//软件（若改成连续就挪到外面）
}
	
void AD_GetValue(void)
{
	//重新写入传输寄存器
	DMA_Cmd(DMA1_Channel1, DISABLE);
	DMA_SetCurrDataCounter(DMA1_Channel1,4);
    DMA_Cmd(DMA1_Channel1, ENABLE);	
					//软件触发AD转换一次
	while(DMA_GetFlagStatus(DMA1_FLAG_TC1)==RESET);
	DMA_ClearFlag(DMA1_FLAG_TC1);
}







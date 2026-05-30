#include "stm32f10x.h"                  // Device header
#include "time.h"
uint16_t RTC_Time[] = {2025,11,27,21,31,10};

void MyRTC_SetTime(void);


void MyRTC_Init(void)
{
RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP,ENABLE);
RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);


	
PWR_BackupAccessCmd(ENABLE);
	
if(BKP_ReadBackupRegister(BKP_DR1) != 0x0001)
{
	
	RCC_LSEConfig(RCC_LSE_ON);

while(RTC_GetFlagStatus(RTC_FLAG_RTOFF) != SET);
	
RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
RCC_RTCCLKCmd(ENABLE);
	
RTC_WaitForSynchro();
RTC_WaitForLastTask();
	
RTC_SetPrescaler(32768 - 1);
RTC_WaitForLastTask();

//RTC_SetCounter(00000000);
//RTC_WaitForLastTask();

MyRTC_SetTime();
BKP_WriteBackupRegister(BKP_DR1,0x0001);
	
}
	
else	
{
RTC_WaitForSynchro();
RTC_WaitForLastTask();
}


	}

void MyRTC_SetTime(void)
{
	
time_t time_cnt;
struct tm time_Date;
time_Date.tm_year = RTC_Time[0] - 1900;
time_Date.tm_mon= RTC_Time[1] - 1;
time_Date.tm_mday = RTC_Time[2];
time_Date.tm_hour = RTC_Time[3];
time_Date.tm_min = RTC_Time[4];
time_Date.tm_sec = RTC_Time[5];

time_cnt = mktime(&time_Date);//-8 *60 *60
	
	

RTC_SetCounter(time_cnt);
RTC_WaitForLastTask();

}

void MyRTC_ReadTime(void)
{
	
time_t time_cnt;
struct tm time_Date;

time_cnt = RTC_GetCounter();
	
time_Date = *localtime(&time_cnt);//+8 *60*60时区偏移
	
RTC_Time[0] = time_Date.tm_year +1900;
RTC_Time[1] = time_Date.tm_mon + 1;
RTC_Time[2] = time_Date.tm_mday;
RTC_Time[3] = time_Date.tm_hour;
RTC_Time[4] = time_Date.tm_min;
RTC_Time[5] = time_Date.tm_sec;

	
	
}
	
	






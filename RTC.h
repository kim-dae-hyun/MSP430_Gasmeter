#ifndef __RTC__H
#define __RTC__H

void RTC_Init(void);
void RTC_SETTING(void);
void  RTC_Read(void);
void  RTC_Write(void);
void RTC_TimerProcess(void);
void Module_HW_Reset_Process(void);
void RTC_OneSecondTimerProcess(void);
#endif

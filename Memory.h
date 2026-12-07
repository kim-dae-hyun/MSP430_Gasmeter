#ifndef __MEMORY__H
#define __MEMORY__H

#include "Protocol.h"

void Restore_Config(void);
void Save_Config(void);
void Save_GaseData_InMemory(reP_NORMAL_READ* pData, uint8_t bSec);
void Save_GasFlow_Data(void);
#ifdef FEATURE_LOG_SAVE
void Log_Save(uint8_t  *SaveStr, uint16_t len , char dir);
void Send_LogData(void);
void Send_GasData(void);
#endif

#endif

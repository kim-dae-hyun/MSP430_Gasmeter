#include "Cust_lgit_target.h"
#include <msp430.h>
#include <string.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Memory.h"
#include "Util.h"
#include "Uart.h"
#include "FotaAddressDef.h"
#include "Meter_function.h"
#include "esiCalibration.h"
#include "InfoMemory.h"

void Restore_Config(void)
{
 	if(SAVED_COUNTER_Fram != 0xFFFF) //한번도 저장이 안된 상태..
	{
	  	Save_Counter = SAVED_COUNTER_Fram;
		Sent_Counter = SENT_COUNTER_Fram;
	}
	else
	{
		Save_GasFlow_Data();
		Sent_Counter = 1;
		SENT_COUNTER_Fram = 1;
	}

	#ifdef FEATURE_LOG_SAVE
	if(Logo_Length_Fram != 0xFFFF)
		LogDataLen = Logo_Length_Fram;	 // for new 
#endif
#ifdef FEATURE_UART0_LOG_SEND_ON_UART1
	if(Uart1LogOn_Fram == 0x01) //초기 값은 0xFF 이므로 1로 비교해야 함...
		Com1.bit.Uart1LogOn = 1;
#endif

#ifdef FEATURE_METERE_DISPLAY_SAVE
	if(MeterDisplay_Fram == 0x01)
		Com3.bit.MeterValueDisplay = 1;
#endif	
////////////// 종료 전에 저장한 아이템 복구  gpio.c  Port_2 함수에서 저장한 내용 ////////////////////
	if(Dec_Counter_H_Fram != 0x0FFFF)
	{
		Dec_Counter_H = Dec_Counter_H_Fram;
		Dec_Counter_H_Backup = Dec_Counter_H;
	}
	if(Dec_Counter_L_Fram != 0xFFFF)
	{
		Dec_Counter_L = Dec_Counter_L_Fram;
		Dec_Counter_L_Backup = Dec_Counter_L;
	}

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
	if(Network_Parameter_Min_Counter_Fram != 0xFFFF)
		Network_Parameter_Min_Counter = Network_Parameter_Min_Counter_Fram;	 // for new 
#endif
#ifdef FEATURE_DEVICE_FOTA_UPDATE
	if(Device_Fota_Min_Counter_Fram != 0xFFFF)
		Device_Fota_Min_Counter = Device_Fota_Min_Counter_Fram;	 // for new 
	if(*(Device_FOTA_Status_Type*)FOTA_STATUS_ADDRESS != DEVICE_FOTA_STATUS_NO_INIT)
		Device_Fota_Status = *(Device_FOTA_Status_Type*)FOTA_STATUS_ADDRESS;	
	else
		Device_Fota_Status = DEVICE_FOTA_STATUS_IDLE_STANDBY;
	
	if(*(Device_FOTA_Result_Type*)FOTA_RESULT_ADDRESS != DEVICE_FOTA_RESULT_NO_INIT)
		Device_Fota_Result = *(Device_FOTA_Result_Type*)FOTA_RESULT_ADDRESS;
	else
		Device_Fota_Result = DEVICE_FOTA_RESULT_INIT;
#endif
	if(GearRotationNum_Fram != 0xFFFF)		
		GearRotationNum = GearRotationNum_Fram;
	else
		GearRotationNum = GEAR_ROTATE_INITIAL_NUM; 

	if(ModuleAtiveTime_Fram != 0xFFFFFFFF)
		ModuleAtiveTime = ModuleAtiveTime_Fram;

	if(TotalSwResetCnt_Fram != 0xFFFF)
		TotalSwResetCnt = TotalSwResetCnt_Fram;

	if(TotalHwResetCnt_Fram != 0xFFFF)
		TotalHwResetCnt = TotalHwResetCnt_Fram;

	if(PuseStateReverseCnt_Fram != 0xFFFF)
		PuseStateReverseCnt = PuseStateReverseCnt_Fram;

	if(PuseStateUnknownCnt_Fram != 0xFFFF)
		PuseStateUnknownCnt = PuseStateUnknownCnt_Fram;

#ifdef FEATURE_UART0_LOG_SEND_ON_UART1
	if(KgsCertificationVersion_Fram == 0x01) //초기 값은 0xFF 이므로 1로 비교해야 함...
		Com3.bit.KgsCertificationVersion = 1;
#endif

#ifdef FEATURE_VALVE_CONTROL_SUPPORT
	if(ValveStatus_Fram != 0xFF)
		ValveStatus = (ValveStatusType)ValveStatus_Fram;
	else
		ValveStatus = VALVE_UNKNOWN	;
#endif

#ifdef FEATURE_SUPPORT_LC_SENSOR
	if(*(uint8_t*)ESICALINITCOMPLETE_INFO == 0xFF)
	{
		uint8_t offset;
		for(offset = 0; offset < ESI_BACKUP_REG_CNT; offset++)
			*((uint16_t*)ESIOSC_INFO + offset) = ESI_Default_Data[offset];

		*(uint8_t*)ESICALINITCOMPLETE_INFO = 1;
	}
#endif

 }

void Save_Config(void)
{
#ifndef FEATURE_METER_VALUE_REAL_TIME_SAVE		
	Dec_Counter_H_Fram = Dec_Counter_H;
	Dec_Counter_L_Fram = Dec_Counter_L;
#endif	

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
	Network_Parameter_Min_Counter_Fram = Network_Parameter_Min_Counter;
#endif
#ifdef FEATURE_DEVICE_FOTA_UPDATE
	Device_Fota_Min_Counter_Fram = Device_Fota_Min_Counter;
#endif
	GearRotationNum_Fram = GearRotationNum;
	Logo_Length_Fram = LogDataLen;

	if(Device_Fota_Result != DEVICE_FOTA_RESULT_INIT)  // FOTA Status was not sent successfully, then give up.
		*(Device_FOTA_Result_Type*)FOTA_RESULT_ADDRESS = DEVICE_FOTA_RESULT_INIT;

	ModuleAtiveTime_Fram = ModuleAtiveTime;
	TotalSwResetCnt_Fram = TotalSwResetCnt;
	TotalHwResetCnt_Fram = TotalHwResetCnt;
	PuseStateReverseCnt_Fram = PuseStateReverseCnt;
	PuseStateUnknownCnt_Fram = PuseStateUnknownCnt;
}

void Save_GaseData_InMemory(reP_NORMAL_READ* pData, uint8_t bSec)
{
	uint16_t temp;
	while(!(RTCCTL13 & RTCRDY)); //Real-time clock ready
	pData->ymdhms.Year = (0xFF & RTCYEAR );
	pData->ymdhms.Month = RTCMON;
	pData->ymdhms.Day = RTCDAY;
	pData->ymdhms.Hours = RTCHOUR;
	pData->ymdhms.Min = RTCMIN;
	if(bSec)
		pData->ymdhms.Sec = RTCSEC;
	else
		pData->ymdhms.Sec = 0;//RTCSEC;
	
	pData->Rssi = NuestatsData.rsrp;
	
	pData->AddupFlow_H = __swap_bytes(Dec_Counter_H);
	pData->AddupFlow_L = __swap_bytes(Dec_Counter_L);
	pData->InstanFlow_00 = 0;

	temp = Hex2Bcd16(InstantFlowSpeedLiterPerHour);
	pData->InstanFlow_L = __swap_bytes(temp);

#ifdef FEATURE_SEND_BATT_ADC_INSTEAD_PRESSURE
//	temp = Hex2Bcd16(Battery._1mV);
	temp = Hex2Bcd16(Battery.Voltage);
#else
	temp = Hex2Bcd16(Pressure.Counter);
#endif
	pData->PressDigit = __swap_bytes(temp);

	pData->St3.all = St3.all;
	pData->St2.all = St2.all; 
	pData->St1.all = St1.all;
}

void Save_GasFlow_Data(void)
{
//	if(Com1.bit.BatteryRemovalState)  // 테스트 후에 삭제한다..
//		return;
	Stflag.bit.Save_GasFlow_Data_Ind = 0;

	Save_GaseData_InMemory(GasMeterData+Save_Counter, 0);

	Save_Counter++;  
	Save_Counter &= GAS_DATA_SAVE_MASK;
	SAVED_COUNTER_Fram = Save_Counter; 	
	if(Save_Counter == Sent_Counter) // 한바퀴를 돌았다..
	{
		Sent_Counter++;
		Sent_Counter &= GAS_DATA_SAVE_MASK;
	}
}

#ifdef FEATURE_LOG_SAVE
void Log_Save(uint8_t  *SaveStr, uint16_t len , char dir)
{
//	len = ( len>LOG_DATA_UNIT_LEN) ? LOG_DATA_UNIT_LEN : len;
	*(uint8_t *)(LogData + LogDataLen) = len +4;

	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	while(!(RTCCTL13 & RTCRDY)); //Real-time clock ready

	*(uint8_t *)(LogData + LogDataLen) = (RTCMON |dir);
	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	*(uint8_t *)(LogData + LogDataLen) = RTCDAY;
	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	*(uint8_t *)(LogData + LogDataLen) = RTCHOUR;
	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	*(uint8_t *)(LogData + LogDataLen) = RTCMIN;
	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	while(len)
	{
		*(uint8_t *)(LogData + LogDataLen) = *SaveStr; 
		SaveStr++;
		LogDataLen++; 
		LogDataLen &= LOG_DATA_MASK;
		len--;
	}
#if 0
    __data20_write_char(LOG_DATA_START+LogDataLen, len +4);
	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	while(!(RTCCTL13 & RTCRDY)); //Real-time clock ready

   __data20_write_char(LOG_DATA_START+LogDataLen, (RTCMON |dir));
	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	
   __data20_write_char(LOG_DATA_START+LogDataLen, RTCDAY);
	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	
	__data20_write_char(LOG_DATA_START+LogDataLen, RTCHOUR);

	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	__data20_write_char(LOG_DATA_START+LogDataLen, RTCMIN);
	
	LogDataLen++;
	LogDataLen &= LOG_DATA_MASK;
	while(len)
	{
		__data20_write_char(LOG_DATA_START+LogDataLen, *SaveStr);
		SaveStr++;
		LogDataLen++; 
		LogDataLen &= LOG_DATA_MASK;
		len--;
	}
#endif	
}

void Send_LogData(void)
{
	uint8_t len = 0;

	Com1.bit.Bypass2Modem = 0;
	Com1.bit.Uart1LogOn = 0;
	Com2.bit.InstantFlowSpeedLogOn = 0;

#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	while(Com2.bit.Uart1_Tx_ing);
#else
	while(Uart1_TxDataCount || Uart1_TxDataAddCount );
#endif							
	SendNStringToUart1((char*)LogData, LOG_DATA_MAX_SIZE);

	T_data.Data.LongData.Buffer[len++] = (LogDataLen& 0xFF);
	T_data.Data.LongData.Buffer[len++] = (LogDataLen>>8);
	T_data.Data.LongData.Buffer[len++] = ((ModuleAtiveTime>>24)&0xFF);
	T_data.Data.LongData.Buffer[len++] = ((ModuleAtiveTime>>16)&0xFF);
	T_data.Data.LongData.Buffer[len++] = ((ModuleAtiveTime>>8)&0xFF);
	T_data.Data.LongData.Buffer[len++] = (ModuleAtiveTime&0xFF);
	T_data.Data.LongData.Buffer[len++] = ((TotalSwResetCnt>>8)&0xFF);
	T_data.Data.LongData.Buffer[len++] = (TotalSwResetCnt&0xFF);
	T_data.Data.LongData.Buffer[len++] = ((TotalHwResetCnt>>8)&0xFF);
	T_data.Data.LongData.Buffer[len++] = (TotalHwResetCnt&0xFF);
	T_data.Data.LongData.Buffer[len++] = ((PuseStateReverseCnt>>8)&0xFF);
	T_data.Data.LongData.Buffer[len++] = (PuseStateReverseCnt&0xFF);
	T_data.Data.LongData.Buffer[len++] = ((PuseStateUnknownCnt>>8)&0xFF);
	T_data.Data.LongData.Buffer[len++] = (PuseStateUnknownCnt&0xFF);
	T_data.Data.LongData.Buffer[len++] = Com3.bit.ReedSWMalFunctionDetect;
		
	SendNStringToUart1((char*)T_data.Data.LongData.Buffer, len);
	
}

void Send_GasData(void)
{
	uint8_t len = 0;
	Com1.bit.Bypass2Modem = 0;
	Com1.bit.Uart1LogOn = 0;
	Com2.bit.InstantFlowSpeedLogOn = 0;
	
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	while(Com2.bit.Uart1_Tx_ing);
#else
	while(Uart1_TxDataCount || Uart1_TxDataAddCount );
#endif							

	SendNStringToUart1((char*)GasMeterData, (BYTE_PER_ONE_PACKET * GAS_DATA_SAVE_MAX_NUM));

	T_data.Data.LongData.Buffer[len++] = (Sent_Counter & 0xFF);
	T_data.Data.LongData.Buffer[len++] = (Sent_Counter >>8 );
	T_data.Data.LongData.Buffer[len++] = (Save_Counter & 0xFF);
	T_data.Data.LongData.Buffer[len++] = (Save_Counter >> 8);
	SendNStringToUart1((char*)T_data.Data.LongData.Buffer, len);
}

#endif


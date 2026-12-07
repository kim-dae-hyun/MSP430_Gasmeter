//#ifndef __EXTERN_VALIABLE_H__
//#define __EXTERN_VALIABLE_H__
#include <stdint.h>
#include "Cust_lgit_target.h"
#include "Struct.h"
#include "Lcd.h"
#include "Protocol.h"
#include "ADC.h"
#include "FotaAddressDef.h"
#include "Meter_Unit.h"
#ifdef FEATURE_VALVE_CONTROL_SUPPORT
#include "Motor.h"
#endif
#ifdef FEATURE_SUPPORT_LC_SENSOR
#include "esiCalibration.h"
#endif
#ifdef FEATURE_PRESSURE_SENSOR
#include "Pressure_PS_06D.h"
#endif

/////////////4Byte More 변수 //////////////////
Rx_Frame R_data;
Tx_Frame T_data;

def_st_flag Stflag;
def_Comm_flag Com;
def_Comm_flag1 Com1;
def_Comm_flag2 Com2;
def_Comm_flag3 Com3;
st_mem_func_test Factory;

def_UartComLock UartComLock;
def_ComWaitSig ComWaitSig;

def_st_port_event_flag ComBlockEventFlag;
def_clock32hz_flag FastEvent;
def_clock2hz_flag SlowEvent;

#ifdef FEATURE_PRESSURE_SENSOR	
st_mem_Pressure Pressure;
#endif
st_mem_ADC Battery;

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
NuestatsDataType NuestatsData;
TxPowerDataType TxPowerData;
#endif

///////////////4Byte 변수//////////////////
uint32_t ModuleAtiveTime;

////////////////2Byte 변수///////////////////
uint16_t Sent_Counter;
uint16_t Save_Counter;
uint16_t Sending_Counter;

uint16_t Dec_Counter_H; // 10t unit 9999 * 10 = 99990 m3
uint16_t Dec_Counter_L; // 1L unit 9999 L = 9.999 m3
uint16_t Dec_Counter_H_Backup; 
uint16_t Dec_Counter_L_Backup; 
uint16_t GearRotationNum;

uint16_t InstantFlowSpeedLiterPerHour;

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
uint16_t Network_Parameter_Min_Counter;
#endif

#ifdef FEATURE_DEVICE_FOTA_UPDATE
 uint16_t Device_Fota_Min_Counter;
 uint16_t Device_Fota_fwIn;
#endif

uint16_t OverQ3_Alarm_Flow_Speed_LiterPerHour;
uint16_t Leak_Alarm_Speed_LiterPerHour;
uint16_t OverQ3_Alarm_Flow_Rotate_Cnt;
uint16_t OverQ3_Alarm_Flow_Cnt;

uint16_t RetrunKeyPressCounter;

uint16_t Com_inertval_MIN;
uint16_t Com_inertval_MIN_Counter;

uint16_t Save_Interval_MIN;
uint16_t Save_Interval_MIN_Counter;

uint16_t Pressure_inteval_MIN;
uint16_t Pressure_inteval_MIN_Counter;

uint16_t Com_Lock_Release_Counter;

uint16_t LogDataLen;

uint16_t Uart0_RX0_Len;

uint16_t Uart0_RX1_Len;

#ifdef FEATURE_SMART_MLWUPDATE
uint16_t ObserverTimerCnt;
#endif

uint16_t Buzzer_Tick_Cnt;
uint16_t Buzzer_Cycle_Time;
uint16_t Buzzer_Ring_Cnt;

char *pRxDataArr[DATA_PTR_CNT_MAX];

#ifdef FEATURE_UART_TX_INTERRUPT_SENDING
uint16_t MLWDataLength;
uint8_t *pUart0_TxData;
uint8_t *pUart1_TxData;
uint16_t Uart1_TxDataCount;
#endif
uint8_t *pUart1_TxDataAdd;
uint16_t Uart1_TxDataAddCount;

uint16_t KeyPressedTimerCnt;

uint16_t PluseGapTimeOverFlowCnt;
uint16_t PluseGapTime4096;
uint16_t PluseGapTimeSec;
uint16_t PulseDiffTime_MaxTimeSec;

uint16_t TotalSwResetCnt;
uint16_t TotalHwResetCnt;

uint16_t PuseStateUnknownCnt;
uint16_t PuseStateReverseCnt;

uint16_t UnusedTimeMin;
uint16_t ContinueUsingTimeMin;

uint16_t LongData_RxLen;

uint16_t RsStateMonitor;

#ifdef FEATURE_FLOW_TEST_SIMULATOR
uint16_t FlowSimulationTimeOverFlow;
uint16_t FlowSimulationTimeOverFlowCnt;
uint16_t FlowSimulationTimeFraction;
#endif

#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
uint16_t CalGearNaturalNumDecComplemant;
#endif

#ifdef FEATURE_USING_LEAK_TIME_DETECT
uint16_t UsedLeakLimitTimerCnt;
#endif
uint16_t OverQ3InstantFlowSpeed;
uint16_t Leak_Alarm_Rotate_Cnt;
uint16_t Leak_Measured_Rotate_Cnt;
uint16_t LeakAlarmTimeSecDiffPerPulse;
uint16_t Leak_Measured_NormalSpeed_SecCnt;

#ifdef FEATURE_VALVE_CONTROL_SUPPORT
uint16_t ValveWorkingCnt;
#endif


#ifdef FEATURE_SUPPORT_LC_SENSOR
uint16_t gAFEBase0;
uint16_t gAFEBase1;

uint16_t MaxDACCH0;
uint16_t MinDACCH0;
uint16_t MaxDACCH1;
uint16_t MinDACCH1;

uint16_t gNoiseLevel;

uint16_t DACBit;
uint16_t PrevDACBit;

uint16_t PreThresholdH0;
uint16_t PreThresholdH1;
uint16_t Threshold0StableCnt;
uint16_t Threshold1StableCnt;

uint16_t Recalibration_Min_Counter;

uint16_t PrevLCState;
st_lc_sensor_flag_type	LcSensorFlag;
#endif

////////////////////// 1byte 변수 ////////////////////////
uint8_t Uart0_Rx0_Buffer[UART0_RXBUFF_MAX]; 
uint8_t Uart0_Rx1_Buffer[UART0_RXBUFF_MAX]; 
char CTN_temp[16]; 
char NCCID_Temp[32];
uint8_t Uart1_Rx_Buffer[UART1_RXBUFF_MAX];

rtC Rtc;
ADC_Status_Type ADC_Status;
st_AT_R_status_mem R_Status;
#ifdef FEATURE_PRESSURE_SENSOR
Pressure_Status_Type Pressure_Status;
#endif

uint8_t Module_Init_Cnt;

uint8_t HWRebootWaitCnt;

uint8_t Cereg_MLW_Waiting_Counter;

uint8_t Uart1_RX_Len;

uint8_t RxDataPtrCnt;
int8_t Forward_State_Cnt;
uint8_t	ReverseFlowCnt;

union sT1 St1;
union sT2 St2;
union sT3 St3;

uint8_t Meter_Jong;
uint8_t Meter_Type_Arr[3];
uint8_t NormalDispTimerCnt;
uint8_t FlowIconRemoveTimerCnt;

uint8_t Cmd_Retry_Count;

uint8_t Lcd_Off_Counter;

#ifdef FEATURE_SPREAD_COMM_TIMING
uint8_t ComSpread_Offset;
uint8_t ComSpread_Sec1_Cnt;
#endif


uint8_t Max_Data_Retry_Count;
uint8_t Battery_Set_yy;
uint8_t Battery_Set_mm;
uint8_t Battery_Set_dd;

at_case_type AT_case;
at_case_type Next_AT_Case;

uint8_t HexStringHigh;
#ifdef FEATURE_UART_TX_INTERRUPT_SENDING
uint8_t Uart0_Tx_Count;
#endif
uint8_t SW_Reboot_Counter;
uint8_t HW_Reboot_counter;
uint8_t Wait_OK_Response_Cnt;
uint8_t Tx_icon_on_Counter; // ok를 받았을 경우 증가.
uint8_t Rx_icon_on_Counter; // ok를 받았을 경우 증가.

uint8_t WattingDereg_Counter;	//최대 3초 이므로..96 임.. 255 넘어가지 않음...
uint8_t DelayedPostProcessCounter;	//최대 3초 이므로..96 임.. 255 넘어가지 않음...
uint8_t DPLC_Status_Counter;	//최대 3초 이므로..96 임.. 255 넘어가지 않음...

Reg_Enum_Type Reg_State;
Bip_Enum_Type Bip_State;

MLW_REG_Enum_Type MLW_Reg_Event;
Module_FOTA_Enum_Type Module_Fota_MLWEvent;
Device_FOTA_Enum_Type Device_Fota_MLWEvent;
Device_FOTA_Status_Type Device_Fota_Status;
Device_FOTA_Result_Type Device_Fota_Result;


uint8_t DelayedSendATCmdCount;

uint8_t Uart0LastRxSeqNo;

uint8_t AckWaitingCnt;

uint8_t ADCDoingCnt;

Cfun0_Enum_Type	Cfun0_Cause;


#ifdef FEATURE_BUZZER_ALARM_1HOUR_LIMIT
uint8_t Buzzer60MinCnt;
#endif
#ifdef FEATURE_UNUSED_LEAK_TEST_TIMEOUT
uint16_t UnusedLeakTestTimerCnt;
#endif

#ifdef FEATURE_SUPPORT_REED_SWITCH			
uint8_t CurPulseState;
uint8_t PrevPulseStateForUnusedTest;
uint8_t PrevPulseState;
uint8_t MalFunctionPrevPulseState;
#endif

uint8_t SubLcdData[SUB_DIG_MAX];

DIG_ENUM_TYPE SubDigitPos;
uint8_t BlinkLcdMemData;

#ifdef CUSTOMER_DAE_SUNG
uint8_t SubLcdMemDataDI6;
#elif defined CUSTOMER_DAE_HAN
uint8_t SubLcdMemDataDI4;
#elif defined CUSTOMER_G_TECH //Fixed CC
uint8_t SubLcdMemDataDI3;
uint8_t SubLcdMemDataDI4;
uint8_t SubLcdMemDataDI5;
#endif
UsedAlarmDispStateType UsedAlarmDispState;
union keY Key;

uint8_t CalGearIndex;
uint8_t CalGearAccumTable[CAL_GEAR_TABLE_SIZE];
Program_State_Type ProgramState;
Display_State_Type DispState;

uint8_t Leak_Speed_Detect_Cnt;

uint8_t BlinkingCnt;

 #ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
uint8_t CalGearNaturalNum;
#endif

#ifdef CUSTOMER_G_TECH
uint8_t UnusedLeakRevertHour;
uint8_t Leak_Alarm_Accumulated_Liter;
#endif

#ifdef FEATURE_USING_LEAK_TIME_DETECT
uint8_t LeakFlowMeasureTimeLimit;
#endif

ALARM_STATE_TYPE LcdAlarmStatus;

uint8_t DispStateTblIdx;

UartBaudRateType UartBaudRate;

uint8_t SwithOffGuardCnt;

#ifdef FEATURE_PRESSURE_SENSOR
uint8_t PressureDoingCnt;
#endif
#ifdef FEATURE_VALVE_CONTROL_SUPPORT
ValveStatusType	ValveStatus;
#endif
#ifdef FEATURE_SUPPORT_LC_SENSOR
EsiTsmAutoCalStateEnumType EsiCalState;
uint8_t EsiCh0Counter;
uint8_t EsiCh1Counter;

uint8_t FindDacRangeValue;
uint8_t EsiChannelStatus;

uint8_t EsiSetDacRetryGuardTimeSec;
#endif
////////////////////////////////////////////////////////
// FRAM POSITIONING VARIABLE //
////////////////////////////////////////////////////////
#ifdef __TI_COMPILER_VERSION__
#pragma location=METER_SETTING_DATA_ADDRESS
uint16_t SAVED_COUNTER_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x02
uint16_t SENT_COUNTER_Fram __attribute__((noinit));
#ifdef FEATURE_LOG_SAVE
#pragma location=METER_SETTING_DATA_ADDRESS + 0x04
 uint16_t Logo_Length_Fram __attribute__((noinit));
#endif
#pragma location=METER_SETTING_DATA_ADDRESS + 0x06
uint16_t Dec_Counter_H_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x08
uint16_t Dec_Counter_L_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x0A
uint16_t GearRotationNum_Fram __attribute__((noinit));
#ifdef FEATURE_PERSISTANT_COMM_TIMING_SYNC
#pragma location=METER_SETTING_DATA_ADDRESS + 0x0C
uint16_t ComMinCntOffset_Fram __attribute__((noinit));
#endif

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
#pragma location=METER_SETTING_DATA_ADDRESS + 0x0E
uint16_t Network_Parameter_Min_Counter_Fram __attribute__((noinit));
#endif

#ifdef FEATURE_DEVICE_FOTA_UPDATE
#pragma location=METER_SETTING_DATA_ADDRESS + 0x10
uint16_t Device_Fota_Min_Counter_Fram __attribute__((noinit));
#endif

#pragma location=METER_SETTING_DATA_ADDRESS + 0x12
uint32_t ModuleAtiveTime_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x16
uint16_t TotalSwResetCnt_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x18
uint16_t TotalHwResetCnt_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x1A
uint16_t PuseStateReverseCnt_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x1C
uint16_t PuseStateUnknownCnt_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x1E
uint16_t ReservedData6_Fram __attribute__((noinit));

#pragma location=METER_SETTING_DATA_ADDRESS + 0x20
char Nb_NCDP_Fram[32] __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x40
char ServiceCode_Fram[16] __attribute__((noinit));

#pragma location=METER_SETTING_DATA_ADDRESS + 0x50
uint8_t CalGearIndex_Fram __attribute__((noinit));

#pragma location=METER_SETTING_DATA_ADDRESS + 0x51
uint8_t Uart1LogOn_Fram __attribute__((noinit));
#pragma location=METER_SETTING_DATA_ADDRESS + 0x52
uint8_t MeterDisplay_Fram __attribute__((noinit));

#pragma location=METER_SETTING_DATA_ADDRESS + 0x53
uint8_t KgsCertificationVersion_Fram __attribute__((noinit));

#ifdef FEATURE_VALVE_CONTROL_SUPPORT
#pragma location=METER_SETTING_DATA_ADDRESS + 0x54
uint8_t ValveStatus_Fram __attribute__((noinit));
#endif



/// MAX OFFSET = 0x16F ///

#pragma location=GAS_DATA_START
reP_NORMAL_READ GasMeterData[GAS_DATA_SAVE_MAX_NUM] __attribute__((noinit));


#pragma location=LOG_DATA_START
uint8_t LogData[LOG_DATA_MAX_SIZE] __attribute__((noinit));


#ifdef FEATURE_DEVICE_FOTA_UPDATE
#pragma location=DOWNLOAD_PACKAGE_START_ADDRESS
uint8_t ImageDownloadData[DOWNLOAD_PACKAGE_MAX_SIZE] __attribute__((noinit));
#endif

#endif //#ifdef __TI_COMPILER_VERSION__


#ifdef __IAR_SYSTEMS_ICC__
#endif //__IAR_SYSTEMS_ICC__

//#endif //__EXTERN_VALIABLE_H__

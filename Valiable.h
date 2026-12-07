#ifndef __EXTERN_VALIABLE_H__
#define __EXTERN_VALIABLE_H__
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
extern Rx_Frame R_data;
extern Tx_Frame T_data;

extern def_st_flag Stflag;
extern def_Comm_flag Com;
extern def_Comm_flag1 Com1;
extern def_Comm_flag2 Com2;
extern def_Comm_flag3 Com3;
extern st_mem_func_test	Factory;

extern def_UartComLock UartComLock;
extern def_ComWaitSig ComWaitSig;

extern def_st_port_event_flag ComBlockEventFlag;
extern def_clock32hz_flag FastEvent;
extern def_clock2hz_flag SlowEvent;

#ifdef FEATURE_PRESSURE_SENSOR	
extern st_mem_Pressure Pressure;
#endif
extern st_mem_ADC Battery;

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
extern NuestatsDataType NuestatsData;
extern TxPowerDataType TxPowerData;
#endif

///////////////4Byte 변수//////////////////
extern uint32_t ModuleAtiveTime;

////////////////2Byte 변수///////////////////
extern uint16_t	Sent_Counter;
extern uint16_t	Save_Counter;
extern uint16_t	Sending_Counter;

extern uint16_t Dec_Counter_H; // 10t unit 9999 * 10 = 99990 m3
extern uint16_t Dec_Counter_L; // 1L unit 9999 L = 9.999 m3
extern uint16_t Dec_Counter_H_Backup; 
extern uint16_t Dec_Counter_L_Backup; 
extern uint16_t GearRotationNum;

extern uint16_t InstantFlowSpeedLiterPerHour;

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
extern uint16_t Network_Parameter_Min_Counter;
#endif

#ifdef FEATURE_DEVICE_FOTA_UPDATE
extern uint16_t Device_Fota_Min_Counter;
extern uint16_t	Device_Fota_fwIn;
#endif

extern uint16_t	OverQ3_Alarm_Flow_Speed_LiterPerHour;
extern uint16_t Leak_Alarm_Speed_LiterPerHour;
extern uint16_t	OverQ3_Alarm_Flow_Rotate_Cnt;
extern uint16_t	OverQ3_Alarm_Flow_Cnt;

extern uint16_t RetrunKeyPressCounter;

extern uint16_t Com_inertval_MIN;
extern uint16_t Com_inertval_MIN_Counter;

extern uint16_t Save_Interval_MIN;
extern uint16_t Save_Interval_MIN_Counter;

extern uint16_t Pressure_inteval_MIN;
extern uint16_t Pressure_inteval_MIN_Counter;

extern uint16_t Com_Lock_Release_Counter;

extern uint16_t	LogDataLen;

extern uint16_t Uart0_RX0_Len;

extern uint16_t Uart0_RX1_Len;

#ifdef FEATURE_SMART_MLWUPDATE
extern uint16_t ObserverTimerCnt;
#endif

extern uint16_t Buzzer_Tick_Cnt;
extern uint16_t Buzzer_Cycle_Time;
extern uint16_t Buzzer_Ring_Cnt;

extern char *pRxDataArr[];

#ifdef FEATURE_UART_TX_INTERRUPT_SENDING
extern uint16_t MLWDataLength;
extern uint8_t *pUart0_TxData;
extern uint8_t *pUart1_TxData;
extern uint16_t Uart1_TxDataCount;
#endif
extern uint8_t *pUart1_TxDataAdd;
extern uint16_t Uart1_TxDataAddCount;

extern uint16_t KeyPressedTimerCnt;

extern uint16_t PluseGapTimeOverFlowCnt;
extern uint16_t PluseGapTime4096;
extern uint16_t PluseGapTimeSec;
extern uint16_t PulseDiffTime_MaxTimeSec;

extern uint16_t TotalSwResetCnt;
extern uint16_t TotalHwResetCnt;

extern uint16_t PuseStateUnknownCnt;
extern uint16_t PuseStateReverseCnt;

extern uint16_t UnusedTimeMin;
extern uint16_t ContinueUsingTimeMin;

extern uint16_t LongData_RxLen;

extern uint16_t RsStateMonitor;

#ifdef FEATURE_FLOW_TEST_SIMULATOR
extern uint16_t FlowSimulationTimeOverFlow;
extern uint16_t FlowSimulationTimeOverFlowCnt;
extern uint16_t FlowSimulationTimeFraction;
#endif

#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
extern uint16_t CalGearNaturalNumDecComplemant;
#endif

#ifdef FEATURE_USING_LEAK_TIME_DETECT
extern uint16_t UsedLeakLimitTimerCnt;
#endif
extern uint16_t OverQ3InstantFlowSpeed;
extern uint16_t Leak_Alarm_Rotate_Cnt;
extern uint16_t Leak_Measured_Rotate_Cnt;
extern uint16_t LeakAlarmTimeSecDiffPerPulse;
extern uint16_t Leak_Measured_NormalSpeed_SecCnt;

#ifdef FEATURE_VALVE_CONTROL_SUPPORT
extern uint16_t ValveWorkingCnt;
#endif


#ifdef FEATURE_SUPPORT_LC_SENSOR
extern uint16_t gAFEBase0;
extern uint16_t gAFEBase1;

extern uint16_t MaxDACCH0;
extern uint16_t MinDACCH0;
extern uint16_t MaxDACCH1;
extern uint16_t MinDACCH1;

extern uint16_t gNoiseLevel;

extern uint16_t DACBit;
extern uint16_t PrevDACBit;

extern uint16_t PreThresholdH0;
extern uint16_t PreThresholdH1;
extern uint16_t Threshold0StableCnt;
extern uint16_t Threshold1StableCnt;

extern uint16_t Recalibration_Min_Counter;

extern uint16_t PrevLCState;
extern st_lc_sensor_flag_type	LcSensorFlag;
#endif

////////////////////// 1byte 변수 ////////////////////////
extern uint8_t 	 Uart0_Rx0_Buffer[]; 
extern uint8_t 	 Uart0_Rx1_Buffer[]; 
extern char CTN_temp[]; 
extern char NCCID_Temp[];
extern uint8_t Uart1_Rx_Buffer[];

extern rtC Rtc;
extern ADC_Status_Type ADC_Status;
extern st_AT_R_status_mem R_Status;
#ifdef FEATURE_PRESSURE_SENSOR
extern Pressure_Status_Type Pressure_Status;
#endif

extern uint8_t Module_Init_Cnt;

extern uint8_t HWRebootWaitCnt;

extern uint8_t Cereg_MLW_Waiting_Counter;

extern uint8_t Uart1_RX_Len;

extern uint8_t RxDataPtrCnt;
extern int8_t Forward_State_Cnt;
extern uint8_t ReverseFlowCnt;

extern union sT1 St1;
extern union sT2 St2;
extern union sT3 St3;

extern uint8_t Meter_Jong;
extern uint8_t Meter_Type_Arr[];
extern uint8_t NormalDispTimerCnt;
extern uint8_t FlowIconRemoveTimerCnt;

extern uint8_t Cmd_Retry_Count;

extern uint8_t Lcd_Off_Counter;

#ifdef FEATURE_SPREAD_COMM_TIMING
extern uint8_t ComSpread_Offset;
extern uint8_t ComSpread_Sec1_Cnt;
#endif


extern uint8_t Max_Data_Retry_Count;
extern uint8_t Battery_Set_yy;
extern uint8_t Battery_Set_mm;
extern uint8_t Battery_Set_dd;

extern at_case_type	 AT_case;
extern at_case_type	 Next_AT_Case;

extern uint8_t HexStringHigh;
#ifdef FEATURE_UART_TX_INTERRUPT_SENDING
extern uint8_t Uart0_Tx_Count;
#endif
extern uint8_t SW_Reboot_Counter;
extern uint8_t HW_Reboot_counter;
extern uint8_t Wait_OK_Response_Cnt;
extern uint8_t Tx_icon_on_Counter; // ok를 받았을 경우 증가.
extern uint8_t Rx_icon_on_Counter; // ok를 받았을 경우 증가.

extern uint8_t WattingDereg_Counter;	//최대 3초 이므로..96 임.. 255 넘어가지 않음...
extern uint8_t DelayedPostProcessCounter;	//최대 3초 이므로..96 임.. 255 넘어가지 않음...
extern uint8_t DPLC_Status_Counter;	//최대 3초 이므로..96 임.. 255 넘어가지 않음...

extern Reg_Enum_Type Reg_State;
extern Bip_Enum_Type Bip_State;

extern MLW_REG_Enum_Type MLW_Reg_Event;
extern Module_FOTA_Enum_Type Module_Fota_MLWEvent;
extern Device_FOTA_Enum_Type Device_Fota_MLWEvent;
extern Device_FOTA_Status_Type Device_Fota_Status;
extern Device_FOTA_Result_Type Device_Fota_Result;


extern uint8_t DelayedSendATCmdCount;

extern uint8_t Uart0LastRxSeqNo;

extern uint8_t AckWaitingCnt;

extern uint8_t ADCDoingCnt;

extern Cfun0_Enum_Type	Cfun0_Cause;


#ifdef FEATURE_BUZZER_ALARM_1HOUR_LIMIT
extern uint8_t Buzzer60MinCnt;
#endif
#ifdef FEATURE_UNUSED_LEAK_TEST_TIMEOUT
extern uint16_t UnusedLeakTestTimerCnt;
#endif

#ifdef FEATURE_SUPPORT_REED_SWITCH			
extern uint8_t CurPulseState;
extern uint8_t PrevPulseStateForUnusedTest;
extern uint8_t PrevPulseState;
extern uint8_t MalFunctionPrevPulseState;
#endif

extern uint8_t SubLcdData[];

extern DIG_ENUM_TYPE SubDigitPos;
extern uint8_t BlinkLcdMemData;

#ifdef CUSTOMER_DAE_SUNG
extern uint8_t SubLcdMemDataDI6;
#elif defined CUSTOMER_DAE_HAN
extern uint8_t SubLcdMemDataDI4;
#elif defined CUSTOMER_G_TECH //Fixed CC
extern uint8_t SubLcdMemDataDI3;
extern uint8_t SubLcdMemDataDI4;
extern uint8_t SubLcdMemDataDI5;
#endif
extern UsedAlarmDispStateType UsedAlarmDispState;
extern union keY Key;

extern uint8_t CalGearIndex;
extern uint8_t CalGearAccumTable[];
extern Program_State_Type ProgramState;
extern Display_State_Type DispState;

extern uint8_t Leak_Speed_Detect_Cnt;

extern uint8_t BlinkingCnt;

 #ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
extern uint8_t CalGearNaturalNum;
#endif

#ifdef CUSTOMER_G_TECH
extern uint8_t UnusedLeakRevertHour;
extern uint8_t Leak_Alarm_Accumulated_Liter;
#endif

#ifdef FEATURE_USING_LEAK_TIME_DETECT
extern uint8_t LeakFlowMeasureTimeLimit;
#endif

extern ALARM_STATE_TYPE LcdAlarmStatus;

extern uint8_t DispStateTblIdx;

extern UartBaudRateType UartBaudRate;

extern uint8_t SwithOffGuardCnt;

#ifdef FEATURE_PRESSURE_SENSOR
extern uint8_t PressureDoingCnt;
#endif
#ifdef FEATURE_VALVE_CONTROL_SUPPORT
extern ValveStatusType	ValveStatus;
#endif
#ifdef FEATURE_SUPPORT_LC_SENSOR
extern EsiTsmAutoCalStateEnumType EsiCalState;
extern uint8_t EsiCh0Counter;
extern uint8_t EsiCh1Counter;

extern uint8_t FindDacRangeValue;
extern uint8_t EsiChannelStatus;

extern uint8_t EsiSetDacRetryGuardTimeSec;
#endif
////////////////////////////////////////////////////////
// FRAM POSITIONING VARIABLE //
////////////////////////////////////////////////////////
#ifdef __TI_COMPILER_VERSION__

extern uint16_t SAVED_COUNTER_Fram;

extern uint16_t SENT_COUNTER_Fram;
#ifdef FEATURE_LOG_SAVE

extern uint16_t	Logo_Length_Fram;
#endif

extern uint16_t Dec_Counter_H_Fram;

extern uint16_t Dec_Counter_L_Fram;

extern uint16_t GearRotationNum_Fram;
#ifdef FEATURE_PERSISTANT_COMM_TIMING_SYNC

extern uint16_t ComMinCntOffset_Fram;
#endif

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER

extern uint16_t Network_Parameter_Min_Counter_Fram;
#endif

#ifdef FEATURE_DEVICE_FOTA_UPDATE

extern uint16_t Device_Fota_Min_Counter_Fram;
#endif


extern uint32_t ModuleAtiveTime_Fram;

extern uint16_t TotalSwResetCnt_Fram;

extern uint16_t TotalHwResetCnt_Fram;

extern uint16_t PuseStateReverseCnt_Fram;

extern uint16_t PuseStateUnknownCnt_Fram;

extern uint16_t ReservedData6_Fram;


extern char Nb_NCDP_Fram[];

extern char ServiceCode_Fram[];


extern uint8_t CalGearIndex_Fram;


extern uint8_t Uart1LogOn_Fram;

extern uint8_t MeterDisplay_Fram;


extern uint8_t KgsCertificationVersion_Fram;

#ifdef FEATURE_VALVE_CONTROL_SUPPORT

extern uint8_t ValveStatus_Fram;
#endif



/// MAX OFFSET = 0x16F ///



extern reP_NORMAL_READ GasMeterData[];



extern uint8_t LogData[];

#ifdef FEATURE_DEVICE_FOTA_UPDATE

extern uint8_t ImageDownloadData[];
#endif

#endif //#ifdef __TI_COMPILER_VERSION__


#ifdef __IAR_SYSTEMS_ICC__
__no_init uint16_t SAVED_COUNTER_Fram @ METER_SETTING_DATA_ADDRESS;
__no_init uint16_t SENT_COUNTER_Fram @ METER_SETTING_DATA_ADDRESS + 0x02;
#ifdef FEATURE_LOG_SAVE
__no_init uint16_t	Logo_Length_Fram @ METER_SETTING_DATA_ADDRESS + 0x04;
#endif
__no_init uint16_t Dec_Counter_H_Fram @ METER_SETTING_DATA_ADDRESS + 0x06;
__no_init uint16_t Dec_Counter_L_Fram @ METER_SETTING_DATA_ADDRESS + 0x08;
__no_init uint16_t GearRotationNum_Fram @ METER_SETTING_DATA_ADDRESS + 0x0A;

#ifdef FEATURE_PERSISTANT_COMM_TIMING_SYNC
__no_init uint16_t ComMinCntOffset_Fram @ METER_SETTING_DATA_ADDRESS + 0x0C;
#endif

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
__no_init uint16_t Network_Parameter_Min_Counter_Fram @ METER_SETTING_DATA_ADDRESS + 0x0E;
#endif
#ifdef FEATURE_DEVICE_FOTA_UPDATE
__no_init uint16_t Device_Fota_Min_Counter_Fram @ METER_SETTING_DATA_ADDRESS + 0x10;
#endif

__no_init uint32_t ModuleAtiveTime_Fram @METER_SETTING_DATA_ADDRESS + 0x12;
__no_init uint16_t TotalSwResetCnt_Fram @ METER_SETTING_DATA_ADDRESS + 0x16;
__no_init uint16_t TotalHwResetCnt_Fram @ METER_SETTING_DATA_ADDRESS + 0x18;
__no_init uint16_t PuseStateReverseCnt_Fram @ METER_SETTING_DATA_ADDRESS + 0x1A;
__no_init uint16_t PuseStateUnknownCnt_Fram @ METER_SETTING_DATA_ADDRESS + 0x1C;

__no_init uint16_t ReservedData6_Fram @ METER_SETTING_DATA_ADDRESS + 0x1E;

__no_init char Nb_NCDP_Fram[32] @ METER_SETTING_DATA_ADDRESS + 0x20;
__no_init char ServiceCode_Fram[16] @ METER_SETTING_DATA_ADDRESS + 0x40;
__no_init uint8_t CalGearIndex_Fram @ METER_SETTING_DATA_ADDRESS + 0x50;


__no_init uint8_t Uart1LogOn_Fram @ METER_SETTING_DATA_ADDRESS + 0x51;
__no_init uint8_t MeterDisplay_Fram @ METER_SETTING_DATA_ADDRESS + 0x52;

__no_init uint8_t KgsCertificationVersion_Fram @ METER_SETTING_DATA_ADDRESS + 0x53;

#ifdef FEATURE_VALVE_CONTROL_SUPPORT
__no_init uint8_t ValveStatus_Fram @ METER_SETTING_DATA_ADDRESS + 0x54;
#endif


/// MAX OFFSET = 0x16F ///

__no_init reP_NORMAL_READ GasMeterData[GAS_DATA_SAVE_MAX_NUM] @ GAS_DATA_START;

__no_init uint8_t LogData[LOG_DATA_MAX_SIZE] @ LOG_DATA_START;

#ifdef FEATURE_DEVICE_FOTA_UPDATE
__no_init uint8_t ImageDownloadData[DOWNLOAD_PACKAGE_MAX_SIZE] @ DOWNLOAD_PACKAGE_START_ADDRESS;
#endif

#endif //__IAR_SYSTEMS_ICC__

#endif //__EXTERN_VALIABLE_H__

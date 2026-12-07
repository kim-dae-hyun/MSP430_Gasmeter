#ifndef _STRUCT_H__
#define  _STRUCT_H__
#include <stdint.h>
#include "Cust_lgit_target.h"

//  각 단위 시간 설정 
typedef union rtC
{
	uint8_t       all;
	struct
	{
		uint8_t Sec1            : 1;  
		uint8_t Min1             : 1;
	};
}rtC;

//---------------Guard_bit for stable working---------
typedef struct {
	uint8_t WatchDogInd								:1;

	uint8_t Modul_Init_Fail_Alarm			:1;
	uint8_t BatteryBlink								:1;


}st_2HzClock_mem;

typedef union def_clock2hz_flag
{
	uint16_t        all;
	st_2HzClock_mem    bit;  
}def_clock2hz_flag;
// 미터의 동작에 필요한 상태 확인용
//---------------Guard_bit for stable working---------
typedef struct {
	uint8_t Tx_Icon_On               : 1;
	uint8_t Rx_Icon_On               : 1;
	uint8_t HwResetPinLow 		 : 1; 
	uint8_t ReturnButton 							 : 1;
	
	uint8_t  ADC_en 						: 1;
	uint8_t ProgKeyPressInd			:1;
	uint8_t DigKeyPressInd			:1;
	uint8_t IncKeyPressInd			:1;
	
	uint8_t BlinkSubDigit				:1;
	uint8_t PulseOutSig					:1;	

	uint8_t PressureSensorInitGuard					:1;	

	uint8_t MotorMoving					:1;	
	
}st_32HzClock_mem;

typedef union def_clock32hz_flag
{
	uint16_t        all;
	st_32HzClock_mem    bit;  
}def_clock32hz_flag;

typedef struct {
	uint8_t Pulse0_Capture 			 : 1; 
	uint8_t Pulse1_Capture      		 : 1; 
	uint8_t Inc_Pulse_Counter 		 : 1;
	uint8_t Conti_Buzzer				 : 1;

	uint8_t OneShot_Buzzer				 : 1;
	uint8_t Save_GasFlow_Data_Ind					 : 1;
	uint8_t Battery_set 				 : 1;	

}st_flag_mem;

typedef union def_st_flag
{
	uint16_t        all;
	st_flag_mem   bit;  
}def_st_flag;

typedef struct {
	uint8_t BatteryRemovalInd	:1;
	uint8_t InJusticeInd			:1;
	uint8_t D_Check							:1;
	uint8_t BattaryUpdateStatus		:1;

	uint8_t AckWaiting						:1;
	uint8_t AutoObserveReg			:1; 
	uint8_t IMSI_Matched			:1; 
	uint8_t Wait_OK_Rsponse			:1; 

	uint8_t Clock2HzInd			:1; 
	uint8_t FlowIconRemoveTimer           : 1;
	uint8_t Module_Init_Timer                : 1; 
	uint8_t DelayedSendATCmd	:1;

	uint8_t TimeDataReceived	:1;
	uint8_t NetworkParameterSendTimerExpired	:1;
	uint8_t DeviceFotaReportTimerExpired	:1;
	uint8_t Module_Init_Success    : 1;

}st_com_mem;

typedef union def_Comm_flag
{
	uint16_t        all;
	st_com_mem    bit;  
}def_Comm_flag;

typedef struct {
	uint8_t Uart0_Rx_Ind                : 1;  
	uint8_t At_Tx_start              : 1;
	uint8_t Uart1_Response                 : 1;  
	uint8_t Uart1_Rx_ing                 : 1;  

	uint8_t Bypass2Modem        :1;
	uint8_t Uart1LogOn			:1;	
	uint8_t Uart1_Rx_Ind               : 1;
	uint8_t Cereg_MLW_Waiting          : 1;

	uint8_t HwResetPinHigh			 : 1; 
	uint8_t BatteryRemovalState		:1;
	uint8_t Clock32HzInd		:1;
	uint8_t IccidDataInd		:1;

	uint8_t CimiDataInd		:1;
	uint8_t ComMinExpired     :1;
	uint8_t UnusedGasLeak_CH		:1;		 //UnusedGasLeak 가 공용 되므로.. 임시로 사용하는 flag.. 검침원모드 경고인지..
	uint8_t Uart0RxBufferIndex		:1;
}st_com_mem1;

typedef union def_Comm_flag1
{
	uint16_t        all;
	st_com_mem1    bit;  
}def_Comm_flag1;

typedef struct 
{
	uint8_t SubLcdBlinkStatus		:1;
	uint8_t SettingDataModified			:1;
	uint8_t InstantFlowSpeedLogOn		:1;
	uint8_t UsedLeakMeasureTimer	:1;

	uint8_t OverFlowInstanceFlowSpeedDisp	:1;
	uint8_t UnusedLeakAlarmMeasuredTimeDisp	:1;
	uint8_t SimuationModeWaitFraction	:1;
	uint8_t SubLcdBlinkStatusOneFrameHold		:1;
	
	uint8_t Uart1_Tx_ing                 : 1;  
	uint8_t UartSpeedMatchingWithModem                 : 1;  
	uint8_t Cfun0State                 : 1;  
	uint8_t SubLcdOffset		:1;

}st_com_mem2;

typedef union def_Comm_flag2
{
	uint16_t        all;
	st_com_mem2    bit;  
}def_Comm_flag2;

typedef struct {
	uint8_t OvserveTimeOut	 	:1;
	uint8_t DelayedPostProcess 	:1;	
    uint8_t Rx_Data_BCC_OK : 1;
    uint8_t Uart1_On                 		:1;

	uint8_t Tx_Icon_On					:1;
	uint8_t Rx_Icon_On					:1;
	uint8_t ReverseFlowInd			:1;
    uint8_t Uart1_GTECH_RxData_BCC_OK : 1;

    uint8_t ReedSWMalFunctionDetect : 1;
    uint8_t WhichReedSWMalFunction : 1;
	uint8_t MeterValueDisplay			 : 1;
	uint8_t KgsCertificationVersion		:1;

	uint8_t Uart1BufExtend		:1;

}st_com_mem3;

typedef union def_Comm_flag3
{
	uint16_t        all;
	st_com_mem3    bit;  
}def_Comm_flag3;


typedef union {
	uint16_t all;
	struct{
		uint8_t EsiStopFlag  :1;
		uint8_t EsiQ6Flag  :1;
		uint8_t EsiInitTimeOut	:1;
		uint8_t UnusedTestForLCSensor :1;
		
		uint8_t EsiReCalTimeOut  :1;
	};
}st_lc_sensor_flag_type;


typedef struct {
	uint8_t Uart0_Com_Lock 		 : 1;
	uint8_t Uart1_Com_Lock		 : 1; 	 
}st_UartComLock;

typedef union st_UartComLock
{
	uint8_t        all;
	st_UartComLock    bit;  
}def_UartComLock;


typedef struct {
    uint8_t Ready_EMC      : 1;  
	uint8_t Ready_Com 	:1;
    uint8_t Ready_Normal   : 1;  
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER   	
    uint8_t Ready_NetworkParameter   : 1;  
#endif	
#ifdef FEATURE_DEVICE_FOTA_UPDATE
	uint8_t Ready_DevoceFotaReport 	:1;
#endif
}st_ComWaitSig;

typedef union def_ComWaitSig
{
	uint16_t        all;
	st_ComWaitSig    bit;  
}def_ComWaitSig;

typedef struct {
	uint8_t Unused_test      : 1; 
	uint8_t Error_State           : 1;
	uint8_t FTM_mode_flag		:1;
}st_port_event;


typedef union def_st_port_event_flag
{
	uint16_t          all;
	st_port_event    bit;  
}def_st_port_event_flag;


//-------ADC --------------------
typedef struct st_mem_ADC {
 	uint16_t        _1mV;  
	uint16_t        Voltage;  
	uint16_t         Counter;
}st_mem_ADC;

typedef union st_AT_R_status_mem{
	uint8_t all;
	struct {
		uint8_t OK                       : 1;  
		uint8_t Error                    : 1; 
		uint8_t Data                     : 1;
		uint8_t Cereg         			: 1;

		uint8_t MLWModuleFotaEvent         : 1;
		uint8_t MLWDeviceFotaEvent         : 1;
		uint8_t MLWRegEvent         : 1;
		uint8_t MLWData         : 1;
	};
}st_AT_R_status_mem;

typedef union {
	uint16_t all;
	struct{
		uint8_t led             :1;
		uint8_t buzzer          :1;
		uint8_t lcd             :1;
		uint8_t flow			 	:1;

		uint8_t cheat           :1;
		uint8_t button          :1;
		uint8_t batt             :1;
		uint8_t pressure             :1;

		uint8_t PulseOutTest             :1;

		uint8_t flow_led_test_temp			 	:1;
		
	};
}st_mem_func_test;


typedef union {
	uint16_t all;
	struct{
		uint8_t Pulse0_state			 	:1;
		uint8_t Pulse1_state			 	:1;
		uint8_t Pulse0_OK			 	:1;
		uint8_t Pulse1_OK			 	:1;
		
		uint8_t lcd_all_on		:1;
	};
}st_factory_test_state;

//-------pressure--------------------
typedef struct st_mem_Pressure 
{
	uint16_t		Counter;
	uint8_t			Mem[2];
}st_mem_Pressure;

//  Key_입력에 사용 
typedef struct {
	uint8_t ReturnLongConfirmed			: 1; //Leak test mode 일때만 동작
	uint8_t ProKeyPressConfirmed         : 1;  
	uint8_t DigKeyPressConfirmed         : 1;  
	uint8_t IncKeyPressConfirmed          : 1;  
	uint8_t DigiShiftKeyConfirmed         : 1;  

}key_mem;

typedef union keY
{
	uint8_t     all;
	key_mem   bit;  
}keY;

//  Key_입력에 LCD 
typedef struct {
	uint8_t digit_0    : 4;  
	uint8_t digit_1    : 4; 
	uint8_t digit_2    : 4;  
	uint8_t digit_3    : 4; 
	uint8_t digit_4    : 4; 
	uint8_t digit_5    : 4; 
}st_temp_LCD_mem;

//  Key_입력에 사용 
typedef struct {
	uint8_t Current_Status         : 2;  
	uint8_t Old_Status             	 : 2;
	uint8_t Request_remain_Close   : 1;
	uint8_t Request_remain_Open    : 1;
  

}Valve_mem;

typedef union vaLve
{
	uint8_t       all;
	Valve_mem   bit;  
}vaLve;



#endif

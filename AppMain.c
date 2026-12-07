#include <msp430.h>
#include <stdint.h>
#include "Cust_lgit_target.h"
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Buzzer.h"
#include "GPIO.h"
#include "AT_command.h"
#include "Clock.h"
#include "RTC.h"
#include "Lcd.h"
#include "Timer.h"
#include "Uart.h"
#include "Meter_function.h"
#include "Memory.h"
#include "Factory.h"
#include "Adc.h"
#include "Key.h"
#ifdef FEATURE_SUPPORT_LC_SENSOR
#include "esiConfig.h"
#include "esiCalibration.h"
#endif

#ifdef FEATURE_DEVICE_FOTA_UPDATE
#include "FotaAddressDef.h"
#endif
#ifdef FEATURE_PRESSURE_SENSOR	
#include "Pressure_PS_06D.h"
#endif

#include "InfoMemory.h"

#ifdef FEATURE_DEVICE_FOTA_UPDATE
#ifdef __TI_COMPILER_VERSION__
#pragma RETAIN(FOTA_BASE_IMAGE_VERSION)
#pragma location = FOTA_BASE_IMAGE_VERSION_ADDRESS;
const uint16_t FOTA_BASE_IMAGE_VERSION = _SW_VERSION_HEX_;
#else
__root const uint16_t FOTA_BASE_IMAGE_VERSION @ FOTA_BASE_IMAGE_VERSION_ADDRESS = _SW_VERSION_HEX_;
#endif
#endif

void main(void)
{
	uint8_t fast_boot = 0;

	if(SYSRSTIV >= SYSRSTIV_WDTTO)
		fast_boot = 1;

	WDTCTL = WDTPW | WDTHOLD;                 // Stop Watchdog

//	__disable_interrupt();  // initail value is dinit, so comment out this line.
#ifdef FEATURE_MPU_SUPPORT
	MPUCTL0 = MPUPW;                          // Write PWD to access MPU registers
	MPUSEGB1 = (MPU_BODER1_ADDRESS >>4); 
	MPUSEGB2 = (MPU_BODER2_ADDRESS >>4); 
	MPUSAM = MPUSEG1RE | MPUSEG1WE |MPUSEG1VS| MPUSEG2RE | MPUSEG2XE | MPUSEG2VS|MPUSEG3RE |MPUSEG3WE| MPUSEG3VS |MPUSEGIRE |MPUSEGIWE|MPUSEGIVS;  
	MPUCTL0 = MPUPW | MPUENA;   // Enable MPU protection
#endif

	TI_pre_setting();
	GPIO_Setting();  // Configure GPIO
	TI_After_setting();
	Clock_Init(); // Clock System Setup

	Uart_Init();

	RTC_Init();	//Restore_Config 앞에 있어야 시간이 정상적인 값이 저장이 된다..
	Restore_Config(); // Fota Result 를 복구 하기 때문에 fast boot 앞에 있어야 한다..
#ifdef FEATURE_DEVICE_FOTA_UPDATE
 	if(Device_Fota_Result != DEVICE_FOTA_RESULT_INIT)
	{
		fast_boot = 1;
		Com.bit.DeviceFotaReportTimerExpired = 1;
		Device_Fota_Min_Counter = 0;
	}
#endif
	if(!READ_RETURN)// Return Key pressed
	{
		fast_boot = 1;
#ifdef FEATURE_DPLC_SUPPORT
		DINT_PORT_D_CHK;
		Uart1_Active_On();
		Com3.bit.Uart1_On = 1;
#endif
	}    

	Timer_Init();
	Meter_Variable_Init(); //RTC 후 에 해야 함..
	Lcd_init();

	SET_MODEM_RESET;
	__enable_interrupt(); 

	if(!fast_boot)//watchdog reset => 0x0016
	{
		while(1)
		{
			ICON_BAT_L0_MEM ^= ICON_BAT_L0;
			__delay_cycles(300000);
			if(Com1.bit.Uart0_Rx_Ind)
			{
				Com1.bit.Uart0_Rx_Ind = 0;		
				Rx_String_Parser();
				if(R_Status.OK && R_Status.Data)	//Nuel OK 가 오면..
					break;
			}
		}
	}

	if(*(uint8_t *)FTM_RESULT_SAVE_INFO == FACTORY_TEST_INIT_VALUE ||*(uint8_t *)FTM_RESULT_SAVE_INFO == FACTORY_TEST_NEED_BIPS_DISABLE)  //Factory test 전 이면 무조건 BIP를 Disable 한다..
		NconfigBipDisable();
	else if(*(uint8_t *)FTM_RESULT_SAVE_INFO == FACTORY_TEST_PASSED)
		WaitBipStatusResponse();

	if(!fast_boot &&(*(uint8_t *)FTM_RESULT_SAVE_INFO == FACTORY_TEST_PASSED))
	{
		Lcd_test();
		NbIot_Module_Init();
	}
	else
		NbIot_Module_Init_For_Fast_Boot();

	UpdateDisplay();
	Battary_Check_Update_Status();	
		
#ifdef FEATURE_DPLC_SUPPORT    
	if(READ_D_CHK)
	{
		H2L_EDGE_SEL_D_CHK;
		Com.bit.D_Check = 1;	
	}
#endif
  
//	ADC_Status = ADC_INIT; // 첫 부팅때 배터리 체크는 생략한다..
#ifdef FEATURE_SUPPORT_LC_SENSOR
	if(*(uint8_t*)ESICALINITCOMPLETE_INFO == 0x01)
		EsiCalDataRestore();
#endif

	if(!fast_boot)//watchdog reset => 0x0016
		Buzzer_OneShot(BUZZER_RING_250MS_TICK);

	TA0CCR0 = TA0R + SYS_CLOCK_GUARD;
	TA0CCTL0 = CCIE;
#ifdef FEATURE_WATCH_DOG_ISR	
	SFRIE1 |= WDTIE; // Enable WDT interrupt
#endif

	while(1)
	{
#ifdef FEATURE_WATCH_DOG_ISR	
		WDTCTL = WDT_ADLY_1000;                    // WDT 250ms, ACLK, interval timer
#else
		WDTCTL = WDT_ARST_1000;//watchdog clear
#endif

		if(Com1.bit.Clock32HzInd) 		//배터리 체크에 32hz가 사용되므로 Factory Mode 위에 있어야 함.. 항상 제일 위에 있어야 함...
			Clock32HzProcess();

		if(Rtc.all)	// ADC, UART, DPLC, Pressure 처리를 해야 함.. 단  SW Reset, HW Reset Timer 는 skip 하게 해야 한다..
			RTC_TimerProcess();

		if(ADC_Status & 0xF0)	//배터리 체크는  Factory Mode 위에 있어야 함..
			Battery_Monitor();			

		if(Com.bit.BatteryRemovalInd)
			BatteryRemovalDetectPorcess();

		if(Com.bit.BattaryUpdateStatus)
			Battary_Check_Update_Status();
		
#ifdef FEATURE_PRESSURE_SENSOR
		if(Pressure_Status & 0xF0) //압력 체크는  Factory Mode 위에 있어야 함..
			Pressure_Monitor();
#endif
#ifdef FEATURE_SUPPORT_LC_SENSOR
		if(EsiCalState != SENSOR_NOT_CONNECTED_STATE && EsiCalState != ESI_INIT_COMPLETE_STATE && EsiCalState != ESI_RECAL_PENDING_STATE) // 테스트 모드에서 검사를 하므로 Factory Mode 위에 있어야 함..
			EsiCalibrationStateMachine();
#endif		
		if(ComBlockEventFlag.bit.FTM_mode_flag)
		{
			Factory_Test_Mode();
			if(!Com1.bit.BatteryRemovalState && !Factory.all)// 배터리 제거후 BATTERY_TAMPER_GUARD_TIME 후에는 방전을 해야 한다..
			{
				if(UartBaudRate <= UART_BAUD_9600BPS) 
					__low_power_mode_3(); 
				else
					__low_power_mode_1();
			}
			continue;
		}

		if(Stflag.bit.Inc_Pulse_Counter)
			Pulse_Process();

		if(Com.bit.Module_Init_Timer)
		{
			if(Com1.bit.Uart0_Rx_Ind)
				NBiot_Module_Rx();
			if(Com1.bit.At_Tx_start)
				NBiot_Module_Tx();
		}
		
		if(Com.bit.Clock2HzInd) //각종 경고음 Indicator가  가 여기에 있으므로.. facotry mode 아래에 놓는다..
			Clock2HzProcess();

#ifdef FEATURE_INJUSTICE_USE_CHECK
		if(Com.bit.InJusticeInd)
			Injustice_Use_Process();											// 선진화(아날로그 + 무선통신) 누출점검용 계량기 상태 표시 - 부정사용 감지;
#endif	

		if(ComBlockEventFlag.bit.Unused_test) // 미사용중 누출 실험 -- 버튼이 눌리면 1로 SETTING
		{ 
#ifdef FEATURE_SUPPORT_LC_SENSOR
			if(LcSensorFlag.UnusedTestForLCSensor)
#elif defined FEATURE_SUPPORT_REED_SWITCH	
			if(PrevPulseStateForUnusedTest != CurPulseState)	 // 하나의 펄스라도 들어오면 누츨로 판단 한다. 			
#endif				
				Leak_Alarm_DuringUnuse();  // 정의된 5. 미사용 중 수시누출점검시험경고 기능 on
		}

		if(Key.all)
			Key_Process();
		
		if(Com1.bit.Uart1_Rx_Ind)
			Uart1_Rx_Process();
#ifdef CUSTOMER_G_TECH
		if(Com3.bit.Uart1_GTECH_RxData_BCC_OK)
			Uart1_GTECH_RxData_Process();
#endif		
		if(Com3.bit.Rx_Data_BCC_OK)
			Rx_Data_Process();

		if(!ADC_Status) //Battery measure finished
		{	
			if(Stflag.bit.Save_GasFlow_Data_Ind)
				Save_GasFlow_Data();
			if(!UartComLock.all && ComWaitSig.all )
				ComWaitSigProcess();

			if(Com.bit.Module_Init_Success)
			{
				if(Com1.bit.Uart0_Rx_Ind)
					NBiot_Module_Rx_while();
				if(Com1.bit.At_Tx_start)
					NBiot_Module_Tx_while();	
			}
			if(!Com1.bit.BatteryRemovalState) // 배터리 제거후 BATTERY_TAMPER_GUARD_TIME 후에는 방전을 해야 한다..
			{
					__low_power_mode_3();  // 18 uA current is comsumed.
					//PMMCTL0 = PMMPW + PMMREGOFF;	// set LPMx.5 mode
					//__bis_SR_register(LPM4_bits );// wait LPM3.5
					//__no_operation();
			}
		}
	}
}


#ifdef FEATURE_WATCH_DOG_ISR
// Watchdog Timer interrupt service routine
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = WDT_VECTOR
__interrupt void WDT_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(WDT_VECTOR))) WDT_ISR (void)
#else
#error Compiler not supported!
#endif
{
	Save_Config();
	__delay_cycles(3000);
	WDTCTL = 0;//reset
}
#endif


#ifdef FEATURE_LOW_LEVEL_INIT_SUPPORT		
int __low_level_init(void)
{
	if(Dec_Counter_L_Backup == Dec_Counter_L) //Memory Available 하면 저장한다..
	{	
		if(Dec_Counter_L != 0 && Dec_Counter_H != 0)
		{	
			Dec_Counter_H_Fram = Dec_Counter_H;
			Dec_Counter_L_Fram = Dec_Counter_L;
		}
	}
	return 1;
}
#endif

#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "RTC.h"
#include "Meter_Unit.h"
#include "Uart.h"
#include "Meter_Function.h"
#include "Memory.h"
#include "Key.h"
#include "Timer.h"
#ifdef FEATURE_PRESSURE_SENSOR
#include "Pressure_PS_06D.h"
#endif
#ifdef FEATURE_NCSEARFCN_RECOVER_SUPPORT
#include "Util.h"
#endif
#ifdef FEATURE_SUPPORT_LC_SENSOR
#include "Clock.h"
#include "esiConfig.h"
#include "esiCalibration.h"
#endif
#include "Buzzer.h"
//The prescale dividers, RT0PS and RT1PS, are automatically configured to provide a 1-second clock
//interval for the RTC_C. 

void RTC_Init(void)
{
   // Configure RTC_C
    RTCCTL0 = RTCKEY | RTCTEVIE | RTCRDYIE;    // enable RTC time event interrupt
    RTCCTL13 = RTCBCD | RTCHOLD | RTCMODE;   // RTC enable, BCD mode, RTC hold
    while(!(RTCCTL13 & RTCRDY)); //Real-time clock ready
    RTCYEAR = 0x2019;                       // Year = 0x2019
    RTCMON = 0x01;                           // Month = 0x03 = Mar
    RTCDAY = 0x01;                          // Day = 0x01 = 1th
    RTCDOW = 0x00;                          // Day of week = 0x01 = Monday
    RTCHOUR = 0x00;                         // Hour = 0x10
    RTCMIN = 0x00;                          // Minute = 0x32
    RTCSEC = 0x00;                          // Seconds = 0x45

    RTCCTL13 &= ~(RTCHOLD);                  // Start RTC   
}


#pragma vector=RTC_VECTOR
__interrupt void RTC_ISR(void)
{
  //SET_TEST3
    switch(__even_in_range(RTCIV, RTCIV_RT1PSIFG))
    {
        case RTCIV_NONE:      break;        // No interrupts
        case RTCIV_RTCOFIFG:  break;        // RTCOFIFG
        case RTCIV_RTCRDYIFG:               // RTCRDYIFG
			Rtc.Sec1 = 1;
            break;
        case RTCIV_RTCTEVIFG:               // RTCEVIFG
             Rtc.Min1 = 1;             
            break;
        case RTCIV_RTCAIFG:   break;        // RTCAIFG
        case RTCIV_RT0PSIFG:  break;        // RT0PSIFG
        case RTCIV_RT1PSIFG:  break;        // RT1PSIFG
        default: break;
    }
}

void RTC_TimerProcess(void)
{
	if(Rtc.Sec1)
	{
		Rtc.Sec1 = 0;
		RTC_OneSecondTimerProcess();
	}
	if(Rtc.Min1 ) 												// 미사용 감지, 5. 미사용 중 수시누출점검시험
	{
		Rtc.Min1 = 0;

		Save_Interval_MIN_Counter++;
		if(Save_Interval_MIN_Counter >= Save_Interval_MIN ) 
		{
			Save_Interval_MIN_Counter = 0;
			Stflag.bit.Save_GasFlow_Data_Ind = 1;
#ifdef FEATURE_PRESSURE_SENSOR			
			if(!Pressure_Status)
				Pressure_Status = PRESSURE_INIT;
#endif			
		}

		Com_inertval_MIN_Counter++;
		if(!(Com_inertval_MIN_Counter % Save_Interval_MIN))   //통신 후 1시간 마다 배터리 측정을 유지하기 우해 com_counter를 사용한다.
		{
			if(!ADC_Status)
				ADC_Status = ADC_INIT;
		}
		if(Com_inertval_MIN_Counter >= Com_inertval_MIN )
		{
			Com_inertval_MIN_Counter = 0;
#ifdef FEATURE_SPREAD_COMM_TIMING
			Com1.bit.ComMinExpired = 1;
			ComSpread_Sec1_Cnt = 0;
#else
			ComWaitSig.bit.Ready_Normal = 1;
#endif
		} 
		
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER		
		Network_Parameter_Min_Counter++;
		if(Network_Parameter_Min_Counter >= ONE_DAY_MINUETE)  //24h 
		{
			Com.bit.NetworkParameterSendTimerExpired = 1;
			Network_Parameter_Min_Counter = 0;
		}
#endif
#ifdef FEATURE_DEVICE_FOTA_UPDATE
		Device_Fota_Min_Counter++;
		if(Device_Fota_Min_Counter >= ONE_DAY_MINUETE)  //24h
		{
			Com.bit.DeviceFotaReportTimerExpired = 1;
			Device_Fota_Min_Counter = 0;
		}
#endif
#ifdef FEATURE_SMART_MLWUPDATE
		if(!Com3.bit.OvserveTimeOut)
		{	
			ObserverTimerCnt--;
			if(!ObserverTimerCnt)
				Com3.bit.OvserveTimeOut = 1;
		}
#endif

	if(ComBlockEventFlag.bit.FTM_mode_flag)
		return;
////////////////////////////////////////////////
//             Factory Mode do not excute below code !!         //
////////////////////////////////////////////////

#ifdef FEATURE_72H_NOT_USE_ALARM_SUPPORT
		if(UnusedTimeMin < 0xFFFF)
			UnusedTimeMin++;  // Puse 가 흐르면 0으로 초기화 된다..
		if(UnusedTimeMin > DEF_CONVERT_72HOUR_TO_MINUTE)
			UnusedEventFor72H(); 
#endif		

#ifdef FEATURE_720H_USE_ALARM_SUPPORT
		if(PluseGapTimeOverFlowCnt <= PulseDiffTime_MaxTimeSec)	// Pulse 간격 시간이 1 l/h 보다 작으면.. 즉 유속이 1l/h 보다 빠르면..
		{
			ContinueUsingTimeMin ++;
			if(ContinueUsingTimeMin > DEF_720_HOUR_MIN_CNT)
				ContinueUseAlarmFor720H();
		}
		else //유속이 1 l/h이하 이면.. 즉 pulse gap 시간이 l/h 보다 크면.. 초기화 한다..
			ContinueUsingTimeMin = 0;
#endif		
		
#ifdef FEATURE_USING_LEAK_TIME_DETECT
		if(Com2.bit.UsedLeakMeasureTimer && LeakFlowMeasureTimeLimit)
		{
			UsedLeakLimitTimerCnt++;
			if(UsedLeakLimitTimerCnt >= LeakFlowMeasureTimeLimit * 60)
				Leak_Alarm_DuringUse(); // 이 함수 내부에서 Com2.bit.UsedLeakMeasureTimer = 0 으로 설정함..
		}
#endif		
#ifdef FEATURE_UNUSED_LEAK_TEST_TIMEOUT
		if(ComBlockEventFlag.bit.Unused_test)
		{	
			UnusedLeakTestTimerCnt++;
			if(UnusedLeakTestTimerCnt > UNUSED_LEAK_REVERT_TIME_HOUR * 60) // DS_DH에는 고정값 사용...
			{
				ComBlockEventFlag.bit.Unused_test = 0;
				UpdateDisplay();
			}
			else if(Com2.bit.UnusedLeakAlarmMeasuredTimeDisp) // 경과시간 표시 모드에서는 
				DisplayUnusedTestModeDisp(); // 미사용 전검 모드에서 시간 경과를 보여주기 위해서..
		}
#endif	

#ifdef FEATURE_BUZZER_ALARM_1HOUR_LIMIT
		if(Stflag.bit.Conti_Buzzer)
		{
			Buzzer60MinCnt++;
			if(Buzzer60MinCnt>= 60)
			{
				Buzzer60MinCnt = 0;
				Buzzer_Stop();
			}
		}
#endif		

#ifdef FEATURE_SUPPORT_LC_SENSOR
		if(EsiCalState == ESI_INIT_COMPLETE_STATE)
		{	
			Recalibration_Min_Counter--;
			if(Recalibration_Min_Counter == 0)
			{
				Recalibration_Min_Counter = RECALIBRATION_RERIOD;
				EsiCalState = ESI_RECAL_PENDING_STATE;
			}
		}
#endif		
	}
}


void Module_HW_Reset_Process(void)
{
	if(!FastEvent.all)
	{
		TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
		TA0CCTL2 = CCIE;
	}
	FastEvent.bit.HwResetPinLow = 1;
	HWRebootWaitCnt = WAIT_TIME_AFTER_HW_RESET_LOW;
	CLR_MODEM_RESET;
	Reg_State = NO_SERVICE;
	MLW_Reg_Event = MLW_STATE_INIT;//Reboot 하면 unavailable 상태로 전환한다..
	Module_Fota_MLWEvent = MODULE_FOTA_NONE_STATE;//Reboot 하면 unavailable 상태로 전환한다..
#ifdef FEATURE_DEVICE_FOTA_UPDATE					
	Device_Fota_MLWEvent = DEVICE_FOTA_NONE_STATE;
#endif					
	Next_AT_Case = AT_case;
	AT_case = _AT_IDLE;
}

void RTC_OneSecondTimerProcess(void)
{
#ifdef FEATURE_DPLC_SUPPORT
	if(Com.bit.D_Check && !ComBlockEventFlag.bit.FTM_mode_flag)
		DPLC_Check_Process();
#else
	if(!(Com1.bit.Bypass2Modem ||Com1.bit.Uart1_Rx_ing || UartComLock.bit.Uart1_Com_Lock))
		Uart1StatusCheck();
#endif
	if(ADC_Status)
	{
		if(ADCDoingCnt-- == 0)
		{
			ADC_Status = ADC_NONE;
			//CLR_LOW_BATT_1_LOAD;
			CLR_LOW_BATT_1_EN;
			BATT_ADC_GPIO_OUT_LOW;
			ADC12CTL0 &=~(ADC12ENC |ADC12ON);
			ADC12IER0 = 0;
			REFCTL0 = 0;
		}
	}
#ifdef FEATURE_PRESSURE_SENSOR	
	if(Pressure_Status)
	{
		if(PressureDoingCnt-- == 0)
		{
			Pressure_Status = PRESSURE_NONE;
			CLR_PRESSURE_EN;
			I2C_PRESSURE_GPIO_OUT_LOW;			
			UCB0CTL1 &= ~(UCTXSTT |UCTXSTP);
			UCB0IE &= ~(UCRXIE | UCNACKIE);
		}
	}
#endif
	if(Com1.bit.BatteryRemovalState)
	{
		SwithOffGuardCnt++;
		if(SwithOffGuardCnt >= 2)
		{	
			SET_LOW_BATT_1_EN;		//Battery is exhausted...
			SET_BUZZER;

			if(!ADC_Status)
				ADC_Status = ADC_INIT;
		}
	} 

	if(Factory.PulseOutTest)
	{	
		if(!FastEvent.all) //Pulse Out Test 도 동시애 진행한다..
		{
			TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
			TA0CCTL2 = CCIE;
		}
		FastEvent.bit.PulseOutSig = 1;
		SET_PULSE_OUT;
	}

	if(ComBlockEventFlag.bit.FTM_mode_flag)
		return;
////////////////////////////////////////////////
//             Factory Mode do not excute below code !!         //
////////////////////////////////////////////////

#ifdef FEATURE_SUPPORT_LC_SENSOR  // LC 센서 연결 상태를 확인 후 ESI를 구동한다...
	if(EsiCalState == SENSOR_NOT_CONNECTED_STATE)
	{
		if(READ_LC_SENSOR1)
		{
			EsiCalState = TSM_AUTO_CAL_INIT_STATE;
			Clock_Setting_8Mhz();
			UpdateDisplay();
		}
	}
	else if(EsiCalState == SET_DAC_WAIT_STATE)
	{
		if(EsiSetDacRetryGuardTimeSec--== 0)
			EsiCalState = SET_DAC_INIT_STATE;
	}
#endif	

#ifdef FEATURE_USING_LEAK_TIME_DETECT								
	if(Com2.bit.UsedLeakMeasureTimer && Leak_Alarm_Rotate_Cnt && Leak_Alarm_Speed_LiterPerHour)  // 사용중 미소 노출이 감지 된 상태이고.. 경고 유량 값이 0 이상이면..
	{
		if(InstantFlowSpeedLiterPerHour >=  Leak_Alarm_Speed_LiterPerHour) //정상 speed 로 흐르고 경고 유량 값이 0이 아니면..
		{
			Leak_Measured_NormalSpeed_SecCnt++;
			if(Leak_Measured_NormalSpeed_SecCnt >= LeakAlarmTimeSecDiffPerPulse)
			{	
				Leak_Measured_NormalSpeed_SecCnt = 0;
				Leak_Measured_Rotate_Cnt++;
				if(Leak_Measured_Rotate_Cnt >= Leak_Alarm_Rotate_Cnt)  // 추정 누적 유량이 넘어서면 경고를 울린다..
					Leak_Alarm_DuringUse();
			}
		}
	}
#endif

#ifdef FEATURE_SPREAD_COMM_TIMING
	 if(Com1.bit.ComMinExpired)
	 {
		 if(ComSpread_Sec1_Cnt++ == ComSpread_Offset)
		 {
			 Com1.bit.ComMinExpired = 0;
			 ComWaitSig.bit.Ready_Normal = 1;
		 }
	 }
#endif		

#ifdef FEATURE_AUTO_NORMAL_MODE_REVERT
	if(DispState != NORMAL_DISP_S)
	{
		if(--NormalDispTimerCnt == 0)
		{	
			if(Com2.bit.SettingDataModified) //자동 정상모드로 복구 하더라도 현재의 세팅값은 저장한다..
				SaveUpdateSettingData();
			ProgramState = NORMAL_S;
			DispState = NORMAL_DISP_S;
			DispStateTblIdx = 0;
			FastEvent.bit.BlinkSubDigit = 0;
			UpdateDisplay();
		}
	}
#endif	
	
	if(Com.bit.FlowIconRemoveTimer)
	{
		if(--FlowIconRemoveTimerCnt == 0)
		{
			Com.bit.FlowIconRemoveTimer = 0;
			UpdateDisplay(); // DS_DH에만 해당
		} 
	}

	if(Com.bit.Wait_OK_Rsponse)
	{
		if( Wait_OK_Response_Cnt-- ==0 )
		{
			Com.bit.Wait_OK_Rsponse = 0;
			Cmd_Retry_Count++;
			if( Cmd_Retry_Count >  COMMAND_MAX_RETRY_CNT )
			{
				HW_Reboot_counter++;
				if(HW_Reboot_counter <= MAX_HW_RESET_CNT)
					Module_HW_Reset_Process();
				else //재시도를 다 해도 OK가 안온다...
				{
					if(UartComLock.bit.Uart0_Com_Lock)
						Com_Lock_Release_Counter = 0;
				}
			}
			else
				Com1.bit.At_Tx_start = 1;
		}
	}
	if(Com.bit.AckWaiting)
	{
		if(AckWaitingCnt++ >= MLWULDATA_ACK_WAITING_TIME)
		{ 
			Com.bit.AckWaiting = 0;
			T_data.Basic.Mem.Seq.RetryCnt++;
			if(T_data.Basic.Mem.Seq.RetryCnt <= Max_Data_Retry_Count)
			{
				Cfun0_Cause = CFUN0_ACK_WAITING;
				AT_case = _AT_CFUN0_NUM;
				Com1.bit.At_Tx_start = 1;
			}
		}
	}
	 if(Com.bit.Module_Init_Timer)
	 {
		 if(Module_Init_Cnt-- == 0)
		 {
			 Com.bit.Module_Init_Timer = 0;
			 SlowEvent.bit.Modul_Init_Fail_Alarm = 1;
			 if(DispState == NORMAL_DISP_S && !ComBlockEventFlag.bit.Error_State)
				 UpdateDisplay();
		 }
	 }

	 if(Com.bit.DelayedSendATCmd)
	 {
		 if(DelayedSendATCmdCount-- == 0)
		 { 
			 Com.bit.DelayedSendATCmd = 0;
			 AT_case = Next_AT_Case;
			 Com1.bit.At_Tx_start = 1;
		 }
	 }
 	 
	 if(Com1.bit.Cereg_MLW_Waiting)
	 {
		 if(Cereg_MLW_Waiting_Counter == 0)
		 {
			 Com1.bit.Cereg_MLW_Waiting = 0;
			  SW_Reboot_Counter++;
			 if( SW_Reboot_Counter <= MAX_SW_RESET_CNT)
			 {
			 	if(Reg_State == REGISTERED)
				{	
					 Cfun0_Cause = CFUN0_MLWREG_WAITING;
					 AT_case = _AT_CFUN0_NUM;
				 }
				else
					AT_case = _AT_NRB_NUM;
				 Com1.bit.At_Tx_start = 1;
			 }
			 else //HW Reset
			 { 
			 	HW_Reboot_counter++;
				if(HW_Reboot_counter <= MAX_HW_RESET_CNT)
				{
					if(Reg_State == REGISTERED)
					{ 
						Cfun0_Cause = CFUN0_MLWREG_WAITING;
						AT_case = _AT_CFUN0_NUM;
						Com1.bit.At_Tx_start = 1;
					 }
					else
						Module_HW_Reset_Process();
				}
				else if(HW_Reboot_counter == MAX_HW_RESET_CNT +1)
				{
					if(Reg_State != REGISTERED) // if reg stats is not inservice state, we will clearn earfcn and reboot again.
					{	
						Cfun0_Cause = CFUN0_NEARFCN_CLEAN;
						AT_case = _AT_CFUN0_NUM;
						Com1.bit.At_Tx_start = 1;
					}
				}
			 }
		}
		Cereg_MLW_Waiting_Counter--;
	}
	 if(Com1.bit.HwResetPinHigh)
	 {	
		Com2.bit.Cfun0State = 0;
		 if(HWRebootWaitCnt++ >= WAIT_TIME_AFTER_HW_RESET_HIGH)
		 { 
			Com1.bit.HwResetPinHigh = 0;
			Cmd_Retry_Count = 0;
			Com.bit.AutoObserveReg = 1;
			if(Com.bit.Module_Init_Success)
				AT_case = _AT_NUM;
			else
			{
				AT_case = Next_AT_Case;
				HW_Reboot_counter =0; //부팅 초기화 시 HW reset 은 Count 하지 않는다..
			}
			Com1.bit.At_Tx_start = 1;
		 }
	 }

	 if(Com3.bit.DelayedPostProcess)
	 {
		 if(DelayedPostProcessCounter-- == 0)
		{ 
			Com3.bit.DelayedPostProcess = 0;
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER            
			if(Com.bit.NetworkParameterSendTimerExpired)
			{
				Com.bit.NetworkParameterSendTimerExpired = 0;
				ComWaitSig.bit.Ready_NetworkParameter = 1;
			}
#endif
#ifdef FEATURE_DEVICE_FOTA_UPDATE
			else if(Com.bit.DeviceFotaReportTimerExpired && Device_Fota_MLWEvent == DEVICE_FOTA_OBSERVE_STATE)
			{	
				Com.bit.DeviceFotaReportTimerExpired = 0;  //Device_Fota_Min_Counter 값 초기화는 하지 않는다. 오직 timer expired되었을 때만 한다.
				ComWaitSig.bit.Ready_DevoceFotaReport = 1;
			}
#endif
			if(ComWaitSig.all && (MLW_Reg_Event == MLW_STATE_REG_UPDATED || MLW_Reg_Event == MLW_STATE_OBSERVED))
				UartComLock.bit.Uart0_Com_Lock= 0; //Pending next msg 를 보낸다..
			else if(Module_Fota_MLWEvent == MODULE_FOTA_DOWNLOAD_QUARY_STATE) // download quary 상태이면.. download 하라고 보낸다... COM_LOCK_RELEASE_TIME reset
			{ 
				AT_case = _AT_MODULE_FOTA_DONWLOAD_RSP;
				Com1.bit.At_Tx_start = 1; 
				Com_Lock_Release_Counter = FOTA_LOCK_RELEASE_TIME;
			}
#ifdef FEATURE_SMART_MLWUPDATE			
			else if(Com3.bit.OvserveTimeOut)
			{
				Com3.bit.OvserveTimeOut = 0;
				AT_case = _AT_MLWPOST_UPDATE_REQ;  
				Com1.bit.At_Tx_start = 1; 
			}
#endif
#ifdef FEATURE_MLWDEREG_EVERY_SENDING
			else if(MLW_Reg_Event == MLW_STATE_REG_UPDATED || MLW_Reg_Event == MLW_STATE_OBSERVED)
			{
				AT_case = _AT_MLWPOST_DEREG_REQ;  
				Com1.bit.At_Tx_start = 1; 
			}
#endif			
			else
				Com_Lock_Release_Counter = 0;

		}
	 } 
	 
	if(UartComLock.bit.Uart0_Com_Lock)
	{
		if(Com_Lock_Release_Counter-- == 0)
		{
			HW_Reboot_counter = 0;
			SW_Reboot_Counter = 0;
			ModuleAtiveTime += 20;

			if(MLW_Reg_Event != MLW_STATE_REG_UPDATED && MLW_Reg_Event != MLW_STATE_OBSERVED) // 실패한 경우에는 
			{
				AT_case = _AT_CFUN0_NUM;
				Com1.bit.At_Tx_start = 1;
				Cfun0_Cause = CFUN0_COMM_FAIL;
			}
			else
			{
				UartComLock.bit.Uart0_Com_Lock = 0;
				if(Bip_State != BIP_SUCCESS)
					AT_case = _AT_BIPST_QUERY;
				else
					AT_case = _AT_IDLE; //reset을 해도 안되면 다음 주기로 넘김...
			}
		}
		else
			ModuleAtiveTime++;
	}
}


#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Meter_Unit.h"
#include "Timer.h"
#include "Memory.h"
#include "Buzzer.h"
#include "Meter_function.h"
#include "Util.h"
#ifdef FEATURE_SUPPORT_LC_SENSOR
#include "esiConfig.h"
#include "esiCalibration.h"
#endif

#ifdef FEATURE_SUPPORT_REED_SWITCH
// 5 0 6 3 
//static uint8_t next_state_machine_tbl[8] = {6,-1,-1,5,-1,0,3,-1};

//Sensor 구별 없이 동작 시키는 방법 ..
//  1 0 2 3 
#if (defined CUSTOMER_DAE_HAN || defined CUSTOMER_DAE_SUNG)
static uint8_t next_state_machine_tbl[4] = {1,3,0,2};	// forward state sequence:  3-> 2->0->1  so, if state is 0 , next state is 1, if state is 1, next  state is 3, if state is 2 next  state is 0
                                                                                    // so forward sate muchine is ( 1, 3, 0, 2}

static uint8_t reverse_state_machine_tbl[4] = {2,0,3,1};	// reverse state sequence:  3->1-> 0->2  so, if state is 0 , reverse state is 2, if state is 1, reverse state is 0, if state is 2 reverse state is 3
                                                                                    // so reverse sate muchine is ( 2, 0, 3, 1}
#else
static uint8_t next_state_machine_tbl[4] = {2,0,3,1};	// forward state sequence:  3->1-> 0->2  so, if state is 0 , next state is 2, if state is 1, next state is 0, if state is 2 next state is 3
                                                                                    // so next sate muchine is ( 2, 0, 3, 1}

static uint8_t reverse_state_machine_tbl[4] = {1,3,0,2};	// reverse state sequence:  3-> 2->0->1  so, if state is 0 , reeverse state is 2, if state is 0, rever state is 1, if state is 2 reverse state is 0
                                                                                    // so reverse sate muchine is ( 1, 3, 0, 2}
#endif
																																										
                                                                                    
#endif
//static uint8_t state_machine_tbl[4] = {1,3,0,2};

void Timer_Init(void)
{
    TA0CTL = TASSEL__ACLK | MC__CONTINUOUS | ID__8 | TACLR;  // 32768 / 8 = 4096 hz 
    
    TA1CTL = TASSEL__ACLK | MC__CONTINUOUS | TACLR ;
    
    TA2CTL = TASSEL__ACLK | MC__CONTINUOUS| ID__8 | TACLR;  // 32768 / 8 = 4096 hz 
    
    TA3CTL = TASSEL__ACLK | MC__CONTINUOUS | ID__8 | TACLR;  // 32768 / 8 = 4096 hz 

#ifdef FEATURE_PWM_BUZZER_SUPPORT
    TB0CTL = TBSSEL__ACLK | MC__UP;
	TB0CCTL6 = OUTMOD_7;
	TB0CCR0 = PWM_BUZZER_CYCLE_CNT;
	TB0CCR6 = PWM_BUZZER_TOGGLE_CNT;
#endif

#ifdef FEATURE_SUPPORT_REED_SWITCH
#ifndef FEATURE_PWM_BUZZER_SUPPORT
    TB0CTL = TBSSEL__ACLK | MC__CONTINUOUS; //MC__UP;//MC__CONTINUOUS; 
											// Use ACLK as clock source,
                                            // Start timer in continuous mode
#endif                                          
    TB0CCTL2 =  CAP | CM_3 | CCIS_0 | SCS |CCIE;
											// Enable capture mode,
                                            // Capture both.edge,
                                            // Use CCI2A,
                                            // Synchronous capture,
                                            // Enable capture interrupt
	TB0CCTL4 = CAP | CM_3 | CCIS_1 | SCS |CCIE;
											// Enable capture mode,
											// Capture both.edge,
											// Use CCI2B,
											// Synchronous capture,
											// Enable capture interrupt


	if(TB0CCTL2 & CCI)
		Stflag.bit.Pulse0_Capture = 1;

	if(TB0CCTL4 & CCI)
		Stflag.bit.Pulse1_Capture = 1;
	
	InitialForwardStateCnt();

	TA2CCTL0 = 0;		// 
#endif
}

// Timer0_A0 interrupt service routine
//TA0.0
#pragma vector = TIMER0_A0_VECTOR
__interrupt void Timer0_A0_ISR (void)
{
//	if(SlowEvent.all)
	{
		TA0CCR0 += TIMERA0_2HZ_TIME; // 2 HZ 확인  WDT (4096/2 = 2048)
		Com.bit.Clock2HzInd = 1;
		__low_power_mode_off_on_exit();
	}
//	else
//		TA0CCTL0 = 0;
}

// Timer0_A1 Interrupt Vector (TAIV) handler
//TA0.1 -TA0.6
#pragma vector=TIMER0_A1_VECTOR
__interrupt void TIMER0_A1_ISR(void)
{
	switch(__even_in_range(TA0IV, TA0IV_TAIFG))
	{
		case TA0IV_TACCR1:                      // used Buzzer Interval 0.5 Sec
			TA0CCR1 += BUZZER_RING_TICK_TIME;
			Buzzer_Tick_Cnt++;
			if(!Stflag.bit.OneShot_Buzzer)// Conti Buzzer 중 one shot buzzer 가 들어온 경우를 고려.. oneshot buzzer 가 아닌 경우에만 주기 timer 를 계산한다..
			{
				if(Buzzer_Tick_Cnt >= Buzzer_Cycle_Time)
				{
					SET_BUZZER_EN;
					Buzzer_Tick_Cnt = 0;
					//SET_LED;
					BUZZER_RING_START;
				}
				else if(Buzzer_Tick_Cnt == Buzzer_Ring_Cnt)
				{
					BUZZER_RING_STOP;
					CLR_BUZZER_EN; 
				}
			}
			else 
			{
				Stflag.bit.OneShot_Buzzer = 0;
				BUZZER_RING_STOP;
				CLR_LED;
				CLR_BUZZER_EN; 
				if(Stflag.bit.Conti_Buzzer)
					Buzzer_Tick_Cnt = Buzzer_Ring_Cnt;// Oneshot Buzzer와 충돌된 경우에는 주기 부저가 방금 완료된 것 처럼 처리..
				else  // 부저 완전 종료..
					TA0CCTL1 = 0;
			}
			break;               
		case TA0IV_TACCR2: 
			if(FastEvent.all)
			{
				TA0CCR2 += TIMERA0_32HZ_TIME; //32 hz (4096/320=128)     32hz 주기..
				Com1.bit.Clock32HzInd = 1;
				__low_power_mode_off_on_exit();
			}
			else
				TA0CCTL2 = 0;			//Timer Stop
			break;               // CCR2 not used
		default: 
			break;
	}
}

// Timer1_A0 interrupt service routine
//TA1.0
#ifndef FEATURE_PWM_BUZZER_SUPPORT
#pragma vector = TIMER1_A0_VECTOR
__interrupt void Timer1_A0_ISR (void)
{
	TA1CCR0 = TA1R + BUZZER_PHASE_DELAY_CNT; //통신 메시지 전송후 제어 메시지 처리와 겹치면 부저가 끊긴다..
//	TA1CCR0 += BUZZER_PHASE_DELAY_CNT;
	XOR_BUZZER;
}
#endif


#ifdef FEATURE_SUPPORT_REED_SWITCH
//TA1.1-TA1.2
#pragma vector = TIMER1_A1_VECTOR
__interrupt void Timer1_A1_ISR (void)
{
	switch(__even_in_range(TA1IV, TA1IV_TAIFG))
	{
		case TA1IV_TACCR1:
			if(Com3.bit.WhichReedSWMalFunction) // RS#1 is malfunction
			{
				if(PulseEventProcessISR_OneRS(Stflag.bit.Pulse0_Capture))
					__low_power_mode_off_on_exit();
			}
			TA1CCTL1 = 0; 		//Timer Stop	
			break;
			
		case TA1IV_TA1CCR2:
			if(!Com3.bit.WhichReedSWMalFunction) // RS#0 is malfunction
			{
				if(PulseEventProcessISR_OneRS(Stflag.bit.Pulse1_Capture))
					__low_power_mode_off_on_exit();
			}
			TA1CCTL2 = 0; 		//Timer Stop	
			break;
			
		default:
			break;
	}
}
#endif

#ifdef FEATURE_FLOW_TEST_SIMULATOR
// Timer2_A0 interrupt service routine
//TA2.0
#pragma vector = TIMER2_A0_VECTOR
__interrupt void Timer2_A0_ISR (void)
{
	if(FlowSimulationTimeOverFlowCnt)
		FlowSimulationTimeOverFlowCnt--;
	else if(!Com2.bit.SimuationModeWaitFraction)
	{
		if(FlowSimulationTimeFraction > 4)  // 1ms 이상인 경우..
		{
			TA2CCR0 += FlowSimulationTimeFraction;
			Com2.bit.SimuationModeWaitFraction = 1;
		}
		else  // 4보다 작은 경우는 바로 timerout 선언..
		{
#ifdef FEATURE_SUPPORT_REED_SWITCH					
			CurPulseState++; // for Unused Leak Test
#endif			
			IncreaseMeterValueISR();
			FlowSimulationTimeOverFlowCnt = FlowSimulationTimeOverFlow;
			__low_power_mode_off_on_exit();
		}
	}
	else // sWaitFractionTimeOut 인 경우..
	{
#ifdef FEATURE_SUPPORT_REED_SWITCH				
		CurPulseState++; // for Unused Leak Test
#endif		
		IncreaseMeterValueISR();
		if(FlowSimulationTimeOverFlow) // 16초 이상인 경우..
		{
			FlowSimulationTimeOverFlowCnt = FlowSimulationTimeOverFlow - 1; // 여기서 한번 돌기 때문에 -1 해주어야 함..
			Com2.bit.SimuationModeWaitFraction = 0;
		}
		else
			TA2CCR0 += FlowSimulationTimeFraction;
		__low_power_mode_off_on_exit();
	}
}
#endif

// Timer2_A1 interrupt service routine
//TA2.1
#if (defined FEATURE_UART_TX_VIA_DMA_SUPPORT || defined FEATURE_DPLC_SUPPORT)
#pragma vector = TIMER2_A1_VECTOR
__interrupt void Timer2_A1_ISR (void)
{
	switch(__even_in_range(TA2IV, TA2IV_TAIFG))
	{
		case TA2IV_TACCR1:
			UCA1IE = UCRXIE;		// RX를 살린다..
			UCA1IFG = 0;
			TA2CCTL1 = 0; // Timer Stop
			Com1.bit.Uart1_Response = 0;
			UartComLock.bit.Uart1_Com_Lock = 0; 
			Com2.bit.Uart1_Tx_ing = 0;
			break;

		default:
			break;
	}
}
#endif

#ifdef FEATURE_SUPPORT_LC_SENSOR
// Timer0_A3 interrupt service routine
//TA3.0
#pragma vector = TIMER3_A0_VECTOR
__interrupt void Timer3_A0_ISR (void)
{
	LcSensorFlag.EsiInitTimeOut = 1; // 바로 빠져 나와라..
	TA3CCTL0 = 0;
}
#endif	

//TA3.1~3.4
#pragma vector = TIMER3_A1_VECTOR
__interrupt void TIMER3_A1_ISR(void)
{
	//SET_TEST3
	switch (__even_in_range(TA3IV, TA3IV_TAIFG))
	{
#ifdef FEATURE_SUPPORT_LC_SENSOR
		case TA3IV_TACCR1:
			TA3CCTL1 = 0;
			LcSensorFlag.EsiReCalTimeOut = 1; // 바로 빠져 나와라..
			LcSensorFlag.EsiQ6Flag = 1; // 바로 빠져 나와라..
	    	__low_power_mode_off_on_exit();       // exit low power mode from ReCal_ScanIF ;
			break;
#endif			
		case TA3IV_TACCR2:
			PluseGapTimeOverFlowCnt +=16;  //65535/ 4096 = 16
			if(PluseGapTimeOverFlowCnt >= PulseDiffTime_MaxTimeSec)	// Pulse 간격이 지정된 시간 보다 길어지면 0 l/h 로 간주 이후 시간 측정은 무의미..
			{
				PluseGapTimeOverFlowCnt = 3600;  // 1시간 동안 흐르지 않는 것으로 처리..
				Leak_Speed_Detect_Cnt = 0;				
				InstantFlowSpeedLiterPerHour = 0;
#ifdef FEATURE_USING_LEAK_TIME_DETECT								
				Com2.bit.UsedLeakMeasureTimer = 0;	// 사용중 미소 누출 Timer Stop
				Leak_Measured_NormalSpeed_SecCnt = 0;
#endif				
				if(!St2.bit.UsedGasLeak)
				{	
					Leak_Measured_Rotate_Cnt = 0;
#ifdef FEATURE_USING_LEAK_TIME_DETECT								
					UsedLeakLimitTimerCnt = 0;
#endif
				}
				TA3CCTL2 = 0;
			}
			break;
		case TA3IV_TACCR3: // rx-end timer
			TA3CCTL3 = 0;
			Com1.bit.Uart0_Rx_Ind = 1; 
			__low_power_mode_off_on_exit();
			break; 
		case TA3IV_TACCR4:
			TA3CCTL4 = 0;
			Com1.bit.Uart1_Rx_ing = 0;
#ifdef FEATURE_FOTA_LOCAL_TEST			
			if(AT_case == _AT_DEVICE_FOTA_DATA_RECEIVE)
				Com1.bit.Uart0_Rx_Ind = 1; 
			else
#endif
			Com1.bit.Uart1_Rx_Ind = 1; 
			__low_power_mode_off_on_exit();
			break;       
		default:
			break;
	}
}

#ifdef FEATURE_SUPPORT_REED_SWITCH
//TB0.0  can not be used, because , TB0 is used for CC mode.
// Timer0_B3 CC1-4, TB Interrupt Handler
//TB0.1~TB0.6
#pragma vector = TIMER0_B1_VECTOR
__interrupt void TIMER0_B1_ISR(void)
{
	switch (__even_in_range(TB0IV, TB0IV_TBIFG)) {
//		case TB0IV_TB0CCR1:
// 			break;
		case TB0IV_TB0CCR2:
			if (TB0CCTL2 & CCI)  //CCI
				Stflag.bit.Pulse0_Capture = 1;
			else
				Stflag.bit.Pulse0_Capture = 0;
			CurPulseState = ((Stflag.bit.Pulse1_Capture<<1) | Stflag.bit.Pulse0_Capture); 		
			if(!Com3.bit.ReedSWMalFunctionDetect)
			{	
				if(PulseEventProcessISR())
					__low_power_mode_off_on_exit();
			}
			else
			{
				CheckDualModeState_DuringMalFuntionState();
				if(Stflag.bit.Pulse0_Capture)
					TA1CCR1 = TA1R + RS_HIGH_STATE_GUARD_TIME;
				else
					TA1CCR1 = TA1R + RS_LOW_STATE_GUARD_TIME;
				TA1CCTL1 = CCIE;
			}
			break;
			
//	case TB0IV_TB0CCR3:
//		break;

		case TB0IV_TB0CCR4:
			if (TB0CCTL4 & CCI)  //CCI
				Stflag.bit.Pulse1_Capture = 1;
			else
				Stflag.bit.Pulse1_Capture = 0;
			CurPulseState = ((Stflag.bit.Pulse1_Capture<<1) | Stflag.bit.Pulse0_Capture);
			if(!Com3.bit.ReedSWMalFunctionDetect)
			{	
				if(PulseEventProcessISR())
					__low_power_mode_off_on_exit();
			}
			else
			{
				CheckDualModeState_DuringMalFuntionState();
				if(Stflag.bit.Pulse1_Capture)
					TA1CCR2 = TA1R + RS_HIGH_STATE_GUARD_TIME;
				else
					TA1CCR2 = TA1R + RS_LOW_STATE_GUARD_TIME;
				TA1CCTL2 = CCIE;
			}
			break;

//		case TB0IV_TB0CCR5:
//		case TB0IV_TB0CCR6:
		default:
		break;
	}
}

void InitialForwardStateCnt(void)
{
	PrevPulseState= (Stflag.bit.Pulse1_Capture<<1) | Stflag.bit.Pulse0_Capture;
	switch(PrevPulseState)
	{
		case 3:
			Forward_State_Cnt =0;
			break;
		case 0:
			Forward_State_Cnt =2;
			break;
#if (defined CUSTOMER_DAE_HAN || defined CUSTOMER_DAE_SUNG)
		case 2:
			Forward_State_Cnt =1;
			break;
		case 1:
			Forward_State_Cnt =3;
			break;

#else
		case 2:
			Forward_State_Cnt =3;
			break;
		case 1:
			Forward_State_Cnt =1;
			break;
#endif		
    }
}

uint8_t PulseEventProcessISR(void)
{
	uint8_t bExitLpm = 0;
	uint8_t CompensationCnt;
	
	if(next_state_machine_tbl[PrevPulseState] == CurPulseState)
	{
		Forward_State_Cnt++;
		RsStateMonitor <<= 1;
		RsStateMonitor |= 0x01;
		if(Forward_State_Cnt >= 4)
		{
			TA3CCTL2 = 0;
			Forward_State_Cnt = 0;
			IncreaseMeterValueISR();
			bExitLpm = 1;
		}
	}
	else if( reverse_state_machine_tbl[PrevPulseState] == CurPulseState)
	{
		RsStateMonitor <<= 1;
		PuseStateReverseCnt++;
		Forward_State_Cnt--;
		if(Forward_State_Cnt <=-4)
		{
			Forward_State_Cnt = 0;
			Com3.bit.ReverseFlowInd = 1;
			DecreaseMeterValueISR();
			bExitLpm = 1;
		}
	}
	else // 2단계 점프를 한 경우에는 Count 값을 초기화 한다.. ( 이동중 흔들리는 경우로 판단..)
	{
		PuseStateUnknownCnt++;
		Forward_State_Cnt = 0;
	}
	if(RsStateMonitor == 0xAAAA) // 1010 1010 1010 1010 (FRFRFRFR) 로 인식 된 경우
	{
		RsStateMonitor = 0; // it is necessary..
		Com3.bit.ReedSWMalFunctionDetect = 1;
		if(!St1.bit.MemoryError)
		{ 
			St1.bit.MemoryError	= 1;
			ComWaitSig.bit.Ready_EMC = 1;
		}
		ICON_DOT_MEM |= ICON_DOT_HIGH;  // DS_DH에만 해당..
		
		MalFunctionPrevPulseState = 2;
		if((PrevPulseState - CurPulseState)& 0x01)	// 1+ 0 or 3+2 일 경우에는 Pulse1_Capture 이 고장..
			Com3.bit.WhichReedSWMalFunction = 1;
		else	// 그 외의 경우 Pulse0_Capture 이 고장..   2+0  or 3+1 
			Com3.bit.WhichReedSWMalFunction = 0;
#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
		if(CalGearNaturalNum)
		{
			NaturalAddDec =  __bcd_add_short(Dec_Counter_L, CalGearNaturalNumDecComplemant);
			if(NaturalAddDec > Dec_Counter_L)
				Dec_Counter_H = __bcd_add_short(Dec_Counter_H, 0x9999);
			Dec_Counter_L = NaturalAddDec;
		}
#endif
		for(CompensationCnt = 8; CompensationCnt > 0; CompensationCnt--)
			IncreaseMeterValueISR();
	}
	PrevPulseState = CurPulseState;
	return bExitLpm;
}

uint8_t PulseEventProcessISR_OneRS(uint8_t PulseState)
{
	uint8_t bExitLpm = 0;
	if(PulseState != MalFunctionPrevPulseState)
	{
		if(PulseState)
		{	
			TA3CCTL2 = 0;
			IncreaseMeterValueISR();
			bExitLpm = 1;
		}
		MalFunctionPrevPulseState = PulseState;
	}
	return bExitLpm;
}

void CheckDualModeState_DuringMalFuntionState(void)
{
	if(next_state_machine_tbl[PrevPulseState] == CurPulseState)
		Forward_State_Cnt++;
	else
		Forward_State_Cnt = 0;
	if(Forward_State_Cnt >= 8 && CurPulseState == 3) // Both RS state are 1, we will change the malfunction state.
	{
		Com3.bit.ReedSWMalFunctionDetect = 0;
		St1.bit.MemoryError	= 0;
		//ComWaitSig.bit.Ready_EMC = 1;
		ICON_DOT_MEM &= ~ICON_DOT_HIGH;  // DS_DH에만 해당..
		Forward_State_Cnt = 0;
	}
	PrevPulseState = CurPulseState;
}


#endif

void IncreaseMeterValueISR(void)
{
#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
	uint16_t NaturalAddDec;
#endif
	uint16_t TA3Register = TA3R;

	Stflag.bit.Inc_Pulse_Counter = 1;
	GearRotationNum++;
#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
	if(CalGearNaturalNum)
	{	
		NaturalAddDec =  __bcd_add_short(Dec_Counter_L, CalGearNaturalNum);
		if(NaturalAddDec < Dec_Counter_L)
			Dec_Counter_H = __bcd_add_short(Dec_Counter_H, 0x0001);
		Dec_Counter_L = NaturalAddDec;
	}
#endif

#ifdef CUSTOMER_DAE_SUNG
	if(CalGearAccumTable[GearRotationNum>>3] & (0x01 << (GearRotationNum &0x0007)))
#else
	if(CalGearAccumTable[GearRotationNum])
#endif				
	{
		Dec_Counter_L =  __bcd_add_short(Dec_Counter_L, 0x0001);
		if(Dec_Counter_L == 0x0000)
			Dec_Counter_H = __bcd_add_short(Dec_Counter_H, 0x0001);
	}
	if(GearRotationNum >= CalGearTblDenominator[CalGearIndex])
		GearRotationNum = 0;

	PluseGapTime4096 = TA3Register - TA3CCR2;  //TA3Register < TA3CCR2 case also correct.

	PluseGapTimeSec = PluseGapTimeOverFlowCnt;
	PluseGapTimeOverFlowCnt = 0; 
	TA3CCR2 = TA3R;
	TA3CCTL2 = CCIE;
}

void DecreaseMeterValueISR(void)
{
#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
	uint16_t NaturalAddDec;
#endif
	Stflag.bit.Inc_Pulse_Counter = 1;
	if(GearRotationNum == 0)
		GearRotationNum = CalGearTblDenominator[CalGearIndex];
#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
	if(CalGearNaturalNum)
	{
		NaturalAddDec =  __bcd_add_short(Dec_Counter_L, CalGearNaturalNumDecComplemant);
		if(NaturalAddDec > Dec_Counter_L)
			Dec_Counter_H = __bcd_add_short(Dec_Counter_H, 0x9999);
		Dec_Counter_L = NaturalAddDec;
	}
#endif
#ifdef CUSTOMER_DAE_SUNG
	if(CalGearAccumTable[GearRotationNum>>3] & (0x01 << (GearRotationNum &0x0007)))
#else
	if(CalGearAccumTable[GearRotationNum] )
#endif				
	{
		Dec_Counter_L =  __bcd_add_short(Dec_Counter_L, 0x9999);
		if(Dec_Counter_L == 0x9999)
			Dec_Counter_H = __bcd_add_short(Dec_Counter_H, 0x9999);
	}
	GearRotationNum--;
}


void Clock32HzProcess(void )
{
	Com1.bit.Clock32HzInd = 0;
	if(FastEvent.bit.ReturnButton)			//	port test 
	{
	    if(!READ_RETURN)
		{
			RetrunKeyPressCounter++;
			if(!(RetrunKeyPressCounter & 0x0F) && (RetrunKeyPressCounter < PRESS_TIME_FOR_LONG_KEY))
			{
				if(!ComBlockEventFlag.bit.FTM_mode_flag)	 // FTM : Factory Test Mode에서는 설정 아이콘 toggle 안 함
					ICON_TIME_MEM ^= ICON_TIME;	// 감지되면 toggle 시작  대한은 시간 아이콘이 항상 사라져 있기 때문에 바로 Blinking 한다..
			}
			else if(RetrunKeyPressCounter == PRESS_TIME_FOR_LONG_KEY)
			{
				Key.bit.ReturnLongConfirmed = 1;
				FastEvent.bit.ReturnButton = 0;
			}
		}
		else
		{	
			FastEvent.bit.ReturnButton = 0;
			ICON_TIME_MEM &= ~ICON_TIME;  //시간 아이콘은 항상 Off 한다..
			if(RetrunKeyPressCounter > MINUMUM_PRESS_TIME)
			{
				if(!ComBlockEventFlag.bit.FTM_mode_flag)	 // FTM : Factory Test Mode에서는 통신 메시지 전송 안함..
					ComWaitSig.bit.Ready_Com = 1;
			}
		}
	}
#ifdef FEATURE_PRO_DIG_INC_KEY_SUPPORT			
#ifdef FEATURE_PRO_DIG_LONG_KEY	
	else if(FastEvent.bit.ProgKeyPressInd)
	{
		if(!READ_PRO_BUTTON) 
		{
			if(++KeyPressedTimerCnt >= 0x10)
			{
				if(!(KeyPressedTimerCnt & 0x0007)) // 250ms Long Key process
					Key.bit.ProKeyPressConfirmed = 1;
			}
		}
		else
			FastEvent.bit.ProgKeyPressInd = 0;
	}
	else if(FastEvent.bit.DigKeyPressInd)
	{
		if(!READ_DIG_BUTTON) 
		{
			if(++KeyPressedTimerCnt >= 0x10)
			{
				if(!(KeyPressedTimerCnt & 0x0007)) // 250ms Long Key process
					Key.bit.DigKeyPressConfirmed = 1;
			}
		}
		else
			FastEvent.bit.DigKeyPressInd = 0;
	}
#endif
	else if(FastEvent.bit.IncKeyPressInd)
	{
		if(!READ_INC_BUTTON) 
		{
			if(++KeyPressedTimerCnt >= 0x10)	// 0.5초 이상 눌리면..
			{
				if(!(KeyPressedTimerCnt & 0x0007)) // 250ms Long Key process
					Key.bit.IncKeyPressConfirmed = 1;
			}
		}
		else
			FastEvent.bit.IncKeyPressInd = 0;
	}
	else if(FastEvent.bit.BlinkSubDigit)
	{
		if(!(++BlinkingCnt&0x07))
			BlinkDisplay();
	}
#endif
	if(FastEvent.bit.Tx_Icon_On)
	{
		if(--Tx_icon_on_Counter == 0)
		{
			FastEvent.bit.Tx_Icon_On = 0;
			ICON_RAD_MEM &=~ ICON_RAD;
			ICON_ANT_MEM &=~ ICON_ANT;
		}
	}
	if(FastEvent.bit.Rx_Icon_On)
	{
		if(--Rx_icon_on_Counter == 0)
		{
			FastEvent.bit.Rx_Icon_On = 0;
			if(Com3.bit.Uart1_On)
				ICON_COMM_MEM |= ICON_COMM;
			else
				ICON_COMM_MEM &= ~ ICON_COMM;
		}
	}
	if(FastEvent.bit.HwResetPinLow)
	{
		if(--HWRebootWaitCnt == 0)	// 32ms *2 = 64ms 확보..
		{
			TotalHwResetCnt++;
			FastEvent.bit.HwResetPinLow = 0;
			Com1.bit.HwResetPinHigh = 1;
			Log_Save("HW Reset", 9, UPLINK);
			SET_MODEM_RESET;
		}
	}
	
	if(FastEvent.bit.ADC_en)
	{
		if(++Battery.Counter == 0x02) // 32~64 ms
		{
			FastEvent.bit.ADC_en = 0;
			ADC_Status = ADC_MEASURE_START;
		}
	}

#ifdef FEATURE_PULSE_OUT_SUPPORT
	if(FastEvent.bit.PulseOutSig)
	{
		FastEvent.bit.PulseOutSig = 0;
		CLR_PULSE_OUT;
	}
#endif

#ifdef FEATURE_PRESSURE_SENSOR	
	if(FastEvent.bit.PressureSensorInitGuard)
	{
		if( Pressure.Counter-- == 0)
		{
			Pressure_Status = PRESSURE_MEASURE_START;
			FastEvent.bit.PressureSensorInitGuard = 0;
			Pressure.Counter = 0;
		}
	}
#endif	

#ifdef FEATURE_VALVE_CONTROL_SUPPORT
	if(FastEvent.bit.MotorMoving)
	{
		if(--ValveWorkingCnt == 0)
		{
			FastEvent.bit.MotorMoving = 0;
			MOTOR_COAST;
//			MOTOR_BREAK;
			CLR_DRV_OUT;
			ValveStatus &= VALVE_COMPLETE_MASK;  //ing --> ed 로 변경..
			ValveStatus_Fram = ValveStatus;
		}
	}
#endif
}


void Clock2HzProcess(void)
{
	Com.bit.Clock2HzInd = 0;
	
	if(SlowEvent.bit.BatteryBlink) //Low battary Blinking we will not use 32 hz clock because of low battary..
		ICON_BAT_L0_MEM ^= ICON_BAT_L0;
	
	if(SlowEvent.bit.Modul_Init_Fail_Alarm && !Com3.bit.Uart1_On)
	{
		ICON_COMM_MEM ^= ICON_COMM;
		//XOR_LED;  //소모 전류 이슈로 삭제 함..
	}
	if(ComBlockEventFlag.bit.Error_State && DispState == NORMAL_DISP_S)
		DI1_MEM ^= BlinkLcdMemData;
}


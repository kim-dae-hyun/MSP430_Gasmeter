#include "Cust_lgit_target.h"
#include <msp430.h>
#include <string.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Meter_Unit.h"
#include "Meter_function.h"
#include <string.h>
#include "Buzzer.h"
#include "Factory.h"
#include "ADC.h"
#include "Memory.h"
#include "Util.h"
#include "Uart.h"
#include "Key.h"
#include "Timer.h"
#include "InfoMemory.h"


#ifdef CUSTOMER_DAE_SUNG
/*
Number        1	     2	      3	  4	 5	       6	   7	   8	 9	     21	 22	 23	 24	  25	  26	   27	   28
Numerator	3	    123	 57	 39	15	123	 21	117	 5	     41	 63	123	   5	 117	  57	 123	   15
Denominator	10	408	188	128	49	400	 68	376	16	392	212	416	  17	 400	 196	  424	52
*/
const uint8_t CalGearTblNumerator[GEAR_TYPE_MAX_NUM]    = {3,123,57,39,15,123,21,117,5,117,63,123,5,117,57,123,15};
const uint16_t CalGearTblDenominator[GEAR_TYPE_MAX_NUM] = {10,408,188,128,49,400,68,376,16,392,212,416,17,400,196,424,52};
const uint8_t CalGearTblBcd[GEAR_TYPE_MAX_NUM] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28};
const char GAS_METER_TYPE_DEFAULT[]="022";

#elif(defined CUSTOMER_DAE_HAN)
/*
Number        1 2
Numerator	1 1
Denominator	2 1
*/
const uint8_t CalGearTblNumerator[GEAR_TYPE_MAX_NUM]    = {1, 1};
#ifdef FEATURE_SUPPORT_REED_SWITCH
const uint8_t CalGearTblDenominator[GEAR_TYPE_MAX_NUM] = {2, 1};
const uint8_t CalGearTblBcd[GEAR_TYPE_MAX_NUM] = {0x05,0x10};
#else
const uint8_t CalGearTblDenominator[GEAR_TYPE_MAX_NUM] = {1, 2};
const uint8_t CalGearTblBcd[GEAR_TYPE_MAX_NUM] = {0x10,0x05};
#endif
const char GAS_METER_TYPE_DEFAULT[]="002";

#elif (defined CUSTOMER_G_TECH)
/*
Number        1 2
Numerator	1 1
Denominator	2 1
*/
#ifdef FEATURE_SUPPORT_REED_SWITCH
const uint8_t CalGearTblNumerator[GEAR_TYPE_MAX_NUM]    = {1, 1};
const uint8_t CalGearTblDenominator[GEAR_TYPE_MAX_NUM] = {2, 1};
const uint16_t CalGearTblBcd[GEAR_TYPE_MAX_NUM] = {0x500, 0x1000};
#else
const uint8_t CalGearTblNumerator[GEAR_TYPE_MAX_NUM]    = {12};
const uint8_t CalGearTblDenominator[GEAR_TYPE_MAX_NUM] = {25};
const uint16_t CalGearTblBcd[GEAR_TYPE_MAX_NUM] = {0x480};
#endif
const char GAS_METER_TYPE_DEFAULT[]="012";

#endif

void CalGearAccumTableGenerator(void)
{
	uint16_t index;
	uint16_t tot_liter = 0;
	uint16_t pre_tot_liter = 0;
#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
	uint32_t NumeratorFraction;  // 500* 135 > 65535
 	CalGearNaturalNum = CalGearTblNumerator[CalGearIndex]/CalGearTblDenominator[CalGearIndex];
	CalGearNaturalNumDecComplemant = Hex2Bcd16(10000 - CalGearNaturalNum);	
	NumeratorFraction = CalGearTblNumerator[CalGearIndex] - CalGearNaturalNum;
#endif
	
	for(index = 0; index <= CalGearTblDenominator[CalGearIndex]; index++)	// 0 번째 bit는 사용하지 않는다..
	{
#ifdef CUSTOMER_DAE_SUNG
		if(!(index & 0x0007))
			CalGearAccumTable[index>>3] = 0;
		tot_liter = CalGearTblNumerator[CalGearIndex] * index /CalGearTblDenominator[CalGearIndex];
		if(tot_liter > pre_tot_liter)
		{
			CalGearAccumTable[index>>3] |= (0x01 <<(index &0x0007));
			pre_tot_liter = tot_liter;
		}
#else
#ifdef FEATURE_OVER_ONE_LITER_PER_PULSE_SUPPORT
 		tot_liter = NumeratorFraction * index /CalGearTblDenominator[CalGearIndex];
#else
		tot_liter = CalGearTblNumerator[CalGearIndex] * index /CalGearTblDenominator[CalGearIndex];
#endif
		if(tot_liter > pre_tot_liter)
		{
			CalGearAccumTable[index] = 0x01;
			pre_tot_liter = tot_liter;
		}
		else
			CalGearAccumTable[index] = 0x00;
#endif		
	}
#if (defined CUSTOMER_DAE_SUNG ||(defined CUSTOMER_G_TECH && defined FEATURE_SUPPORT_LC_SENSOR))
	uint32_t temp32;
	temp32 = INSTANCE_FLOW_SPEED_MAX_TIME_SEC;
	temp32 *= CalGearTblNumerator[CalGearIndex];
	temp32 /= CalGearTblDenominator[CalGearIndex];
	PulseDiffTime_MaxTimeSec = (uint16_t)temp32;
#else
	if(CalGearIndex == 0)
		PulseDiffTime_MaxTimeSec = INSTANCE_FLOW_SPEED_MAX_TIME_SEC >> 1;
	else
		PulseDiffTime_MaxTimeSec = INSTANCE_FLOW_SPEED_MAX_TIME_SEC;
#endif	
}

#ifdef FEATURE_INJUSTICE_USE_CHECK
void Injustice_Use_Process(void)
{
	Com.bit.InJusticeInd = 0;
	if( READ_MAGNET_CHK )          // 자석이 없으면..
	{
		if(St2.bit.InjusticeUse)
		{
			if(!ComWaitSig.bit.Ready_EMC)      // 부정 사용 상태에서 자석이 떨어지고 긴급 메시지 대기가 아니면..			
			{
				St2.bit.InjusticeUse = 0;
				ComWaitSig.bit.Ready_EMC = 1;
			}
			if(!ComBlockEventFlag.bit.Error_State)
				Buzzer_Stop();
		}
	}
	else // 자석이 감지되면서, 
	{
		if(!St2.bit.InjusticeUse) //부정 사용중이 아니면..
		{	
			St2.bit.InjusticeUse = 1;
			ComWaitSig.bit.Ready_EMC = 1;
		}
		Buzzer_Meter_Alarm();
	}
}
#endif

#ifdef FEATURE_72H_NOT_USE_ALARM_SUPPORT
void UnusedEventFor72H(void)
{
	if(!St1.bit.Unused72H)
	{	
		St1.bit.Unused72H = 1;
		if(!ComBlockEventFlag.bit.Error_State)
			UpdateDisplay();
	}
}
#endif

#ifdef FEATURE_720H_USE_ALARM_SUPPORT
void ContinueUseAlarmFor720H(void)
{
#ifdef FEATURE_720H_USED_ST1_21TH_BIT			
	if(!St3.bit.GasUsed720h)
	{
		St3.bit.GasUsed720h = 1;
		ComWaitSig.bit.Ready_EMC		= 1;
		if(!ComBlockEventFlag.bit.Error_State)
		{	
			ComBlockEventFlag.bit.Error_State	= 1;			// 외부 경고 상태 이다.
			LcdAlarmStatus = CONTINUE_720H_USE_ALARM;
			if(ProgramState == NORMAL_S)
			{
				DispState = NORMAL_DISP_S;
				UpdateDisplay();
			}
			else
				ICON_S1TOS8_MEM |= (ICON_WARNING | ICON_FLOW | ICON_TIME);
		}
		Buzzer_Meter_Alarm();		
	}
#else
	if(!St1.bit.UnusedGasLeak)
	{
		St1.bit.UnusedGasLeak =1;
		ComWaitSig.bit.Ready_EMC	= 1;
		if(!ComBlockEventFlag.bit.Error_State)
		{
			ComBlockEventFlag.bit.Error_State	= 1;			// 외부 경고 상태 이다.
			LcdAlarmStatus = UNUSED_LEAK_ALARM;
			if(ProgramState == NORMAL_S)
			{
				DispState = NORMAL_DISP_S;
				UpdateDisplay();
			}
			else
				ICON_S1TOS8_MEM |= (ICON_WARNING | ICON_LEAK);
		}
		Buzzer_Meter_Alarm();
	}
#endif
}
#endif

#ifdef FEATURE_REVERSE_FLOW_REPORT
void Reverse_Flow_Alram(void)
{
	if(!St1.bit.ReverseFlow)
	{
		St1.bit.ReverseFlow = 1;										// 역방향..
		ComWaitSig.bit.Ready_EMC = 1;
		if(!ComBlockEventFlag.bit.Error_State)
		{	
			ComBlockEventFlag.bit.Error_State = 1;                // Reverese는 LcdAlarmStatus에서 관리하지 않는다..
			if(ProgramState == NORMAL_S)
			{
				DispState = NORMAL_DISP_S;
				UpdateDisplay();
			}
			else
				ICON_S1TOS8_MEM |= (ICON_WARNING | ICON_FLOW);
		}
		//Buzzer_Meter_Alarm();
	}
}
#endif
void Leak_Alarm_DuringUnuse(void)
{
	//“F” + 경고 + 누설
#ifdef FEATURE_SUPPORT_LC_SENSOR	
	LcSensorFlag.UnusedTestForLCSensor = 0;	
#endif
	if(!St1.bit.UnusedGasLeak)
	{
		St1.bit.UnusedGasLeak = 1;										// 미사용 중 누설 
		ComWaitSig.bit.Ready_EMC = 1;
		if(!ComBlockEventFlag.bit.Error_State)
		{
			Com1.bit.UnusedGasLeak_CH = 1;	//임시 변수..
			ComBlockEventFlag.bit.Error_State = 1;                // 외부 경고 상태 이다.
			LcdAlarmStatus = UNUSED_LEAK_ALARM;
			if(ProgramState == NORMAL_S)
			{
				DispState = NORMAL_DISP_S;
				UpdateDisplay();
			}
			else
				ICON_S1TOS8_MEM |= (ICON_WARNING | ICON_LEAK);
		}
		Buzzer_Meter_Alarm();
		ComBlockEventFlag.bit.Unused_test = 0;	//검침원 모드 해제..
	}
}

#ifdef FEATURE_USING_LEAK_DETECT
 void Leak_Alarm_DuringUse(void)
{
	//“n” + 경고 + 누설 ,유속 20L/h 이하로 24L 이전 표시, 연속경고
	if(!St2.bit.UsedGasLeak)
	{	
		//Com2.bit.UsedLeakMeasureTimer = 0;				// 사용중 미소 누출 경과 시간은 멈추지 않는다..
		St2.bit.UsedGasLeak = 1;										// 사용 중 누설 
		ComWaitSig.bit.Ready_EMC = 1;
		if(!ComBlockEventFlag.bit.Error_State)
		{	
			ComBlockEventFlag.bit.Error_State = 1;              // 외부 경고 상태 이다.     
			LcdAlarmStatus = USING_LEAK_ALARM;
			if(ProgramState == NORMAL_S)
			{
				DispState = NORMAL_DISP_S;
				UpdateDisplay();
			}
			else
				ICON_S1TOS8_MEM |= (ICON_WARNING | ICON_LEAK);
		}
		Buzzer_Meter_Alarm();
	} 
}
#endif

void Q3_1_1_over_alram(void)
{
	//LCD 에 “경고+유량”표시를 하며 긴급데이터를 서버에 올리고 LED 와 부저를 연속 경고
	if(!St1.bit.OverFlow)
	{	
		St1.bit.OverFlow	= 1;										 // leak Q3*1.1 
		ComWaitSig.bit.Ready_EMC = 1;
		if(!ComBlockEventFlag.bit.Error_State)
		{	
			ComBlockEventFlag.bit.Error_State = 1;               // 외부 경고 상태 이다.	
			LcdAlarmStatus = OVER_FLOW_ALARM;
			if(ProgramState == NORMAL_S)
			{
				DispState = NORMAL_DISP_S;
				UpdateDisplay();
			}
			else
				ICON_S1TOS8_MEM |= (ICON_WARNING | ICON_FLOW);
		}
		Buzzer_Meter_Alarm();
		OverQ3InstantFlowSpeed = InstantFlowSpeedLiterPerHour; // 대유량 경고 발생 시점의 순간 유량..
	}
}

 void MeterTypeParameterInit(void)
 {
 	uint16_t OverFlow_Speed_Default;
	uint16_t Leak_Speed_Default;
	if(Meter_Type_Arr[2] == GAS_METER_TYPE_G16)
	{	
		OverFlow_Speed_Default = G16_Q33_LETER_PER_HOUR;
		Leak_Speed_Default = G16_Q1_LETER_PER_HOUR;
	}
	else if(Meter_Type_Arr[2] == GAS_METER_TYPE_G40 )
	{
		OverFlow_Speed_Default = G40_Q33_LETER_PER_HOUR;
		Leak_Speed_Default = G40_Q1_LETER_PER_HOUR;
	}
	else
	{
		OverFlow_Speed_Default = G25_Q33_LETER_PER_HOUR;
		Leak_Speed_Default = G25_Q1_LETER_PER_HOUR;
	}

	if(*(uint16_t*)OVERQ3_ALARM_FLOW_SPEED_LITERPERHOUR_INFO == 0xFFFF)
		OverQ3_Alarm_Flow_Speed_LiterPerHour = OverFlow_Speed_Default;
	else
		OverQ3_Alarm_Flow_Speed_LiterPerHour = *(uint16_t*)OVERQ3_ALARM_FLOW_SPEED_LITERPERHOUR_INFO;

	if(*(uint16_t*)OVERQ3_ALARM_FLOW_ROTATE_CNT_INFO == 0xFFFF)
	{
//		OverQ3_Alarm_Flow_Rotate_Cnt = Q33_ALARM_FLOW_AMOUNT_LETER * CalGearTblDenominator[CalGearIndex] /  CalGearTblNumerator[CalGearIndex];
		OverQ3_Alarm_Flow_Rotate_Cnt = Q33_ALARM_ROTATION_COUNTER;
	}
	else
		OverQ3_Alarm_Flow_Rotate_Cnt = *(uint16_t*)OVERQ3_ALARM_FLOW_ROTATE_CNT_INFO;

	if(*(uint16_t*)LEAK_ALARM_SPEED_LITERPERHOUR_INFO == 0xFFFF)
		Leak_Alarm_Speed_LiterPerHour = Leak_Speed_Default;
	else
		Leak_Alarm_Speed_LiterPerHour = *(uint16_t*)LEAK_ALARM_SPEED_LITERPERHOUR_INFO;
	
#ifdef CUSTOMER_G_TECH		
	if(*(uint8_t*)LEAK_ALARM_ACCUMULATED_LITER_INFO == 0xFF)
		Leak_Alarm_Accumulated_Liter = LEAK_ALARM_FLOW_AMOUNT_LETER;
	else
		Leak_Alarm_Accumulated_Liter = *(uint8_t*)LEAK_ALARM_ACCUMULATED_LITER_INFO;

	Leak_Alarm_Rotate_Cnt = Leak_Alarm_Accumulated_Liter * CalGearTblDenominator[CalGearIndex] /CalGearTblNumerator[CalGearIndex];

	if(*(uint8_t*)UNUSED_LEAK_REVERT_HOUR_TIME_INFO == 0xFF)
		UnusedLeakRevertHour = UNUSED_LEAK_REVERT_TIME_HOUR;
	else
		UnusedLeakRevertHour = *(uint8_t*)UNUSED_LEAK_REVERT_HOUR_TIME_INFO;
#elif(defined CUSTOMER_DAE_SUNG || defined CUSTOMER_DAE_HAN)
	if(*(uint16_t*)LEAK_ALARM_ROTATE_CNT_INFO == 0xFFFF)
		Leak_Alarm_Rotate_Cnt = LEAK_ALARM_ROTATION_COUNTER;
		//Leak_Alarm_Rotate_Cnt = LEAK_ALARM_FLOW_AMOUNT_LETER * CalGearTblDenominator[CalGearIndex] /CalGearTblNumerator[CalGearIndex];
	else
		Leak_Alarm_Rotate_Cnt = *(uint16_t*)LEAK_ALARM_ROTATE_CNT_INFO;
#endif	

#ifdef FEATURE_USING_LEAK_TIME_DETECT
	if(*(uint8_t*)LEAK_FLOW_MEASURE_TIMELIMIT_INFO == 0xFF)
		LeakFlowMeasureTimeLimit = LEAK_FLOW_MEASURE_TIME_HOUR;
	else
		LeakFlowMeasureTimeLimit = *(uint8_t*)LEAK_FLOW_MEASURE_TIMELIMIT_INFO;
#endif
}


void Meter_Variable_Init(void)
{
//	PluseGapTimeOverFlowCnt = 0;
	if(*(uint8_t*)METER_JONG_INFO == 0xFF)  
		Meter_Jong = NUCHUL;
	else 
		Meter_Jong = *(uint8_t*)METER_JONG_INFO;  

	if(*(uint8_t*)METER_TYPE_INFO == 0xFF)  
		memcpy(Meter_Type_Arr, GAS_METER_TYPE_DEFAULT,3);
	else 
		memcpy(Meter_Type_Arr, (uint8_t*)METER_TYPE_INFO, 3);
		

#if 0  //Fixed CC
	if(CalGearTblNumerator_Fram != 0xFFFF)
		CalGearTblNumerator[0] = CalGearTblNumerator_Fram;
#endif		
	if(CalGearIndex_Fram == 0xFF)
		CalGearIndex = CAL_GEAR_DEFAULT_NUM;
	else
		CalGearIndex = CalGearIndex_Fram;

	CalGearAccumTableGenerator();

	MeterTypeParameterInit();  // CalgearIndex 설정 이후에 호출해야 함..

	// communiaction basic interval
	if(*(uint16_t*)COM_INTTERVAL_INFO == 0xFFFF)  
		Com_inertval_MIN = DEFAULT_COM_INTERVAL;  
	else 
		Com_inertval_MIN = *(uint16_t*)COM_INTTERVAL_INFO;

	if(*(uint16_t*)READ_INTTERVAL_INFO == 0xFFFF)  
		Save_Interval_MIN = DEFAULT_SAVE_INTERVAL; 
	else 
		Save_Interval_MIN = *(uint16_t*)(READ_INTTERVAL_INFO);

	if(*(uint8_t*)RETRY_COUNTER_FRAM == 0xFF)  
		Max_Data_Retry_Count = DEFAULT_RETRY_NUM;
	else 
		Max_Data_Retry_Count = *(uint8_t*)RETRY_COUNTER_FRAM;

#ifdef FEATURE_PRESSURE_SENSOR
	if(*(uint16_t*)PRESS_INTTERVAL_INFO == 0xFFFF)  
		Pressure_inteval_MIN = DEFAULT_PRESS_INTERVAL;
	else 
		Pressure_inteval_MIN = *(uint16_t*)PRESS_INTTERVAL_INFO;  
#endif
#ifdef MULTI_FUNCTION_GAS_METER 
	Multi_Function_Meter_Init();
#endif
}

void Pulse_Process(void)
{
	uint32_t PulseTimeDiff;
	uint32_t temp32;
	Stflag.bit.Inc_Pulse_Counter = 0;

// Pulse Out
	if(Dec_Counter_L_Backup != Dec_Counter_L)
	{
#ifdef FEATURE_PULSE_OUT_SUPPORT
		if(!(Dec_Counter_L & 0x0F))
		{	
			if(!FastEvent.all)
			{
				TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
				TA0CCTL2 = CCIE;
			}
	        FastEvent.bit.PulseOutSig = 1;
			SET_PULSE_OUT;
		}
#endif
#ifdef FEATURE_METER_VALUE_REAL_TIME_SAVE		
		Dec_Counter_L_Backup =Dec_Counter_L;
		Dec_Counter_L_Fram = Dec_Counter_L;
		if(Dec_Counter_H_Backup != Dec_Counter_H)
		{
			Dec_Counter_H_Backup =Dec_Counter_H;
			Dec_Counter_H_Fram = Dec_Counter_H;
		}
#endif
	}

//Flow Icon Animation
	if(DispState == NORMAL_DISP_S && !ComBlockEventFlag.bit.Error_State && !Com.bit.Module_Init_Timer ) // DS DH는 정상 모드와 에러가 없는 경우에만..
		FlowLcdRotate();

// 유량 표시 체크 
	if (DispState == FLOW_ACCUMULATED_LITER_DISP_S )
	{
		if(!Com2.bit.SettingDataModified)	//수정하기 시작하면.. Flow Data는 업데이트 하지 않느다..
		{	
			MeterValueDisplayLCD();
			if (FastEvent.bit.BlinkSubDigit && !Com2.bit.SubLcdBlinkStatus)
				UpdateSubLcdMemDataRangeExceptBlinkPos(DI2_MEM_DIG, DI7_MEM_DIG, !Com2.bit.SubLcdOffset);
			else
				UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, !Com2.bit.SubLcdOffset);
			SaveBlinkLcdMemData();
		}
	}
	else if((DispState == NORMAL_DISP_S ))
	{
		if(UsedAlarmDispState) // 경고 및 테스트 모드의 상세 정보 표시 상태에서는 유량 값을 보여주지 않는다..
			DisplayUsedAlarmDisp(); //사용중 미소 누출 경고가 뜬 상태에서 유량이 흐르면 순간 유량 값을 보여주기 위해서..
		else if(!Com2.bit.OverFlowInstanceFlowSpeedDisp && !Com2.bit.UnusedLeakAlarmMeasuredTimeDisp) 
		{	
			if(Com3.bit.MeterValueDisplay || Com3.bit.Uart1_On)
			{
				MeterValueDisplayLCD();
				UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, !Com2.bit.SubLcdOffset);
			}
		}
	}

// 역방향일 경우 경고 	
	if(Com3.bit.ReverseFlowInd)
	{
		Com3.bit.ReverseFlowInd = 0;
#ifdef FEATURE_REVERSE_FLOW_REPORT
		if(++ReverseFlowCnt  >= REVERSE_FLOW_ALARM_GUARD_PULSE_CNT)
			Reverse_Flow_Alram();
#endif
		return;
	}
////////여기서 부터는 순방향 임.../////////////
	St1.bit.Unused72H = 0;
#ifdef FEATURE_72H_NOT_USE_ALARM_SUPPORT
	UnusedTimeMin = 0;
#endif
	ReverseFlowCnt = 0;
#ifdef FEATURE_REVERSE_FLOW_REPORT
	if(St1.bit.ReverseFlow)
	{	
		St1.bit.ReverseFlow = 0;		//역방향 maks는 clear 한다..
		UpdateDisplay();
	}
#endif
	PulseTimeDiff = PluseGapTimeSec;
	PulseTimeDiff <<= 12;
	PulseTimeDiff += PluseGapTime4096;
	PulseTimeDiff *= CalGearTblDenominator[CalGearIndex];

	temp32 = 3600;
	temp32 <<= 12;
	temp32 *= CalGearTblNumerator[CalGearIndex];
	InstantFlowSpeedLiterPerHour = temp32/PulseTimeDiff;

	if(OverQ3_Alarm_Flow_Speed_LiterPerHour) // 0 이상일때만 동작한다.. 0 은 기능 off
	{	
		if(InstantFlowSpeedLiterPerHour > OverQ3_Alarm_Flow_Speed_LiterPerHour)
		{
			OverQ3_Alarm_Flow_Cnt++;
			if(OverQ3_Alarm_Flow_Cnt >= OverQ3_Alarm_Flow_Rotate_Cnt)
				Q3_1_1_over_alram();
		}
		else
			OverQ3_Alarm_Flow_Cnt = 0;
	}
	
#ifdef FEATURE_USING_LEAK_DETECT
	if(Leak_Alarm_Speed_LiterPerHour) // 0 이상일때만 동작한다.. 0 은 기능 off ,
	{	
		if(InstantFlowSpeedLiterPerHour != 0)
		{
			if(InstantFlowSpeedLiterPerHour < Leak_Alarm_Speed_LiterPerHour)
			{	
				if(Leak_Speed_Detect_Cnt < LEAK_ALARM_GUARD_PULSE_CNT) //사용중 미소 누출 측정이 시작 되지 않았으면 
					Leak_Speed_Detect_Cnt++;
				else  //if(Leak_Speed_Detect_Cnt >= LEAK_ALARM_GUARD_PULSE_CNT)  //Guard Pulse 가 모이면..
				{	
					if(Leak_Alarm_Rotate_Cnt)
					{	
						LeakAlarmTimeSecDiffPerPulse = PluseGapTimeSec + (PluseGapTime4096>>12);
						Leak_Measured_NormalSpeed_SecCnt = 0;
						if(Leak_Measured_Rotate_Cnt != 0xFFFF) // 사용중 미소 누출은 경고가 발생 한 이후에도 지속적으로 누적 시간과 유량을 증가 시킨다..
							Leak_Measured_Rotate_Cnt++;
#if (defined CUSTOMER_DAE_SUNG || defined CUSTOMER_DAE_HAN)
						if(!Leak_Measured_Rotate_Cnt)
							Leak_Measured_Rotate_Cnt = LEAK_ALARM_GUARD_PULSE_CNT;
#endif
						if(Leak_Measured_Rotate_Cnt >= Leak_Alarm_Rotate_Cnt)
							Leak_Alarm_DuringUse();
					}
#ifdef FEATURE_USING_LEAK_TIME_DETECT								
					if(!Com2.bit.UsedLeakMeasureTimer)   //  stop 되었던 timer 를 start 한다...
						Com2.bit.UsedLeakMeasureTimer = 1;
#endif		
				}
			}
			else  // 순간 유량이 정상 유량인 경우.. 마지막 순간 유량으로 유량을 누적한다.. Timer 도 계속 간다..
			{
				if(Leak_Speed_Detect_Cnt < LEAK_ALARM_GUARD_PULSE_CNT) // Guard Pulse 가 모이지 않으면 초기화 한다..
					Leak_Speed_Detect_Cnt = 0;
				//Com2.bit.UsedLeakMeasureTimer = 0;   // timer 는 계속 가야 하므로 주석 처리한다..
				//누적 유량은 마지막 순간 유량과 시간을 곱해서 나온 리터를 Roate Cnt로 변환해서 더한다..
				//Timer 가 시작 되면 해당 시간 마다  Roate 값을 증가 시켜 준다... 
			}
		}
	}
#endif	

#ifdef CUSTOMER_G_TECH
	if (DispState == INSTANCE_FLOW_SPEED_MEASURED_DISP_S)	//실시간 순간 유량 표시..
		UpdateDisplay();
#endif

#ifdef FEATURE_INSTANT_FLOW_SPEED_LOG_ON_UART1
	if(Com2.bit.InstantFlowSpeedLogOn)
	{	
		uint8_t len = 0;
		uint16_t InstanceFlowPulseCntDec;
		T_data.Data.LongData.Buffer[len++] = 'I'; 
		T_data.Data.LongData.Buffer[len++] = ':';

		Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], InstantFlowSpeedLiterPerHour, 1);
		len += 4;
		T_data.Data.LongData.Buffer[len++]= ':';
		if(Leak_Speed_Detect_Cnt < LEAK_ALARM_GUARD_PULSE_CNT)
			InstanceFlowPulseCntDec = Leak_Speed_Detect_Cnt;
		else
		{
			InstanceFlowPulseCntDec = Hex2Bcd16(Leak_Measured_Rotate_Cnt);
			T_data.Data.LongData.Buffer[len++]= ((InstanceFlowPulseCntDec >>8)&0x0F) + '0';
			T_data.Data.LongData.Buffer[len++]= ((InstanceFlowPulseCntDec >>4)&0x0F) + '0';
		}
		T_data.Data.LongData.Buffer[len++]= (InstanceFlowPulseCntDec &0x0F) + '0';
		T_data.Data.LongData.Buffer[len++]= '\n';
		SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
	}
#endif	
}


#ifdef MULTI_FUNCTION_GAS_METER 
/*
가스 미터 설치 후 최초 사용시 해당되는 안전 진단 기능으로서, 밸브 개방을 기점으로 약 2분 동안 
가스의 흐름을 감지하고, 흐름이 확인되면 즉시 가스 밸브 차단-단, 가스레인지나 보일러 가동은 없어야 함
해제 누설 경보시 차단, 연속경고,
*/
void Multi_Function_Meter_Init(void)
{
	if(*(uint16_t *)(SUMFLOWCUT) == 0xFFFF)  
	{
		switch(Meter_Type_Arr[2])
		{
			case GAS_METER_TYPE_G16 : 
				SumCutVal_L_dec = G16_GAS_SUM_CUT_VAL;
				break;
			case GAS_METER_TYPE_G25 : 
				SumCutVal_L_dec = G25_GAS_SUM_CUT_VAL;
				break;
			case GAS_METER_TYPE_G40 : 
				SumCutVal_L_dec = G40_GAS_SUM_CUT_VAL;
				break;            
		}    
	}
	else 
		SumCutVal_L_dec = *(uint16_t *)(SUMFLOWCUT);

	SumCutVal_hex = (SumCutVal_L_dec & 0xF000) * 1000; 
	SumCutVal_hex += (SumCutVal_L_dec & 0x0F00) * 100; 
	SumCutVal_hex += (SumCutVal_L_dec & 0x00F0) * 10; 
	SumCutVal_hex += (SumCutVal_L_dec & 0x000F) * 1; 

	if(*(uint16_t *)(INCFLOWCUT) == 0xFFFF)  
	{
		switch(Meter_Type_Arr[2])
		{
			case GAS_METER_TYPE_G16 : 
				IncCutVal_L_dec = G16_GAS_INC_CUT_VAL;
				break;
			case GAS_METER_TYPE_G25 : 
				IncCutVal_L_dec = G25_GAS_INC_CUT_VAL;
				break;
			case GAS_METER_TYPE_G40 : 
				IncCutVal_L_dec = G40_GAS_INC_CUT_VAL;
	 		break;            
		}    
	}
	else 
		SumCutVal_L_dec = *(uint16_t *)(INCFLOWCUT);

	IncCutVal_hex = (IncCutVal_L_dec & 0xF000) * 1000; 
	IncCutVal_hex += (IncCutVal_L_dec & 0x0F00) * 100; 
	IncCutVal_hex += (IncCutVal_L_dec & 0x00F0) * 10; 
	IncCutVal_hex += (IncCutVal_L_dec & 0x000F) * 1;

	if(*(uint16_t *)(INCPRESSCUT) == 0xFFFF)  
	{
		switch(Meter_Type_Arr[2])
		{
			case GAS_METER_TYPE_G16 : 
				IncPressCutVal_L_dec = G16_GAS_INC_PRESS_CUT_VAL;
				break;
			case GAS_METER_TYPE_G25 : 
				IncPressCutVal_L_dec = G25_GAS_INC_PRESS_CUT_VAL;
				break;
			case GAS_METER_TYPE_G40 : 
				IncPressCutVal_L_dec = G40_GAS_INC_PRESS_CUT_VAL;
				break;            
		}    
	}
	else 
		IncPressCutVal_L_dec = *(uint16_t *)(INCPRESSCUT);

	IncPressCutVal_hex = (IncPressCutVal_L_dec & 0xF000) * 1000; 
	IncPressCutVal_hex += (IncPressCutVal_L_dec & 0x0F00) * 100; 
	IncPressCutVal_hex += (IncPressCutVal_L_dec & 0x00F0) * 10; 
	IncPressCutVal_hex += (IncPressCutVal_L_dec & 0x000F) * 1;

	if(*(uint16_t *)(DECPRESSCUT) == 0xFFFF)  
	{
		switch(Meter_Type_Arr[2])
		{
 		case GAS_METER_TYPE_G16 : 
				DecPressCutVal_L_dec = G16_GAS_DEC_PRESS_CUT_VAL;
				break;
			case GAS_METER_TYPE_G25 : 
				DecPressCutVal_L_dec = G25_GAS_DEC_PRESS_CUT_VAL;
				break;
			case GAS_METER_TYPE_G40 : 
				DecPressCutVal_L_dec = G40_GAS_DEC_PRESS_CUT_VAL;
				break;            
		}    
	}
	else 
		IncPressCutVal_L_dec = *(uint16_t *)(DECPRESSCUT);

	IncPressCutVal_hex = (DecPressCutVal_L_dec & 0xF000) * 1000; 
	IncPressCutVal_hex += (DecPressCutVal_L_dec & 0x0F00) * 100; 
	IncPressCutVal_hex += (DecPressCutVal_L_dec & 0x00F0) * 10; 
	IncPressCutVal_hex += (DecPressCutVal_L_dec & 0x000F) * 1;  

	if(*(uint8_t *)(LEAKCUTONOFF) == 0xFF) 
		Leak_On_Off = 0;
	else  
		Leak_On_Off = *(uint8_t *)(LEAKCUTONOFF); 

	if(*(uint16_t *)(LEAKCUTAMOUNT) == 0xFFFF)  
	{
		switch(Meter_Type_Arr[2])
			{
			case GAS_METER_TYPE_G16 : 
				LeakAmount_dec = G16_GAS_LEAK_CUT_VAL;
				break;
			case GAS_METER_TYPE_G25 : 
				LeakAmount_dec = G25_GAS_LEAK_CUT_VAL;
				break;
			case GAS_METER_TYPE_G40 : 
				LeakAmount_dec = G40_GAS_LEAK_CUT_VAL;
				break;            
		}    
	}
	else 
		LeakAmount_dec = *(uint16_t *)(LEAKCUTAMOUNT);

	IncPressCutVal_hex += (LeakAmount_dec & 0x0F00) * 100; 
	IncPressCutVal_hex += (LeakAmount_dec & 0x00F0) * 10; 
	IncPressCutVal_hex += (LeakAmount_dec & 0x000F) * 1;  

	if(*(uint8_t *)(LEAKCUTDAY) == 0xFF) 
		LeakDay_dec = 24;
	else  
		Leak_On_Off = *(uint8_t *)(LEAKCUTDAY);  
}


void Muiti_StopFlow_Warrning(void)
{
	if(!ComBlockEventFlag.bit.Error_State)
	{
		DI1_MEM = ( DI1_MEM & ICON_SET ) | CHAR1_r;
		ICON_S1TOS8_MEM |= ICON_BLOCK + ICON_WARNING; //“r” + 차단 + 경고
	}
	ComBlockEventFlag.bit.Error_State = 1;      // 외부 경고 상태 이다.      
	Buzzer_Meter_Alarm(); 
	if(( Valve.bit.Old_Status == VALVE_OPEN)||( Valve.bit.Current_Status != VALVE_MOVING))
		Close_Valve();
}

void Muiti_ContinueTimeFlow_Warrning(void)
{
	if(!ComBlockEventFlag.bit.Error_State)
	{
		DI1_MEM = ( DI1_MEM & ICON_SET ) | CHAR1_7;
		ICON_S1TOS8_MEM |= (ICON_BLOCK + ICON_WARNING + ICON_TIME; //“7” + 차단 + 유량 + 시간
	}
	ComBlockEventFlag.bit.Error_State = 1;      // 외부 경고 상태 이다.  
	Buzzer_Meter_Alarm(); 
	if(( Valve.bit.Old_Status == VALVE_OPEN)||( Valve.bit.Current_Status != VALVE_MOVING))
		Close_Valve();
 }

#endif

#include "Cust_lgit_target.h"
#include <msp430.h>
#include "Key.h"
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Meter_Unit.h"
#include "Buzzer.h"
#include "Meter_function.h"
#include "Util.h"
#include "Lcd.h"
#include "Timer.h"
#include "InfoMemory.h"
#include "esiConfig.h"

void ReturnKeyProcess(void)
{
	Key.bit.ReturnLongConfirmed = 0;

	if(ComBlockEventFlag.bit.Error_State || St1.bit.Unused72H)    //DS_DH 외부 경고 상태 이다.
	{
		Com2.bit.OverFlowInstanceFlowSpeedDisp = 0; // 대유량 순간 유량 표시 여부  초기화..
		OverQ3_Alarm_Flow_Cnt = 0;
		
		UsedAlarmDispState = USED_ALARM_ONLY;
		Leak_Measured_Rotate_Cnt = 0;
		Com2.bit.UsedLeakMeasureTimer = 0;  // Timer Stop..
		Leak_Speed_Detect_Cnt = 0;  //사용중 미소누출 에러 해제 시 초기화 한다..
		ReverseFlowCnt = 0;

#ifdef FEATURE_USING_LEAK_TIME_DETECT
		UsedLeakLimitTimerCnt = 0;
#endif
#ifdef FEATURE_72H_NOT_USE_ALARM_SUPPORT
		UnusedTimeMin = 0;
#endif
#ifdef FEATURE_720H_USE_ALARM_SUPPORT
		ContinueUsingTimeMin = 0;
#endif
		ComBlockEventFlag.bit.Error_State = 0;
		LcdAlarmStatus = NO_ALARM;
		St1.all = 0;
		St2.all = 0;
		St3.all = 0;
		Com1.bit.UnusedGasLeak_CH = 0;		//임시 변수...

		DispStateTblIdx = 0;		// 정보 보기 모드 index 값도 여기서 초기화 해야 정상 모드에서 정보보기가 처음부터 나온다..

		InstantFlowSpeedLiterPerHour = 0;  //순간 유량 값도 0으로 초기화 
		Buzzer_Stop();

#ifdef FEATURE_INJUSTICE_USE_CHECK
		if(READ_MAGNET_CHK)//부정 사용은 자석을 없애는 경우에만 해지된다..
			Com.bit.InJusticeInd = 1;
#endif
		if(!ADC_Status)
			ADC_Status = ADC_INIT; //Battery 상태를 재 업데이트 한다... Low 배터리상태면 다시 알려주기 위해서..
		
#ifdef FEATURE_VALVE_CONTROL_SUPPORT 
		Open_Valve();
#endif
	}
	else 
	{
		if(ComBlockEventFlag.bit.Unused_test)
		{
			ComBlockEventFlag.bit.Unused_test = 0;
#ifdef FEATURE_VALVE_CONTROL_SUPPORT 
			Open_Valve();
#endif
		}
		else 
		{
			ComBlockEventFlag.bit.Unused_test = 1;
#ifdef FEATURE_SUPPORT_REED_SWITCH						
			PrevPulseStateForUnusedTest = CurPulseState;
#endif
			Com2.bit.UnusedLeakAlarmMeasuredTimeDisp = 0;
#ifdef FEATURE_UNUSED_LEAK_TEST_TIMEOUT
			UnusedLeakTestTimerCnt = 0;
#endif
#ifdef FEATURE_VALVE_CONTROL_SUPPORT 
			Close_Valve();
#endif
		}
	}
	UpdateDisplay();
}

#ifdef FEATURE_PRO_DIG_INC_KEY_SUPPORT		
void SaveUpdateSettingData(void)
{
	Com2.bit.SettingDataModified = 0;
	switch(ProgramState)
	{
		case FLOW_ACCUMULATED_LITER_SET_S:
			UpdateMeterValueFromSubLcdData();
			Dec_Counter_H_Fram = Dec_Counter_H;
			Dec_Counter_L_Fram = Dec_Counter_L;
#ifdef FEATURE_SUPPORT_REED_SWITCH
			InitialForwardStateCnt();
#endif
#ifdef FEATURE_SUPPORT_LC_SENSOR
			LCInitialForwardStateCnt();
#endif
			GearRotationNum = GEAR_ROTATE_INITIAL_NUM;
			break;

		case CAL_GEAR_SEL_S:
			CalGearIndex_Fram = CalGearIndex;
			CalGearAccumTableGenerator();
			break;

		case OVER_FLOW_ALARM_ROTATE_COUNTER_SET_S:
			OverQ3_Alarm_Flow_Rotate_Cnt = GetFlowSettingDataFromLcd(DI4_MEM_DIG, DI7_MEM_DIG);
			*(uint16_t*)OVERQ3_ALARM_FLOW_ROTATE_CNT_INFO = OverQ3_Alarm_Flow_Rotate_Cnt;
			break;
		
		case OVER_FLOW_ALARM_SPEED_SET_S:
			OverQ3_Alarm_Flow_Speed_LiterPerHour = GetFlowSettingDataFromLcd(DI4_MEM_DIG, DI7_MEM_DIG);
			*(uint16_t*)OVERQ3_ALARM_FLOW_SPEED_LITERPERHOUR_INFO = OverQ3_Alarm_Flow_Speed_LiterPerHour;
			break;

		case LEAK_ALARM_FLOW_SPEED_SET_S:
			Leak_Alarm_Speed_LiterPerHour = GetFlowSettingDataFromLcd(DI4_MEM_DIG, DI7_MEM_DIG);
			*(uint16_t*)LEAK_ALARM_SPEED_LITERPERHOUR_INFO = Leak_Alarm_Speed_LiterPerHour;
			break;

		case LEAK_ALARM_ROTATE_COUNTER_SET_S:
			Leak_Alarm_Rotate_Cnt = GetFlowSettingDataFromLcd(DI4_MEM_DIG, DI7_MEM_DIG);
			*(uint16_t*)LEAK_ALARM_ROTATE_CNT_INFO = Leak_Alarm_Rotate_Cnt;
			break;
	}
}
#endif


void Key_Process(void)
{
#ifdef FEATURE_AUTO_NORMAL_MODE_REVERT
	NormalDispTimerCnt = WAIT_TIME_RETRUN_MORMAL_DISP;
#endif

	if(Key.bit.ReturnLongConfirmed) 
		ReturnKeyProcess();
#ifdef FEATURE_PRO_DIG_INC_KEY_SUPPORT		
	else if(Key.bit.ProKeyPressConfirmed)
	{
		Key.bit.ProKeyPressConfirmed = 0;
		if(!((ProgramState == NORMAL_S) && (ComBlockEventFlag.bit.Error_State ||ComBlockEventFlag.bit.Unused_test )))	// Normal Mode에서 Error State || Unused Test 일때는 Pro, Inc 를 무시한다..
		{
			if(Com2.bit.SettingDataModified)// ProgramSate가 변경되기 전에 저장한다..
				SaveUpdateSettingData();
			ProgramState += 2;
			if(ProgramState == MAX_ENUM_PROG)
			{
				ProgramState = NORMAL_S;
				DispStateTblIdx = 0;
			}
			DispState = (Display_State_Type)ProgramState;
		
			if(ProgramState != NORMAL_S)
				SetBlinkDisplayOnOff(LCD_BLINK_ON);
			else
				SetBlinkDisplayOnOff(LCD_BLINK_OFF);

			UpdateDisplay();
		}
	}
	else if(Key.bit.DigKeyPressConfirmed)
	{
		Key.bit.DigKeyPressConfirmed = 0;
		switch(ProgramState)
		{
			case NORMAL_S:
				if(!(ComBlockEventFlag.bit.Error_State ||ComBlockEventFlag.bit.Unused_test ))	// Error State일때는 Pro, dig, Inc 를 무시한다..
				{	
					if(++DispStateTblIdx == DISP_STATE_MAX)
						DispStateTblIdx = 0;
					DispState = DispStateTbl[DispStateTblIdx];
					UpdateDisplay();
				}
				else if(St1.bit.OverFlow)
				{	
					Com2.bit.OverFlowInstanceFlowSpeedDisp ^= 1;
					SubLcdNumSegmentClearRange(DI2_MEM_DIG, DI7_MEM_DIG);
					if(Com2.bit.OverFlowInstanceFlowSpeedDisp)
					{
						DisplayFlowSpeed(OverQ3InstantFlowSpeed);
						UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_SHOW);
					}
					else
						DisplayMeterValueWhenErrorState();
				}
				else if(St2.bit.UsedGasLeak)
				{
					if(++UsedAlarmDispState == USED_ALARM_MAX)
						UsedAlarmDispState = USED_ALARM_ONLY;
					DisplayUsedAlarmDisp();
				}
				else if(ComBlockEventFlag.bit.Unused_test || St1.bit.UnusedGasLeak)
				{
					Com2.bit.UnusedLeakAlarmMeasuredTimeDisp ^= 1;
					DisplayUnusedTestModeDisp();
				}
				break;
			case FLOW_ACCUMULATED_LITER_SET_S:
				*pSubLcdMemArr[SubDigitPos++] |= BlinkLcdMemData;  // Blink 할 때 off 상태에서 dig 을 옮기면, LCD가 off된다. 저장된 LCD Memdata로 덮어 써주고 나서 자리수를 이동한다..
				if(!Com2.bit.SubLcdOffset)
				{	
					if(SubDigitPos == SUB_DIG_MAX)
						SubDigitPos = DI7_MEM_DIG;
				}
				else
				{	
					if(SubDigitPos == DI5_MEM_DIG)
						SubDigitPos = DI7_MEM_DIG;
				}
				BlinkLcdMemData = *pSubLcdMemArr[SubDigitPos] & CHAR_8;
				*pSubLcdMemArr[SubDigitPos] &= ~CHAR_8;
				Com2.bit.SubLcdBlinkStatus = 0;
				Com2.bit.SubLcdBlinkStatusOneFrameHold = 1;
				break;

			case OVER_FLOW_ALARM_SPEED_SET_S:
			case OVER_FLOW_ALARM_ROTATE_COUNTER_SET_S:
			case LEAK_ALARM_FLOW_SPEED_SET_S:				
			case LEAK_ALARM_ROTATE_COUNTER_SET_S:
				*pSubLcdMemArr[SubDigitPos++] |= BlinkLcdMemData;
				if(SubDigitPos == DI3_MEM_DIG)
					SubDigitPos = DI7_MEM_DIG;
				BlinkLcdMemData = *pSubLcdMemArr[SubDigitPos] & CHAR_8;
				*pSubLcdMemArr[SubDigitPos] &= ~CHAR_8;
				Com2.bit.SubLcdBlinkStatus = 0;				
				Com2.bit.SubLcdBlinkStatusOneFrameHold = 1;
				break;

			default:
				break;
		}
	}
	else if(Key.bit.IncKeyPressConfirmed)
	{
		Key.bit.IncKeyPressConfirmed = 0;
		switch(ProgramState)
		{
			case FLOW_ACCUMULATED_LITER_SET_S:
				if(++SubLcdData[SubDigitPos] >= 10)
					SubLcdData[SubDigitPos] = SUB_LCD_NUM_0;
				UpdatePartialSubLcdMemData(!Com2.bit.SubLcdOffset);
				Com2.bit.SettingDataModified = 1;
				Com2.bit.SubLcdBlinkStatus = 1;
				Com2.bit.SubLcdBlinkStatusOneFrameHold = 1;
				break;

			case CAL_GEAR_SEL_S:
				if(++CalGearIndex == GEAR_TYPE_MAX_NUM)
					CalGearIndex = 0;
				UpdateDisplay();
				Com2.bit.SettingDataModified = 1;
				Com2.bit.SubLcdBlinkStatus = 1;
				Com2.bit.SubLcdBlinkStatusOneFrameHold = 1;				
				break;

			case OVER_FLOW_ALARM_SPEED_SET_S:
			case LEAK_ALARM_FLOW_SPEED_SET_S:				
				if(++SubLcdData[SubDigitPos] >= 10)
					SubLcdData[SubDigitPos] = SUB_LCD_NUM_0;
				UpdatePartialSubLcdMemData(LCD_DOT_SHOW);
				Com2.bit.SettingDataModified = 1;
				Com2.bit.SubLcdBlinkStatus = 1;				
				Com2.bit.SubLcdBlinkStatusOneFrameHold = 1;				
				break;
				
			case OVER_FLOW_ALARM_ROTATE_COUNTER_SET_S:
			case LEAK_ALARM_ROTATE_COUNTER_SET_S:
				if(++SubLcdData[SubDigitPos] >= 10)
					SubLcdData[SubDigitPos] = SUB_LCD_NUM_0;
				UpdatePartialSubLcdMemData(LCD_DOT_HIDE);
				Com2.bit.SettingDataModified = 1;
				Com2.bit.SubLcdBlinkStatus = 1;								
				Com2.bit.SubLcdBlinkStatusOneFrameHold = 1;				
				break;

			default:
				break;
		}
	}
#endif	
	else if(Key.bit.DigiShiftKeyConfirmed)
	{
		Key.bit.DigiShiftKeyConfirmed = 0;
		if(DispState == FLOW_ACCUMULATED_LITER_DISP_S)
		{	
			UpdateMeterValueFromSubLcdData();
			Com2.bit.SubLcdOffset ^= 1;
			if(Com2.bit.SubLcdOffset)
				DI1_MEM = ( DI1_MEM & ICON_SET ) | CHAR1_H; 			
			else
				DI1_MEM = ( DI1_MEM & ICON_SET ) | CHAR1_L; 
			
			SubDigitPos = DI7_MEM_DIG;
			MeterValueDisplayLCD();
			UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, !Com2.bit.SubLcdOffset);
			SaveBlinkLcdMemData();
			Com2.bit.SubLcdBlinkStatus = 1;						
			Com2.bit.SubLcdBlinkStatusOneFrameHold = 1;
		}
		else if(DispState == SAVE_COM_PERIOD_DISP_S)
		{
			Com2.bit.SubLcdOffset ^= 1;
			if(Com2.bit.SubLcdOffset)
			{	
				DI1_MEM =  (CHAR1_c | ICON_SET);
				DisplaySaveComPeriod(Save_Interval_MIN_Counter, Com_inertval_MIN_Counter);
			}
			else
			{
				DI1_MEM =  (CHAR1_t | ICON_SET);
				DisplaySaveComPeriod(Save_Interval_MIN, Com_inertval_MIN);
			}
			UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, 1);
		}
	}
}


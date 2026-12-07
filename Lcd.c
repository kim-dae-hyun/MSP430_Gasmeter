#include "Cust_lgit_target.h"
#include <msp430.h>
#include "Valiable.h"
#include "MSP_PIN_Con.h"
#include "Lcd.h"
#include "Buzzer.h"
#include "Util.h"
#include "Meter_function.h"
#include "Timer.h"
#ifdef FEATURE_SUPPORT_LC_SENSOR
#include "esiConfig.h"
#include "esiCalibration.h"
#endif


const uint8_t LCD_Tab[]=
{
	CHAR_0,// SUB_LCD_NUM_0
	CHAR_1,// SUB_LCD_NUM_1
	CHAR_2,// SUB_LCD_NUM_2
	CHAR_3,// SUB_LCD_NUM_3
	CHAR_4,// SUB_LCD_NUM_4
	CHAR_5,// SUB_LCD_NUM_5
	CHAR_6,// SUB_LCD_NUM_6
	CHAR_7,// SUB_LCD_NUM_7
	CHAR_8,// SUB_LCD_NUM_8
	CHAR_9,// SUB_LCD_NUM_9
	CHAR_A,// SUB_LCD_ALPHA_A
	CHAR_b,// SUB_LCD_ALPHA_b
	CHAR_c,// SUB_LCD_ALPHA_c
	CHAR_C,// SUB_LCD_ALPHA_c	
	CHAR_d,// SUB_LCD_ALPHA_d
	CHAR_E,// SUB_LCD_ALPHA_E
	CHAR_F,// SUB_LCD_ALPHA_F
	CHAR_H,// SUB_LCD_ALPHA_H
	CHAR_h,// SUB_LCD_ALPHA_h
	CHAR_L,// SUB_LCD_ALPHA_L
	CHAR_n,// SUB_LCD_ALPHA_n
	CHAR_P,// SUB_LCD_ALPHA_P
	CHAR_r,// SUB_LCD_ALPHA_r
	CHAR_t,// SUB_LCD_ALPHA_t
	CHAR_U,// SUB_LCD_ALPHA_U
	CHAR_EQ,// SUB_LCD_ALPHA_EQ
	CHAR_MINUS,// SUB_LCD_MINUS 
	CHAR_NULL //SUB_LCD_NULL 
};

volatile unsigned char * pSubLcdMemArr[SUB_DIG_MAX] =
{
	&DI7_MEM, 
	&DI6_MEM, 
	&DI5_MEM, 
	&DI4_MEM, 
	&DI3_MEM, 
	&DI2_MEM,
};


  
const uint8_t FlowLcdMaskArr[]=
{
	ICON_F1,
	ICON_F2,
	ICON_F3,
	ICON_F4,
	ICON_F5,
	ICON_F6
};

const uint8_t LCD_Tab_Main[]=
{
	CHAR1_0, // MAIN_LCD_NUM_0
	CHAR1_1, // MAIN_LCD_NUM_1
	CHAR1_2, // MAIN_LCD_NUM_2
	CHAR1_3, // MAIN_LCD_NUM_3
	CHAR1_4, // MAIN_LCD_NUM_4
	CHAR1_5, // MAIN_LCD_NUM_5
	CHAR1_6, // MAIN_LCD_NUM_6
	CHAR1_7, // MAIN_LCD_NUM_7
	CHAR1_8, // MAIN_LCD_NUM_8
	CHAR1_9 // MAIN_LCD_NUM_9
};

Display_State_Type DispStateTbl[DISP_STATE_MAX]=
{
	NORMAL_DISP_S,
	CAL_GEAR_DISP_S,
	FLOW_ACCUMULATED_LITER_DISP_S,
	OVER_FLOW_ALARM_SPEED_DISP_S,
	OVER_FLOW_ALARM_ROTATE_COUNTER_DISP_S,
	LEAK_ALARM_FLOW_SPEED_DISP_S,
	LEAK_ALARM_ROTATE_COUNTER_DISP_S,
	SAVE_COM_PERIOD_DISP_S,
	RF_INFO_DISP_S,	
	FIRMWARE_DISP_S
};

void Lcd_init(void)
{
//----------------------------------------------------------------------------//  
// NOTE: Settings for LCDDIVx, LCDPREx, LCDSSEL, LCDLP and LCDMXx             //
//       should be changed only while LCDON = 0.                              //
//----------------------------------------------------------------------------// 
    // Turn off LCD module
    LCDCCTL0 &= ~LCDON;  
    // LCD_FREQ = ACLK/32/2 = 256,  LCD Mux 4, LCD segment On 
    LCDCCTL0 = LCDDIV__32 | LCD4MUX | LCDSON | LCDPRE__2;//| LCDPRE__2;
    //Charge pump generated internally at 2.96V,
    // VLCDx,  0010b to 1110b 
    // If VLCDREFx = 00 or 10: V(LCD) = 2.60 V + (VLCDx - 1) × 0.06 V; 
    // If VLCDREFx = 01 or 11: V(LCD) = 2.17 × V(REF) + (VLCDx - 1) × V(REF)0.05
    // external bias (V2-V4) generation
    // 
    //LCDCVCTL = LCDCPEN | VLCD_2_96 | LCDREXT; //| LCD2B;//| LCDEXTBIAS;
    //LCDCVCTL &= ~LCDCPEN;
    
    //LCDCVCTL = LCDREXT |LCDEXTBIAS| R03EXT;
    
    //LCDCVCTL = LCDCPEN | VLCD_2_9 | LCDEXTBIAS | LCDREXT;//| LCD2B;
    // Select LCD Segments

	LCDCPCTL0 = (LCDS2 | LCDS3 |LCDS4 | LCDS5 |LCDS6 | LCDS7 | LCDS8 |LCDS9 |LCDS10 | LCDS11 | LCDS12 | LCDS13 );
	LCDCPCTL1 = (LCDS24 | LCDS25 |LCDS26);
	LCDCPCTL2 = (LCDS32 | LCDS33);

    LCD_COMx_PIN_SEL;
    LCD_RX3_PIN_SEL;
      
    LCDCCPCTL = LCDCPCLKSYNC;               // Clock synchronization enabled

    LCDCMEMCTL = LCDCLRM;                   // Clear LCD memory

    LCDCCTL0 |= LCDON; //turn on LCD module
}

#define LCD_TEST_INTERVAL	300000
void Lcd_test(void)
{
	int8_t temp_num0;
	int8_t temp_num2;
	
	ICON_DOT_MEM = ICON_DOT_LOW;	
	for(temp_num0 = 9;  temp_num0 >=0; temp_num0--)
	{
		DI1_MEM = LCD_Tab_Main[temp_num0];
		for(temp_num2 = DI2_MEM_DIG; temp_num2 >= (int8_t)DI7_MEM_DIG; temp_num2--)
			*pSubLcdMemArr[temp_num2] = LCD_Tab[temp_num0];
		__delay_cycles(LCD_TEST_INTERVAL);		
	}
	ICON_S1TOS8_MEM = 0xFF;
	ICON_SET_MEM |= ICON_SET;
	ICON_RAD_MEM |= ICON_RAD;
	ICON_ANT_MEM |= ICON_ANT;
	__delay_cycles(LCD_TEST_INTERVAL);
}

void SubLcdNumSegmentClearRange(DIG_ENUM_TYPE StartDigit, DIG_ENUM_TYPE EndDigit)
{	
	int8_t temp;
	for(temp = StartDigit; temp >= (int8_t)EndDigit; temp--)
		SubLcdData[temp] = SUB_LCD_NULL;
}

void SaveBlinkLcdMemData(void)
{
#if (defined CUSTOMER_DAE_HAN || defined CUSTOMER_DAE_SUNG)
	if(DispState == NORMAL_DISP_S && ComBlockEventFlag.bit.Error_State)
		BlinkLcdMemData = DI1_MEM & CHAR1_8;
	else
#endif		
		BlinkLcdMemData = LCD_Tab[SubLcdData[SubDigitPos]];
	
	if(DispState == CAL_GEAR_DISP_S)
	{	
#ifdef CUSTOMER_DAE_SUNG	
		SubLcdMemDataDI6 = DI6_MEM & CHAR_8;
#elif defined CUSTOMER_DAE_HAN
		SubLcdMemDataDI4 = DI4_MEM & CHAR_8;
#elif defined CUSTOMER_G_TECH //Fixed CC
		SubLcdMemDataDI3 = DI3_MEM & CHAR_8;
		SubLcdMemDataDI4 = DI4_MEM & CHAR_8;
		SubLcdMemDataDI5 = DI5_MEM & CHAR_8;
#endif	
	}	
}

void UpdatePartialSubLcdMemData(uint8_t bDotShow)
{
	*pSubLcdMemArr[SubDigitPos] &= ~CHAR_8;
	if(SubLcdData[SubDigitPos] != SUB_LCD_NULL)
		*pSubLcdMemArr[SubDigitPos] |= LCD_Tab[SubLcdData[SubDigitPos]];

	if(bDotShow)
		ICON_DOT_MEM |= ICON_DOT;
	else
		ICON_DOT_MEM &= ~ICON_DOT;

	SaveBlinkLcdMemData();
}

void UpdateSubLcdMemDataRangeExceptBlinkPos(DIG_ENUM_TYPE StartDigit, DIG_ENUM_TYPE EndDigit, uint8_t bDotShow)
{
	int8_t temp;
	for(temp = StartDigit; temp >= (int8_t)EndDigit; temp--)
	{
		if(temp != SubDigitPos)
		{	
			*pSubLcdMemArr[temp] &= ~CHAR_8;
			*pSubLcdMemArr[temp] |= LCD_Tab[SubLcdData[temp]];
		}
	}
	if(bDotShow)
		ICON_DOT_MEM |= ICON_DOT;
	else
		ICON_DOT_MEM &= ~ICON_DOT;
}

void UpdateSubLcdMemDataRange(DIG_ENUM_TYPE StartDigit, DIG_ENUM_TYPE EndDigit, uint8_t bDotShow)
{
	int8_t temp;
	for(temp = StartDigit; temp >= (int8_t)EndDigit; temp--)
	{
		*pSubLcdMemArr[temp] &= ~CHAR_8;
		*pSubLcdMemArr[temp] |= LCD_Tab[SubLcdData[temp]];
	}
	if(bDotShow)
		ICON_DOT_MEM |= ICON_DOT;
	else
		ICON_DOT_MEM &= ~ICON_DOT;
}

void MeterValueDisplayLCD(void)
{
	if(!Com2.bit.SubLcdOffset)
	{	
		SubLcdData[DI7_MEM_DIG] = Dec_Counter_L & 0x0F;
		SubLcdData[DI6_MEM_DIG] = (Dec_Counter_L>>4) & 0x0F;
		SubLcdData[DI5_MEM_DIG] = (Dec_Counter_L>>8) & 0x0F;
		SubLcdData[DI4_MEM_DIG] = (Dec_Counter_L>>12) & 0x0F;
		SubLcdData[DI3_MEM_DIG] = Dec_Counter_H & 0x0F;
		SubLcdData[DI2_MEM_DIG] = (Dec_Counter_H>>4) & 0x0F;
	}
	else
	{	
		SubLcdData[DI7_MEM_DIG] = (Dec_Counter_H>>8) & 0x0F;
		SubLcdData[DI6_MEM_DIG] = (Dec_Counter_H>>12) & 0x0F;
		SubLcdData[DI5_MEM_DIG] = SUB_LCD_NULL;
		SubLcdData[DI4_MEM_DIG] = SUB_LCD_NULL;
		SubLcdData[DI3_MEM_DIG] = SUB_LCD_NULL;
		SubLcdData[DI2_MEM_DIG] = SUB_LCD_NULL;
	}
}

void UpdateMeterValueFromSubLcdData(void)
{
	if(Com2.bit.SubLcdOffset)
	{
		Dec_Counter_H &= 0x00FF;
		Dec_Counter_H |= (SubLcdData[DI6_MEM_DIG]<<12) | (SubLcdData[DI7_MEM_DIG] <<8);
	}
	else
	{
		Dec_Counter_L = (SubLcdData[DI4_MEM_DIG]<<12) | (SubLcdData[DI5_MEM_DIG]<<8) | (SubLcdData[DI6_MEM_DIG]<<4) | SubLcdData[DI7_MEM_DIG];
		Dec_Counter_H &= 0xFF00;
		Dec_Counter_H |= (SubLcdData[DI2_MEM_DIG]<<4) | SubLcdData[DI3_MEM_DIG];
	}
}

uint16_t GetFlowSettingDataFromLcd(DIG_ENUM_TYPE HighOrder, DIG_ENUM_TYPE OneDigit)	// start: High Order digit , end: 1's digit
{
	uint16_t result = 0;
	int8_t index;
	for(index = HighOrder; index >= (int8_t)OneDigit; index--)
	{
		result *= 10;
		result += SubLcdData[index];
	}
	return result;
}	

void UpdateDisplay(void)
{
	uint8_t bDotShow= LCD_DOT_HIDE;

	uint16_t tempBcd;
	SubLcdNumSegmentClearRange(DI2_MEM_DIG, DI7_MEM_DIG);
	ICON_S1TOS8_MEM = 0;
	ICON_SET_MEM &= ~ICON_SET;
	ICON_ANT_MEM &= ~ICON_ANT;
	ICON_RAD_MEM &= ~ICON_RAD;

	switch(DispState)
	{
		case NORMAL_DISP_S:
			if(LcdAlarmStatus == OVER_FLOW_ALARM)
			{
				DI1_MEM = CHAR1_H;	
				ICON_S1TOS8_MEM = (ICON_WARNING | ICON_FLOW);
			}
			else if(LcdAlarmStatus == UNUSED_LEAK_ALARM)
			{
				DI1_MEM = CHAR1_F;
				ICON_S1TOS8_MEM = (ICON_WARNING | ICON_LEAK);
			}
#ifdef FEATURE_720H_USE_ALARM_SUPPORT
			else if(LcdAlarmStatus == CONTINUE_720H_USE_ALARM)
			{
				DI1_MEM = CHAR1_U;
				ICON_S1TOS8_MEM = (ICON_WARNING | ICON_FLOW | ICON_TIME);
			}
#endif
#ifdef FEATURE_USING_LEAK_DETECT
			else if(LcdAlarmStatus == USING_LEAK_ALARM)
			{
				DI1_MEM = CHAR1_L;
				ICON_S1TOS8_MEM = (ICON_WARNING | ICON_LEAK);
			}
#endif	

#ifdef FEATURE_REVERSE_FLOW_REPORT
			else if(St1.bit.ReverseFlow)
			{
				DI1_MEM = CHAR1_r;
				ICON_S1TOS8_MEM = (ICON_WARNING | ICON_FLOW);
			}
#endif
#ifdef FEATURE_72H_NOT_USE_ALARM_SUPPORT
			else if(St1.bit.Unused72H)
				DI1_MEM = CHAR1_t;
#endif
			else // No ErrorState
			{
				ComBlockEventFlag.bit.Error_State = 0;	//Reverse 흐르다가 정상으로 흐르면 st bit 가 삭제 되므로 여기서 err_state 를 업데이트 한다..
				if(Stflag.bit.Conti_Buzzer)
					Buzzer_Stop();
				if(ComBlockEventFlag.bit.Unused_test)
				{
					SubLcdData[DI4_MEM_DIG] = SUB_LCD_ALPHA_C;
					SubLcdData[DI5_MEM_DIG] = SUB_LCD_ALPHA_H;
					DI1_MEM = CHAR1_0;
				}
				else if(Com.bit.Module_Init_Timer)
				{
					DisplayBootStep();
					DisplayFwVersion();
					bDotShow = LCD_DOT_HIDE;	// uart on이 연결되면 이 값이 true로 바뀐다..
				}
				else if(Bip_State != BIP_SUCCESS)
					DI1_MEM = CHAR1_U; //DS_DH에만 해당..
				else
					DI1_MEM = CHAR1_0; //DS_DH에만 해당..

#ifdef FEATURE_SUPPORT_LC_SENSOR
				if(EsiCalState == SENSOR_NOT_CONNECTED_STATE)
					SubLcdData[DI2_MEM_DIG] = SUB_LCD_ALPHA_A;
				else if(EsiCalState <= FIND_DAC_LOOP_STATE)
					SubLcdData[DI2_MEM_DIG] = SUB_LCD_ALPHA_b;
				else if(EsiCalState <= FIND_DAC_FAST_RANGE_LOOP_STATE)
					SubLcdData[DI2_MEM_DIG] = SUB_LCD_ALPHA_c;
				else if(EsiCalState <= FIND_DAC_FAST_SUCCESSIVE_LOOP_STATE)
					SubLcdData[DI2_MEM_DIG] = SUB_LCD_ALPHA_d;
#endif
			}// No St Error
			if((Com3.bit.Uart1_On || Com3.bit.MeterValueDisplay) && SubLcdData[DI5_MEM_DIG] == SUB_LCD_NULL)
			{ 
				Com2.bit.SubLcdOffset = 0;
				MeterValueDisplayLCD();
				bDotShow = LCD_DOT_SHOW;
			}
			break;
	
		case CAL_GEAR_DISP_S:
			DI1_MEM = (CHAR1_C | ICON_SET);
			ICON_FLOW_MEM = ICON_FLOW;
#ifdef CUSTOMER_DAE_SUNG
			tempBcd = CalGearTblBcd[CalGearIndex];
			SubLcdData[DI6_MEM_DIG] = tempBcd>>4;
			SubLcdData[DI7_MEM_DIG] = tempBcd&0x0F;
			SubDigitPos = DI7_MEM_DIG;
#elif (defined CUSTOMER_DAE_HAN)		
			tempBcd = CalGearTblBcd[CalGearIndex];
			SubLcdData[DI4_MEM_DIG] = tempBcd>>4;
			SubLcdData[DI5_MEM_DIG] = tempBcd&0x0F;
			bDotShow = LCD_DOT_SHOW;
			SubDigitPos = DI5_MEM_DIG;
#endif
			break;

		case FLOW_ACCUMULATED_LITER_DISP_S:
			Com2.bit.SubLcdOffset = 0; //여기서 Offset 값을 초기화 해 주어야 Normal 모드에서..Low Decimal 값이 보여준다..
			DI1_MEM = (CHAR1_L | ICON_SET);
			ICON_FLOW_MEM = ICON_FLOW;
			MeterValueDisplayLCD();
			bDotShow = LCD_DOT_SHOW;
			SubDigitPos = DI7_MEM_DIG;
			break;

		case OVER_FLOW_ALARM_SPEED_DISP_S:
			DI1_MEM = (CHAR1_Ho | ICON_SET);
			ICON_S1TOS8_MEM = (ICON_FLOW |ICON_TIME);
			bDotShow = LCD_DOT_SHOW;
			FlowSettingDataDisplayOnLCD(OverQ3_Alarm_Flow_Speed_LiterPerHour);
			SubDigitPos = DI7_MEM_DIG;
			break;

		case OVER_FLOW_ALARM_ROTATE_COUNTER_DISP_S:
			DI1_MEM = (CHAR1_Ho | ICON_SET);		
			ICON_FLOW_MEM = ICON_FLOW;
			FlowSettingDataDisplayOnLCD(OverQ3_Alarm_Flow_Rotate_Cnt);
			SubDigitPos = DI7_MEM_DIG;
			break;

		case LEAK_ALARM_FLOW_SPEED_DISP_S:
			DI1_MEM = (CHAR1_Lo | ICON_SET);		
			ICON_S1TOS8_MEM = (ICON_LEAK|ICON_TIME | ICON_FLOW);
			bDotShow = LCD_DOT_SHOW;
			FlowSettingDataDisplayOnLCD(Leak_Alarm_Speed_LiterPerHour);
			SubDigitPos = DI7_MEM_DIG;
			break;

		case LEAK_ALARM_ROTATE_COUNTER_DISP_S:
			DI1_MEM = (CHAR1_Lo | ICON_SET);		
			ICON_S1TOS8_MEM = (ICON_LEAK | ICON_FLOW);
			FlowSettingDataDisplayOnLCD(Leak_Alarm_Rotate_Cnt);
			SubDigitPos = DI7_MEM_DIG;
			break;

		case SAVE_COM_PERIOD_DISP_S:
			Com2.bit.SubLcdOffset = 0; //여기서 Offset 값을 초기화 해 주어야 Normal 모드에서..Save Come Max 값이 보여준다..
			DI1_MEM =  (CHAR1_t | ICON_SET);
			ICON_S1TOS8_MEM = (ICON_TIME |ICON_FLOW| ICON_COMM);
			bDotShow = LCD_DOT_SHOW;
			DisplaySaveComPeriod(Save_Interval_MIN, Com_inertval_MIN);
			break;

		case RF_INFO_DISP_S:
			DI1_MEM =  (CHAR1_P | ICON_SET);
			ICON_S1TOS8_MEM = (ICON_COMM);
			DisplayRF_Information();
			break;

		case FIRMWARE_DISP_S:
			DI1_MEM = CHAR1_u | ICON_SET;
			DisplayFwVersion();
			break;
	}

	UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, bDotShow);
	SaveBlinkLcdMemData();
	if(Reg_State != REGISTERED)
		ICON_RAD_MEM |=ICON_RAD;
	if(MLW_Reg_Event != MLW_STATE_REG_UPDATED && MLW_Reg_Event != MLW_STATE_OBSERVED)
		ICON_ANT_MEM |=ICON_ANT;
	if(Com3.bit.Uart1_On)
		ICON_COMM_MEM |= ICON_COMM;
	if(Com3.bit.ReedSWMalFunctionDetect)
		ICON_DOT_MEM |= ICON_DOT_HIGH; // DS_DH에만 해당...
}

void FlowLcdRotate(void)
{
	static uint8_t Roll = 0;
	if(Com3.bit.ReverseFlowInd)
	{
		if(--Roll == 0xFF)
			Roll = 5;
	}
	else
	{
		if(++Roll>=6)
			Roll= 0;
	}
	DI1_MEM = ( DI1_MEM & ICON_SET ) + FlowLcdMaskArr[Roll];
	Com.bit.FlowIconRemoveTimer = 1;
	FlowIconRemoveTimerCnt = WAIT_TIME_DISPLAY_0;

}

#ifdef FEATURE_PRO_DIG_INC_KEY_SUPPORT
void SetBlinkDisplayOnOff(uint8_t onoff)
{
	if(onoff)
	{	
		if(!FastEvent.all)
		{
			TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
			TA0CCTL2 = CCIE;
		}
	}
	FastEvent.bit.BlinkSubDigit = onoff;
	Com2.bit.SubLcdBlinkStatus = onoff;
}

void BlinkDisplay(void)
{
	if(Com2.bit.SubLcdBlinkStatusOneFrameHold)
	{
		Com2.bit.SubLcdBlinkStatusOneFrameHold = 0;
		return;
	}
	Com2.bit.SubLcdBlinkStatus ^=1;

	if(Com2.bit.SubLcdBlinkStatus)
		*pSubLcdMemArr[SubDigitPos] |= BlinkLcdMemData;
	else	
		*pSubLcdMemArr[SubDigitPos] &= ~CHAR_8;
#ifdef CUSTOMER_DAE_SUNG	
	if(ProgramState == CAL_GEAR_SEL_S)//Cal Gear 설정은 2자리가 깜빡인다..
	{
		if(Com2.bit.SubLcdBlinkStatus)
			DI6_MEM |= SubLcdMemDataDI6;
		else
			DI6_MEM &= ~LCD_Tab[8];
	}
#elif defined CUSTOMER_DAE_HAN
	if(ProgramState == CAL_GEAR_SEL_S)//Cal Gear 설정은 2자리가 깜빡인다..
	{
		if(Com2.bit.SubLcdBlinkStatus)
			DI4_MEM |= SubLcdMemDataDI4;
		else
			DI4_MEM &= ~LCD_Tab[8];
	}
#elif defined CUSTOMER_G_TECH
	if(ProgramState == CAL_GEAR_SEL_S)//Cal Gear 설정은 4자리가 깜빡인다..
	{
		if(Com2.bit.SubLcdBlinkStatus)
		{
			DI3_MEM |= SubLcdMemDataDI3;
			DI4_MEM |= SubLcdMemDataDI4;
			DI5_MEM |= SubLcdMemDataDI5;

		}
		else
		{
			DI3_MEM &= ~CHAR_8;
			DI4_MEM &= ~CHAR_8;
			DI5_MEM &= ~CHAR_8;
		}
	}
#endif	
}
#endif

void DisplayFwVersion(void)
{
	SubLcdData[DI2_MEM_DIG] = SUB_LCD_NULL;
	SubLcdData[DI3_MEM_DIG] = SUB_LCD_NULL;
	SubLcdData[DI4_MEM_DIG] = SUB_LCD_NULL;
	SubLcdData[DI5_MEM_DIG] = (_SW_VERSION_HEX_>>8) & 0x0F;
	SubLcdData[DI6_MEM_DIG] = (_SW_VERSION_HEX_>>4) & 0x0F;
	SubLcdData[DI7_MEM_DIG] = (_SW_VERSION_HEX_) & 0x0F;
}

#ifdef FEATURE_BOOT_STEP_DISPLAY	
void DisplayBootStep(void)
{
	at_case_type state;

	if(DispState != NORMAL_DISP_S || ComBlockEventFlag.bit.Error_State)
		return;

	ICON_COMM_MEM |= ICON_COMM;  //부팅 중에는 통신 아이콤이 표시되게 한다..
    
	DI1_MEM &= ~CHAR1_8;

    if(Bip_State != BIP_SUCCESS)
	{
		DI1_MEM = CHAR1_U; //DS_DH에만 해당..
		return;
    }

	if(AT_case == _AT_IDLE ||AT_case == _AT_CIMI_NUM)
		state = Next_AT_Case > _AT_MLWMBSPS_NUM ? _AT_MLWMBSPS_NUM : Next_AT_Case;
	else
		state = AT_case > _AT_MLWMBSPS_NUM ? _AT_MLWMBSPS_NUM : AT_case;

	if(state <= _AT_NCCID_NUM )
		DI1_MEM |= SEG1_A;

	else if(state <= _AT_CIMI_NUM )
		DI1_MEM |= (SEG1_A|SEG1_B);

	else if(state <= _AT_CFUN0_NUM )
		DI1_MEM |= (SEG1_A|SEG1_B|SEG1_C);

	else if(state <= _AT_MBOOTSTRAPMODE_NUM )
		DI1_MEM |= (SEG1_A|SEG1_B|SEG1_C |SEG1_D);

	else if(state <= _AT_MLWEPNS_NUM )
		DI1_MEM |= (SEG1_A|SEG1_B|SEG1_C |SEG1_D| SEG1_E );

	else
		DI1_MEM |= CHAR1_0;
}
#endif

void DisplayMeterValueWhenErrorState(void)
{
	if(Com3.bit.MeterValueDisplay || Com3.bit.Uart1_On)
	{
		Com2.bit.SubLcdOffset = 0;  //DS_DH
		MeterValueDisplayLCD();
		UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_SHOW);		
	}
	else
		UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_HIDE);
}


void DisplayUsedAlarmDisp(void)
{
	uint8_t temp8;
	uint16_t tempBcd;

	SubLcdNumSegmentClearRange(DI2_MEM_DIG, DI7_MEM_DIG);
	if(UsedAlarmDispState == USED_ALARM_LITER)
	{
		temp8 = Leak_Measured_Rotate_Cnt * CalGearTblNumerator[CalGearIndex]/CalGearTblDenominator[CalGearIndex];
		tempBcd = Hex2Bcd8(temp8);
		SubLcdData[DI5_MEM_DIG] = (tempBcd>>4)&0x0F;
		SubLcdData[DI6_MEM_DIG] = tempBcd & 0x0F;
		SubLcdData[DI7_MEM_DIG] = SUB_LCD_ALPHA_L;
		UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_HIDE);
	}
#ifdef FEATURE_USING_LEAK_TIME_DETECT
	else if(UsedAlarmDispState == USED_ALARM_HOUR)
	{
		temp8 = UsedLeakLimitTimerCnt/60;
		tempBcd = Hex2Bcd8(temp8);
		if(tempBcd & 0x0F00)
			SubLcdData[DI2_MEM_DIG] = (tempBcd>>8)&0x0F;							
		SubLcdData[DI3_MEM_DIG] = (tempBcd>>4)&0x0F;
		SubLcdData[DI4_MEM_DIG] = tempBcd & 0x0F;
		temp8 = UsedLeakLimitTimerCnt - (60 * temp8);
		tempBcd = Hex2Bcd8(temp8);
		SubLcdData[DI5_MEM_DIG] = (tempBcd>>4)&0x0F;
		SubLcdData[DI6_MEM_DIG] = tempBcd & 0x0F;
		SubLcdData[DI7_MEM_DIG] = SUB_LCD_ALPHA_h;
		UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_SHOW);
	}
#endif	
	else
		DisplayMeterValueWhenErrorState();

}

void DisplayUnusedTestModeDisp(void)
{
	uint8_t temp8;
	uint16_t tempBcd;

	SubLcdNumSegmentClearRange(DI2_MEM_DIG, DI7_MEM_DIG);
	if(Com2.bit.UnusedLeakAlarmMeasuredTimeDisp)
	{
		temp8 = UnusedLeakTestTimerCnt /60;
		tempBcd = Hex2Bcd8(temp8);
		SubLcdData[DI3_MEM_DIG] = (tempBcd>>4)&0x0F;
		SubLcdData[DI4_MEM_DIG] = tempBcd & 0x0F;
		temp8 = UnusedLeakTestTimerCnt % 60;
		tempBcd = Hex2Bcd8(temp8);
		SubLcdData[DI5_MEM_DIG] = (tempBcd>>4)&0x0F;
		SubLcdData[DI6_MEM_DIG] = tempBcd & 0x0F;
		SubLcdData[DI7_MEM_DIG] = SUB_LCD_ALPHA_h;
		UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_SHOW);
	}
	else
		DisplayMeterValueWhenErrorState();
}

void DisplayFlowSpeed(uint16_t flowspeed)
{
	uint16_t tempBcd;
	uint8_t  HightempBcd;

	ICON_FLOW_MEM |= ICON_FLOW;
	tempBcd = Hex2Bcd16Out24(flowspeed, &HightempBcd);
	if(HightempBcd)
		SubLcdData[DI3_MEM_DIG] = HightempBcd & 0x0F;
	SubLcdData[DI4_MEM_DIG] = (tempBcd>>12)&0x0F;
	SubLcdData[DI5_MEM_DIG] =(tempBcd>>8)&0x0F;
	SubLcdData[DI6_MEM_DIG] = (tempBcd>>4)&0x0F;
	SubLcdData[DI7_MEM_DIG] = (tempBcd&0x0F);
}

void FlowSettingDataDisplayOnLCD(uint16_t data)
{
	uint16_t tempBcd;
	tempBcd = Hex2Bcd16(data);
	SubLcdData[DI2_MEM_DIG] = SUB_LCD_NULL;
	SubLcdData[DI3_MEM_DIG] = SUB_LCD_NULL;
	SubLcdData[DI4_MEM_DIG] = (tempBcd >> 12) & 0x0F;
	SubLcdData[DI5_MEM_DIG] = (tempBcd >> 8) & 0x0F;
	SubLcdData[DI6_MEM_DIG] = (tempBcd >> 4) & 0x0F;
	SubLcdData[DI7_MEM_DIG] = tempBcd & 0x0F;
}

void DisplaySaveComPeriod(uint16_t save_time, uint16_t com_time)
{
	uint16_t tempBcd;
	tempBcd = Hex2Bcd16(save_time);
	SubLcdData[DI2_MEM_DIG] =(tempBcd>>8)&0x0F;
	SubLcdData[DI3_MEM_DIG] = (tempBcd>>4)&0x0F;
	SubLcdData[DI4_MEM_DIG] = (tempBcd&0x0F);
	tempBcd = Hex2Bcd16(com_time);
	SubLcdData[DI5_MEM_DIG] =(tempBcd>>8)&0x0F;
	SubLcdData[DI6_MEM_DIG] = (tempBcd>>4)&0x0F;
	SubLcdData[DI7_MEM_DIG] = (tempBcd&0x0F);
}

void DisplayRF_Information(void)
{
	uint16_t RsrpHex;
	uint8_t temp;

	RsrpHex = __swap_bytes(NuestatsData.rsrp);
	temp =(RsrpHex>>8)&0x0F;
	if(temp)
		SubLcdData[DI2_MEM_DIG] =(RsrpHex>>8)&0x0F;	
	else
		SubLcdData[DI2_MEM_DIG] =SUB_LCD_MINUS;

	SubLcdData[DI3_MEM_DIG] = (RsrpHex>>4)&0x0F;
	SubLcdData[DI4_MEM_DIG] = (RsrpHex&0x0F);
	
	if(NuestatsData.sinrsign)
		SubLcdData[DI5_MEM_DIG] = SUB_LCD_MINUS;
	else
		SubLcdData[DI5_MEM_DIG] = SUB_LCD_NULL;
	
	SubLcdData[DI6_MEM_DIG] = (NuestatsData.sinr>>4)&0x0F;
	SubLcdData[DI7_MEM_DIG] = (NuestatsData.sinr&0x0F);
}


//void Uint5ValSetting(uint16_t val, uint8_t High, uint16_t Low )
//{
//  uint16_t temp_num;
//  if(val > 10000 )
//  {
//    High = val / 10000; 
//    val = val - (High*10000);
//  }
//  else;
//  asm_temp = val; 
//  Hex2Bcd32(asm_temp);
//  Low = asm_temp_12;  
//}



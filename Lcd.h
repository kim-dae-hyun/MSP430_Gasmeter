#ifndef __LCD_COM0H__
#define  __LCD_COM0H__

#include "Cust_lgit_target.h"

#define			COM0L				0x01
#define			COM1L				0x02
#define			COM2L 			0x04
#define			COM3L 			0x08

#define			COM0H 			0x10
#define			COM1H 			0x20
#define			COM2H 			0x40
#define			COM3H 			0x80


#define 		SEG1_A			COM3H
#define 		SEG1_B			COM2H
#define 		SEG1_C			COM1H
#define 		SEG1_D			COM0H
#define 		SEG1_E			COM1L
#define 		SEG1_F			COM3L
#define 		SEG1_G			COM2L


#define 		SEG_A				COM0L
#define 		SEG_B				COM1L
#define 		SEG_C				COM2L
#define 		SEG_D				COM3L
#define 		SEG_E				COM3H
#define 		SEG_F				COM1H
#define 		SEG_G				COM2H
#define 		SEG_X				COM0H

//////////////////////// SUB LCD MASK ////////////////////////////////////////////
#define 		CHAR_0					(SEG_A|SEG_B|SEG_C|SEG_D|SEG_E|SEG_F)
#define 		CHAR_1					(SEG_B|SEG_C)
#define 		CHAR_2					(SEG_A|SEG_B|SEG_G|SEG_E|SEG_D)
#define 		CHAR_3					(SEG_A|SEG_B|SEG_C|SEG_D|SEG_G)
#define 		CHAR_4					(SEG_B|SEG_C|SEG_F|SEG_G)
#define 		CHAR_5					(SEG_A|SEG_C|SEG_D|SEG_F|SEG_G)
#define 		CHAR_6					(SEG_A|SEG_C|SEG_D|SEG_E|SEG_F|SEG_G)
#define 		CHAR_7					(SEG_A|SEG_B|SEG_C|SEG_F)
#define 		CHAR_8					(SEG_A|SEG_B|SEG_C|SEG_D|SEG_E|SEG_F|SEG_G)
#define 		CHAR_9					(SEG_A|SEG_B|SEG_C|SEG_F|SEG_G|SEG_D)


#define 		CHAR_A					(SEG_A|SEG_B|SEG_F|SEG_C|SEG_G|SEG_E )
#define 		CHAR_b					(SEG_F|SEG_C|SEG_G|SEG_D|SEG_E )
#define 		CHAR_C					(SEG_A|SEG_D|SEG_E|SEG_F )
#define 		CHAR_c					(SEG_E|SEG_G|SEG_D )
#define 		CHAR_d					(SEG_B|SEG_C|SEG_G|SEG_D|SEG_E )
#define 		CHAR_E					(SEG_A|SEG_D|SEG_E|SEG_F|SEG_G)
#define 		CHAR_F					(SEG_A|SEG_E|SEG_F|SEG_G)


#define 		CHAR_H					(SEG_B|SEG_C|SEG_E|SEG_F|SEG_G )
#define 		CHAR_h					(SEG_E|SEG_G|SEG_F|SEG_C )
#define 		CHAR_L					(SEG_E|SEG_F|SEG_D)
#define 		CHAR_n					(SEG_E|SEG_G|SEG_C)
#define 		CHAR_P					(SEG_E|SEG_G|SEG_F|SEG_B|SEG_A )
#define 		CHAR_r					(SEG_E|SEG_G)
#define 		CHAR_t					(SEG_F|SEG_G|SEG_D|SEG_E )
#define 		CHAR_U					(SEG_E|SEG_F|SEG_D|SEG_G|SEG_F)
#define 		CHAR_EQ 				(SEG_G|SEG_D)
#define			CHAR_MINUS			(SEG_G)

#define 		CHAR_NULL  			0
/////////////////////////////////////////////////////////////////////////////////


//////////////////////// MAIN LCD MASK ////////////////////////////////////////////
#define 		CHAR1_0				(SEG1_A|SEG1_B|SEG1_C|SEG1_D|SEG1_E|SEG1_F)
#define 		CHAR1_1				(SEG1_B|SEG1_C)
#define 		CHAR1_2 				(SEG1_A|SEG1_B|SEG1_G|SEG1_E|SEG1_D)
#define 		CHAR1_3 				(SEG1_A|SEG1_B|SEG1_C|SEG1_D|SEG1_G)
#define 		CHAR1_4 				(SEG1_B|SEG1_C|SEG1_F|SEG1_G)
#define 		CHAR1_5 				(SEG1_A|SEG1_C|SEG1_D|SEG1_F|SEG1_G)
#define 		CHAR1_6 				(SEG1_A|SEG1_C|SEG1_D|SEG1_E|SEG1_F|SEG1_G)
#define 		CHAR1_7 				(SEG1_A|SEG1_B|SEG1_C|SEG1_F)
#define 		CHAR1_8 				(SEG1_A|SEG1_B|SEG1_C|SEG1_D|SEG1_E|SEG1_F|SEG1_G)
#define 		CHAR1_9 				(SEG1_A|SEG1_B|SEG1_C|SEG1_F|SEG1_G|SEG1_D)

#define 		CHAR1_A 				(SEG1_A|SEG1_B|SEG1_C|SEG1_E|SEG1_F|SEG1_G)
#define 		CHAR1_b 				(SEG1_C|SEG1_D|SEG1_E|SEG1_F|SEG1_G)
#define 		CHAR1_c 				(SEG1_D|SEG1_E|SEG1_G)
#define 		CHAR1_C 				(SEG1_D|SEG1_E|SEG1_F|SEG1_A)
#define 		CHAR1_d 				(SEG1_D|SEG1_E|SEG1_C|SEG1_G|SEG1_F)
#define 		CHAR1_E 				(SEG1_A|SEG1_D|SEG1_E|SEG1_F|SEG1_G)
#define 		CHAR1_F 				(SEG1_A|SEG1_E|SEG1_F|SEG1_G)


#define 		CHAR1_H 				(SEG1_B|SEG1_C|SEG1_E|SEG1_F|SEG1_G)
#define 		CHAR1_L 				(SEG1_D|SEG1_E|SEG1_F)
#define 		CHAR1_n 				(SEG1_C|SEG1_E|SEG1_G)
#define 		CHAR1_Ho			 	(SEG1_A|SEG1_B| SEG1_F|SEG1_G) 
#define 		CHAR1_Ho_ 			(SEG1_D|SEG1_A|SEG1_B| SEG1_F|SEG1_G) 
#define 		CHAR1_Lo			 	(SEG1_C|SEG1_D|SEG1_E|SEG1_G)
#define 		CHAR1_Lo_ 			(SEG1_C|SEG1_D|SEG1_E|SEG1_G|SEG1_A)
#define 		CHAR1_P 				(SEG1_A|SEG1_B| SEG1_E|SEG1_F|SEG1_G) 
#define 		CHAR1_q 				(SEG1_A|SEG1_B|SEG1_C|SEG1_F|SEG1_G)
#define 		CHAR1_r 				(SEG1_E|SEG1_G)
#define 		CHAR1_t 				(SEG1_D|SEG1_E|SEG1_F|SEG1_G)
#define 		CHAR1_U 				(SEG1_B|SEG1_C|SEG1_D|SEG1_E|SEG1_F)
#define 		CHAR1_u 				(SEG1_C|SEG1_D|SEG1_E)
#define 		CHAR1_111 			(SEG1_A| SEG1_D| SEG1_G)
#define 		CHAR1_NULL			0

/////////////////////////////////////////////////////////////////////////////////

//////////////////////// ICON MASK ////////////////////////////////////////////
#define 		ICON_BLOCK					COM2L 					
#define 		ICON_WARNING				COM3L
#define 		ICON_LEAK						COM3H
#define 		ICON_EXT						COM2H
#define 		ICON_PRESSURE			COM1L
#define 		ICON_COMM					COM1H
#define 		ICON_FLOW					COM0L
#define 		ICON_TIME						COM0H
#define 		ICON_SET						COM0L
#define 		ICON_RAD						COM0H
#define 		ICON_ANT						COM0H

#define 		ICON_BAT_L0 				 COM1L
#define 		ICON_BAT_L1 				 COM0H
#define 		ICON_BAT_L2 				 COM0H
#define 		ICON_BAT_L3 				 COM0H
#define 		ICON_BAT_L4 				 COM0L

#define 		ICON_DOT_HIGH			COM2L
#define 		ICON_DOT_LOW			COM3L
#define 		ICON_DOT						ICON_DOT_LOW

#define 		ICON_F1							SEG1_A
#define 		ICON_F2							SEG1_B
#define 		ICON_F3							SEG1_C
#define 		ICON_F4							SEG1_D
#define 		ICON_F5							SEG1_E
#define 		ICON_F6							SEG1_F
/////////////////////////////////////////////////////////////////////////////////


//////////////////////// LCD MEMORY ////////////////////////////////////////////
#define 		DI1_MEM								LCDM2

#define 		DI2_MEM								LCDM13 

#define 		DI3_MEM								LCDM7

#define 		DI4_MEM								LCDM6

#define 		DI5_MEM								LCDM5 


#define 		DI6_MEM								LCDM4


#define 		DI7_MEM								LCDM3

#define 		ICON_SET_MEM						DI1_MEM
#define 		ICON_ANT_MEM						DI2_MEM
#define 		ICON_RAD_MEM					DI3_MEM

#define 		ICON_BLOCK_MEM				LCDM17

#define 		ICON_WARNING_MEM			LCDM17
#define 		ICON_LEAK_MEM					LCDM17
#define 		ICON_EXT_MEM						LCDM17
#define 		ICON_PRESSURE_MEM			LCDM17
#define 		ICON_COMM_MEM					LCDM17
#define 		ICON_FLOW_MEM					LCDM17
#define 		ICON_TIME_MEM					LCDM17
#define 		ICON_S1TOS8_MEM				LCDM17

#define 		ICON_BAT_L0_MEM			LCDM14
#define 		ICON_BAT_L1_MEM				DI6_MEM
#define 		ICON_BAT_L2_MEM				DI4_MEM
#define 		ICON_BAT_L3_MEM				DI5_MEM
#define 		ICON_BAT_L4_MEM			LCDM14


#define 		ICON_DOT_MEM						LCDM14



/////////////////////////////////////////////////////////////////////////////////

#define LCD_DOT_SHOW			0x01
#define LCD_DOT_HIDE				0x00

#define LCD_BLINK_ON				0x01
#define LCD_BLINK_OFF			0x00

#define LCD_SHOW_F					0x01
#define LCD_HIDE_F					0x00

#define DISP_STATE_MAX			10

//LCD_Tab 와 맞추어 준다..
typedef enum
{
	SUB_LCD_NUM_0,
	SUB_LCD_NUM_1,
	SUB_LCD_NUM_2,
	SUB_LCD_NUM_3,
	SUB_LCD_NUM_4,
	SUB_LCD_NUM_5,
	SUB_LCD_NUM_6,
	SUB_LCD_NUM_7,
	SUB_LCD_NUM_8,
	SUB_LCD_NUM_9,
	SUB_LCD_ALPHA_A,
	SUB_LCD_ALPHA_b,
	SUB_LCD_ALPHA_c,
	SUB_LCD_ALPHA_C,
	SUB_LCD_ALPHA_d,
	SUB_LCD_ALPHA_E,
	SUB_LCD_ALPHA_F,
	SUB_LCD_ALPHA_H,
	SUB_LCD_ALPHA_h,
	SUB_LCD_ALPHA_L,
	SUB_LCD_ALPHA_n,
	SUB_LCD_ALPHA_P,
	SUB_LCD_ALPHA_r,
	SUB_LCD_ALPHA_t,
	SUB_LCD_ALPHA_U,
	SUB_LCD_ALPHA_EQ,
	SUB_LCD_MINUS,
	SUB_LCD_NULL
}SubLcdDataEnumType;

typedef enum
{
	NORMAL_S=0,
	CAL_GEAR_SEL_S =2,
	FLOW_ACCUMULATED_LITER_SET_S =4,
	OVER_FLOW_ALARM_SPEED_SET_S =6,
	OVER_FLOW_ALARM_ROTATE_COUNTER_SET_S = 8,
	LEAK_ALARM_FLOW_SPEED_SET_S = 10,
	LEAK_ALARM_ROTATE_COUNTER_SET_S = 12,
	MAX_ENUM_PROG = 14,
}Program_State_Type;

typedef enum
{
	NORMAL_DISP_S =0,
	CAL_GEAR_DISP_S = 2,
	FLOW_ACCUMULATED_LITER_DISP_S = 4,
	OVER_FLOW_ALARM_SPEED_DISP_S = 6,
	OVER_FLOW_ALARM_ROTATE_COUNTER_DISP_S = 8,
	LEAK_ALARM_FLOW_SPEED_DISP_S = 10,
	LEAK_ALARM_ROTATE_COUNTER_DISP_S =12,
	SAVE_COM_PERIOD_DISP_S = 14,
	RF_INFO_DISP_S = 16,
	FIRMWARE_DISP_S = 18,
	MAX_ENUM_DISP = 20
}Display_State_Type;


typedef enum
{
	USED_ALARM_ONLY =0,
	USED_ALARM_LITER = 1,
#ifdef FEATURE_USING_LEAK_TIME_DETECT
	USED_ALARM_HOUR = 2,
#endif
	USED_ALARM_MAX,
}UsedAlarmDispStateType;


typedef enum
{
	DI7_MEM_DIG,
	DI6_MEM_DIG,
	DI5_MEM_DIG,
	DI4_MEM_DIG,
	DI3_MEM_DIG,
	DI2_MEM_DIG,
	SUB_DIG_MAX
}DIG_ENUM_TYPE;




typedef enum
{
	NO_ALARM,
	OVER_FLOW_ALARM,
	USING_LEAK_ALARM,
	UNUSED_LEAK_ALARM,
	CONTINUE_720H_USE_ALARM,
	INJUSTICE_USE_ALARM
	//REVERSE_FLOW_ALARM 는 관리하지 않는다.
}ALARM_STATE_TYPE;


void Lcd_init(void);
void Lcd_test(void);
void SubLcdNumSegmentClearRange(DIG_ENUM_TYPE StartDigit, DIG_ENUM_TYPE EndDigit);
void MeterValueDisplayLCD(void);
void UpdateMeterValueFromSubLcdData(void);
uint16_t GetFlowSettingDataFromLcd(DIG_ENUM_TYPE HighOrder, DIG_ENUM_TYPE OneDigit);	// start: High Order digit , end: 1's digit
void UpdateDisplay(void);
void SaveBlinkLcdMemData(void);
void UpdatePartialSubLcdMemData( uint8_t bDotShow);
void UpdateSubLcdMemDataRangeExceptBlinkPos(DIG_ENUM_TYPE StartDigit, DIG_ENUM_TYPE EndDigit, uint8_t bDotShow);
void UpdateSubLcdMemDataRange(DIG_ENUM_TYPE StartDigit, DIG_ENUM_TYPE EndDigit, uint8_t bDotShow);

void SetBlinkDisplayOnOff(uint8_t onoff);
void FlowLcdRotate(void);
void BlinkDisplay(void);
void DisplayFwVersion(void);
#ifdef FEATURE_BOOT_STEP_DISPLAY	
void DisplayBootStep(void);
#endif
void DisplayMeterValueWhenErrorState(void);
void DisplayUsedAlarmDisp(void);
void DisplayUnusedTestModeDisp(void);
void DisplayFlowSpeed(uint16_t flowspeed);
void DisplaySaveComPeriod(uint16_t save_time, uint16_t com_time);
void DisplayRF_Information(void);
void FlowSettingDataDisplayOnLCD(uint16_t data);

extern volatile unsigned char* pSubLcdMemArr[];
extern Display_State_Type DispStateTbl[];
#endif

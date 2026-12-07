#include "Cust_lgit_target.h"
#include <string.h>
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Factory.h"
#include "AT_command.h"
#include "Lcd.h"
#include "Meter_Unit.h"
#include "Memory.h"
#include "Buzzer.h"
#include "Adc.h"
#include "Util.h"
#include "FotaAddressDef.h"
#include "Memory.h"
#include "Meter_function.h"
#include "Timer.h"
#include "Uart.h"
#include "InfoMemory.h"
#include "Clock.h"
#include "esiConfig.h"
#include "InfoMemory.h"



#define FTM_LED         '1'//0x31
#define FTM_LCD         '2'//0x32
#define FTM_BUZZER   '3' //0x33
#define FTM_FLOW_BUTTON_TEST        '4'//0x34
#define FTM_BATT        '5'//0x35
#define FTM_TYPE      '6'//0x36
#define FTM_SERIAL    '7'//0x37
#define FTM_RESULT      '8'//0x38
#define FTM_PRESSURE     '9'//0x39



#ifdef FEATURE_NCDP_SET_COMMAND
#define FTM_NCDP_RW     'A'
#endif
#define FTM_METER_SAVE_PERIOD_SETTING		'B'
#define FTM_METER_COM_PERIOD_SETTING		'C'
#define FTM_METER_FLOW_SETTING					'D'

#define FTM_ENTER      				  'E'//0x45

#ifdef FEATURE_FLOW_TEST_SIMULATOR
#define FTM_FLOW_SIMULATION	  'F'
#endif

#ifdef FEATURE_UART0_LOG_SEND_ON_UART1
#define FTM_MODEM_LOG_ON		'H'
#endif

#define FTM_INSTANT_FLOW_SPEED_ON_UART		'I'

#define FTM_PULSE_OUT_TEST		'J'


#define FTM_KGS_CERTIFICATION_VERSION		'K'

#ifdef FEATURE_LOG_SAVE
#define FTM_GET_GAS_DATA      'G'
#define FTM_GET_LOG      			  'L'//0x4C 	// 'L'
#endif

#ifdef FEATURE_VALVE_CONTROL_SUPPORT
#define FTM_VALVE_CONTROL		'M'
#endif

#define FTM_USED_ALARM		'N'

#define FTM_UART1_BUFFER_EXTEND		'O'


#define FTM_BYPASS_TO_MODEM        'P'//0x50

#define FTM_EXIT        		 	 'Q'//0x51

#define FTM_UART_BAUD_RATE		'R'

#define FTM_SERVICE_CODE		'S'

#define FTM_LC_SENSOR_DATA		'T'

#define FTM_DVT_QE_TEST		'U'

#define FTM_VERSION    		 'V'//0x56

#define FTM_METER_VALUE_DISPLAY		'W'

#define FTM_STUCK_TEST		'X'

#define FTM_COLD_RESET      'Z'



static const char ON_OK_STR[] ="1\r\nOK\r\n";
static const char OFF_OK_STR[] ="0\r\nOK\r\n";


const char _OK_ENTER[] ="OK\r\n";
#define _OK_ENTER_LEN		4

static const char _ERROR_ENTER[] = "ERROR\r\n";
#define _ERROR_ENTER_LEN	 7

static const char _BUSY_ENTER[] = "BUSY\r\n";
#define _BUSY_ENTER_LEN	 7


const char _NULL_STR[]="NULL\r\n";
#define _NULL_STR_LEN	 6

static const char string_flow_ok[] =	"F ";
#ifdef FEATURE_INJUSTICE_USE_CHECK
static const char string_cheat_ok[] ="C ";
#endif

static const char string_ret_key_ok[] ="R ";
#ifdef FEATURE_PRO_DIG_INC_KEY_SUPPORT		
static const char string_pro_key_ok[] ="P ";
static const char string_dig_key_ok[] ="D ";
static const char string_inc_key_ok[] ="I ";
#endif


static st_factory_test_state	DevTestState;

#define BPS_STRING_LEN		11
const char BaudRateStrTbl[UART_BAUD_MAX][BPS_STRING_LEN] = 
{ 
#ifdef FEATURE_UART1_SPEED_4800_BPS
	"4800bps  \r\n",
#endif	
	"9600bps  \r\n",
	"115200bps\r\n",
	"230400bps\r\n",
	"406800bps\r\n",
};

void Factory_Test_Mode(void)
{
	if(ADC_Status & 0xF0)
		Battery_Monitor();
	if(Com1.bit.Uart1_Rx_Ind)
	{
		if(DevTestState.lcd_all_on)
		{
			DevTestState.lcd_all_on = 0;
			FTM_Display();
		}
		if(Stflag.bit.Conti_Buzzer)
			Buzzer_Stop();

		if(Factory.button)
			Factory.button = 0;

		Key.all = 0;
		CLR_LED;
		CLR_BUZZER;
		Factory_Test();
	}

	if(Key.all ||FastEvent.bit.ReturnButton)
		FTM_KeyEvent_Response();

	if(Factory.all)
		FTM_Resut_Display();
	
	if(Com.bit.BatteryRemovalInd)
		BatteryRemovalDetectPorcess();
}

void Factory_Test(void)
{
#ifdef FEATURE_FLOW_TEST_SIMULATOR
	uint32_t FlowSimulationTime;
	uint32_t InputValueLiterPerHour;
#endif
	uint8_t* pRxDataPtr;
	char *pData_e;
	char* pData_s;

	uint16_t tempBcd;
	uint8_t len = 0;
	uint8_t index;
	uint8_t req_ok = 0;
	int8_t buf_cnt;

	Com1.bit.Uart1_Rx_Ind =0;
	
	if(Com3.bit.Uart1BufExtend)
	{
		T_data.Data.LongData.Buffer[LongData_RxLen] = 0;
		LongData_RxLen = 0;
		pRxDataPtr = T_data.Data.LongData.Buffer;
	}
	else
	{	
		memcpy(R_data.Data.Raw, Uart1_Rx_Buffer, Uart1_RX_Len);
		R_data.Data.Raw[Uart1_RX_Len] =0;
		Uart1_RX_Len =0;
		pRxDataPtr = R_data.Data.Raw;
	}

	if((pRxDataPtr[1] == 'G') && (pRxDataPtr[2] == '+'))
	{
		switch(pRxDataPtr[3])
		{
			case FTM_LED:   //LED/BUZZER/LCD 동시 검증 
				SET_LED;
				if(pRxDataPtr[4] == FTM_LCD)
					Factory.lcd = 1;
				if(pRxDataPtr[5] == FTM_BUZZER)
					Buzzer_Infinite();
				SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				break;
			case FTM_LCD:
				Factory.lcd = 1;
				SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				break;				
			case FTM_BUZZER:
				Buzzer_Infinite();
				SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);				
				break;
			case FTM_FLOW_BUTTON_TEST:
				if(pRxDataPtr[4] == FTM_ENTER)
				{
					Factory.flow = 1;
#ifdef FEATURE_SUPPORT_REED_SWITCH					
					DevTestState.Pulse0_state = Stflag.bit.Pulse0_Capture;
					DevTestState.Pulse1_state = Stflag.bit.Pulse1_Capture;
					DevTestState.Pulse0_OK = 0;
					DevTestState.Pulse1_OK = 0;
#endif					
					Factory.button = 1;
					//Factory.cheat = 1;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);

					SubLcdNumSegmentClearRange(DI2_MEM_DIG, DI7_MEM_DIG);
					SubLcdData[DI2_MEM_DIG] = SUB_LCD_NUM_1;
					SubLcdData[DI3_MEM_DIG] = SUB_LCD_ALPHA_n;
					UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_HIDE);
				}
				else if(pRxDataPtr[4] == 'L')
				{
					Factory.flow_led_test_temp = 1;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4] == FTM_EXIT)
				{
					Factory.all = 0;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
					FTM_Display();
				}
				break;
			case FTM_BATT:
				if(!ADC_Status)
				{
					ADC_Status = ADC_INIT;
					Factory.batt = 1;
				}
				else
					SendNStringToUart1(_BUSY_ENTER, _BUSY_ENTER_LEN);
				break;
#ifdef FEATURE_PRESSURE_SENSOR
			case FTM_PRESSURE:
				if(!Pressure_Status)
				{
					Pressure_Status = PRESSURE_INIT;
					Factory.pressure = 1;
				}
				else
					SendNStringToUart1(_BUSY_ENTER, _BUSY_ENTER_LEN);
				break;
#endif
#ifdef FEATURE_VALVE_CONTROL_SUPPORT
			case FTM_VALVE_CONTROL:
				if(pRxDataPtr[4] == 'O')
					Open_Valve();
				else if(pRxDataPtr[4] == 'C')
					Close_Valve();
				break;
#endif
			case FTM_TYPE:
				if(pRxDataPtr[4] == '=')
				{	
					*(uint8_t*)METER_TYPE_INFO = pRxDataPtr[5];
					*(uint8_t*)(METER_TYPE_INFO+1) = pRxDataPtr[6];
					*(uint8_t*)(METER_TYPE_INFO+2) = pRxDataPtr[7];
					*(uint8_t*)CIMI_INFO=0xFF;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4] == '?')
				{
					if(*(uint8_t*)METER_TYPE_INFO != 0xFF)
					{	
						T_data.Data.LongData.Buffer[0] = *(uint8_t*)METER_TYPE_INFO;
						T_data.Data.LongData.Buffer[1] = *(uint8_t*)(METER_TYPE_INFO+1);
						T_data.Data.LongData.Buffer[2] = *(uint8_t*)(METER_TYPE_INFO+2);
						T_data.Data.LongData.Buffer[3] = '\r';
						T_data.Data.LongData.Buffer[4] = '\n';
						SendNStringToUart1((char*)T_data.Data.LongData.Buffer, 5);
					}
					else
						SendNStringToUart1(GAS_METER_TYPE_DEFAULT, 3);
				}
				else
					SendNStringToUart1(_ERROR_ENTER, _ERROR_ENTER_LEN);
				break;
			case FTM_SERIAL:
				if(pRxDataPtr[4] == '=')
				{	
					if(pRxDataPtr[5]>='0' && pRxDataPtr[5] <='9')
					{	
						index = 0;
						len = 1;
						while((pRxDataPtr[len+5]>='0' && pRxDataPtr[len+5] <='9'))
							len++;
						len = (len > FTM_SN_LENGTH) ? FTM_SN_LENGTH : len;
						for(buf_cnt = 0; buf_cnt< FTM_SN_LENGTH - len; buf_cnt++)
							*(uint8_t*)(FTM_SN_SAVE_INFO+buf_cnt) = '0';
						for (buf_cnt = FTM_SN_LENGTH - len; buf_cnt < FTM_SN_LENGTH; buf_cnt++, index++)
							*(uint8_t*)(FTM_SN_SAVE_INFO+buf_cnt) = pRxDataPtr[index+5];
						*(uint8_t*)(FTM_SN_SAVE_INFO+FTM_SN_LENGTH) = 0x00;
						*(uint8_t*)CIMI_INFO = 0xFF;
						SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
					}
					else
						SendNStringToUart1(_ERROR_ENTER, _ERROR_ENTER_LEN);
				}
				else if(pRxDataPtr[4] == '?')
				{
					if(*(uint8_t*)FTM_SN_SAVE_INFO != 0xFF)
					{	
						for (buf_cnt = FTM_SN_LENGTH-1; buf_cnt >= 0; buf_cnt--)
							T_data.Data.LongData.Buffer[ buf_cnt] = *(uint8_t*)(FTM_SN_SAVE_INFO + buf_cnt);
						T_data.Data.LongData.Buffer[FTM_SN_LENGTH] = '\r';
						T_data.Data.LongData.Buffer[FTM_SN_LENGTH+1]= '\n';
						SendNStringToUart1((char*)T_data.Data.LongData.Buffer , 8);
					}
					else
						SendNStringToUart1(_NULL_STR, _NULL_STR_LEN);
				}
				else
					SendNStringToUart1(_ERROR_ENTER, _ERROR_ENTER_LEN);
				break;
			case FTM_RESULT:
				if(pRxDataPtr[4] == '=')
				{	
					*(uint8_t *)FTM_RESULT_SAVE_INFO = pRxDataPtr[5];
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4] == '?')
				{
					if(*(uint8_t *)FTM_RESULT_SAVE_INFO != 0xFF)
					{
						T_data.Data.LongData.Buffer[len++] = *(uint8_t *)FTM_RESULT_SAVE_INFO;
						T_data.Data.LongData.Buffer[len++] = '\r';
						T_data.Data.LongData.Buffer[len++] = '\n';
						SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
					}
					else
						SendNStringToUart1(_NULL_STR, _NULL_STR_LEN);
				}
				else
					SendNStringToUart1(_ERROR_ENTER, _ERROR_ENTER_LEN);
				break;
			case FTM_ENTER:
				ComBlockEventFlag.bit.FTM_mode_flag = 1;
				FTM_Display();
				SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				break;
			case FTM_EXIT:
				if(pRxDataPtr[4] == '=')
				{	
					ComBlockEventFlag.bit.FTM_mode_flag = 0;
					Factory.all = 0;
					UpdateDisplay();
					if(Uart1LogOn_Fram != 0xFF) //초기 값은 0xFF 이므로 1로 비교해야 함...
						Com1.bit.Uart1LogOn = Uart1LogOn_Fram;
					else
						Com1.bit.Uart1LogOn = 0;
					if(pRxDataPtr[5] == '0')
					{
						Dec_Counter_H = Dec_Counter_L = 0;
						Dec_Counter_H_Fram = Dec_Counter_L_Fram = 0;
						SAVED_COUNTER_Fram = 1;
						SENT_COUNTER_Fram = 1;
						//ComMinCntOffset_Fram = 0xFFFF;  // 고민해야 할 코드..
					}
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				break;      

			case FTM_VERSION:
				if(pRxDataPtr[4]=='=')
				{	
					T_data.Data.LongData.Buffer[len++] = ((_SW_VERSION_HEX_>>8) & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = ((_SW_VERSION_HEX_>>4) & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = (_SW_VERSION_HEX_ & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = '_';
#ifdef CUSTOMER_DAE_SUNG					
					T_data.Data.LongData.Buffer[len++] = 'D';
					T_data.Data.LongData.Buffer[len++] = 'S';
#elif defined CUSTOMER_DAE_HAN
					T_data.Data.LongData.Buffer[len++] = 'D';
					T_data.Data.LongData.Buffer[len++] = 'H';
#elif defined CUSTOMER_G_TECH
					T_data.Data.LongData.Buffer[len++] = 'G';
					T_data.Data.LongData.Buffer[len++] = 'T';
#endif
					T_data.Data.LongData.Buffer[len++] = '\r';
					T_data.Data.LongData.Buffer[len++] = '\n';
					if(pRxDataPtr[5] >= '1')
					{
						strcpy((char*)&T_data.Data.LongData.Buffer[len], __DATE__); 
						len += my_strlen(__DATE__);
						T_data.Data.LongData.Buffer[len++] = '\r';
						T_data.Data.LongData.Buffer[len++] = '\n';
					}
					if(pRxDataPtr[5] >= '2')
					{
						tempBcd = crc16HW((uint8_t*)APP_START_ADDRESS, APP_END_ADDRESS - APP_START_ADDRESS  + 1);

						Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], tempBcd, 0);
						len += 4;
						T_data.Data.LongData.Buffer[len++] = '\r';
						T_data.Data.LongData.Buffer[len++] = '\n';
					}
					SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
				}
				break;
#ifdef FEATURE_LOG_SAVE
			case FTM_GET_LOG:
				Send_LogData();
				break;
			case FTM_GET_GAS_DATA:
				Send_GasData();
				break;
#endif
			case FTM_BYPASS_TO_MODEM:
#ifdef FEATURE_UART1_SPEED_4800_BPS
				if(!Com2.bit.UartSpeedMatchingWithModem)
					SendNStringToUart1(BaudRateStrTbl[UartBaudRate], BPS_STRING_LEN);
				else	
#endif
				if(pRxDataPtr[4]=='=')
				{
					Com1.bit.Bypass2Modem = pRxDataPtr[5]-'0';
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4]=='?')
					FTM_OnOff_Response(Com1.bit.Bypass2Modem);
				break;
				
			case FTM_COLD_RESET:
				Save_Config();
				PMMCTL0 = PMMPW | PMMSWBOR;   // This triggers a Software BOR
//				PMMCTL0 = PMMPW | PMMSWPOR;   // This triggers a Software POR
				/*
				void ColdStart(void)
				{
				// start the code from reset, never returns
				dint();
				WDTCTL = WDTPW | WDTHOLD;   
				asm ("push &0xfffe");
				asm ("ret");                                                           // return from function does a reset (redundant)
				}
				*/
				break;
#ifdef FEATURE_NCDP_SET_COMMAND
			case FTM_NCDP_RW:
				if(pRxDataPtr[4]=='=')
				{
					strcpy(Nb_NCDP_Fram, (char*)(pRxDataPtr+5));
					*(uint8_t*)CIMI_INFO = 0xFF;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4]=='?')
				{
					if(Nb_NCDP_Fram[0] == 0xFF || Nb_NCDP_Fram[0] == '0')
						SendStringToUart1(_DEFAUTL_NCDP_ADDRESS);
					else
						SendStringToUart1(Nb_NCDP_Fram);
				}
				break;
#endif
#ifdef FEATURE_UART0_LOG_SEND_ON_UART1
			case FTM_MODEM_LOG_ON:
#ifdef FEATURE_UART1_SPEED_4800_BPS
				if(!Com2.bit.UartSpeedMatchingWithModem)
					SendNStringToUart1(BaudRateStrTbl[UartBaudRate], BPS_STRING_LEN);
				else	
#endif
				if(pRxDataPtr[4]=='=')
				{
					Uart1LogOn_Fram = pRxDataPtr[5]-'0';
					if(Uart1LogOn_Fram == 0x01)
						Com1.bit.Uart1LogOn = 1;
					else
						Com1.bit.Uart1LogOn = 0;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4]=='?')
					FTM_OnOff_Response(Com1.bit.Uart1LogOn);
				break;
#endif
			case FTM_METER_VALUE_DISPLAY:
				if(pRxDataPtr[4]=='=')
				{
					Com3.bit.MeterValueDisplay = pRxDataPtr[5]-'0';
#ifdef FEATURE_METERE_DISPLAY_SAVE
					MeterDisplay_Fram = Com3.bit.MeterValueDisplay;
#endif
					SendNStringToUart1(_OK_ENTER, 4);
					if(Com3.bit.MeterValueDisplay)
					{
						Com2.bit.SubLcdOffset = 0;
						MeterValueDisplayLCD();
						UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_SHOW);	
					}
					else
						FTM_Display();
				}
				else if(pRxDataPtr[4]=='?')
					FTM_OnOff_Response(Com3.bit.MeterValueDisplay);
				break;

			case	FTM_UART1_BUFFER_EXTEND:
				if(pRxDataPtr[4]=='=')
				{	
					Com3.bit.Uart1BufExtend = pRxDataPtr[5] - '0';
					SendNStringToUart1(_OK_ENTER, 4);
				}
				break;
				
			case FTM_DVT_QE_TEST:			//For your convinenced test,  you can set 7199, then at least in 6 min, gas leak is going to be alarmed.
				if(pRxDataPtr[4]=='=')
				{
					if(pRxDataPtr[5]=='0')
					{
						UnusedTimeMin = DEF_CONVERT_72HOUR_TO_MINUTE;
						req_ok = 1;
					}
					else if(pRxDataPtr[5]=='1')
					{
						ContinueUsingTimeMin = DEF_720_HOUR_MIN_CNT;
						req_ok = 1;
					}
#ifdef FEATURE_DEVICE_FOTA_UPDATE					
					else if(pRxDataPtr[5]=='2')
					{
						ComWaitSig.bit.Ready_DevoceFotaReport = 1;
						req_ok = 1;
					}
#endif
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER   	
					else if(pRxDataPtr[5]=='3')
					{	
						ComWaitSig.bit.Ready_NetworkParameter = 1;
						req_ok = 1;
					}
#endif	
#ifdef FEATURE_SUPPORT_LC_SENSOR
					else if(pRxDataPtr[5]=='4')
					{	
						*(uint8_t*)ESICALINITCOMPLETE_INFO = 0xFF;
						EsiCalState = SENSOR_NOT_CONNECTED_STATE;
						req_ok = 1;
					}
#endif
#ifdef FEATURE_DEVICE_FOTA_UPDATE
					else if(pRxDataPtr[5] == '5' && pRxDataPtr[6] == ',') // AG+U=5,9  --> DEVICE_FOTA_STATUS_DOWNLOAD_COMPLETE = 9
					{ 
						*(Device_FOTA_Status_Type*)FOTA_STATUS_ADDRESS = (Device_FOTA_Status_Type)(pRxDataPtr[7]-'0');
						req_ok = 1;						
					}
					else if(pRxDataPtr[5] == '6' && pRxDataPtr[6] == ',')
					{ 
						*(Device_FOTA_Result_Type*)FOTA_RESULT_ADDRESS = (Device_FOTA_Result_Type)(pRxDataPtr[7]-'0');
						req_ok = 1;						
					}
#endif
					if(req_ok)
						SendNStringToUart1(_OK_ENTER, 4);
				}
				break;
#ifdef FEATURE_INSTANT_FLOW_SPEED_LOG_ON_UART1
			case FTM_INSTANT_FLOW_SPEED_ON_UART:
				if(pRxDataPtr[4]=='=')
				{
					Com2.bit.InstantFlowSpeedLogOn = pRxDataPtr[5] - '0';
					if(Com2.bit.InstantFlowSpeedLogOn)
					{	
						Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], InstantFlowSpeedLiterPerHour, 1);
						len += 4;
						T_data.Data.LongData.Buffer[len++]= '\r';
						T_data.Data.LongData.Buffer[len++]= '\n';
						strcpy((char*)&T_data.Data.LongData.Buffer[len], _OK_ENTER);
						len += 4;
						SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
					}
					else
						SendNStringToUart1(_OK_ENTER, 4);
				}
				break;
#endif

#ifdef FEATURE_FLOW_TEST_SIMULATOR
			case FTM_FLOW_SIMULATION:	// 3600 l/h ==> 1 l/s
				if(pRxDataPtr[4]=='=')
				{	
					buf_cnt= 5;
					InputValueLiterPerHour = 0;
					while(pRxDataPtr[buf_cnt] >= '0' && pRxDataPtr[buf_cnt]<= '9')
					{
						InputValueLiterPerHour *= 10;
						InputValueLiterPerHour += pRxDataPtr[buf_cnt] - '0';
						buf_cnt++;
					}
					if(InputValueLiterPerHour > 0)
					{
						FlowSimulationTime = 3600;
						FlowSimulationTime <<= 12;
						FlowSimulationTime *= CalGearTblNumerator[CalGearIndex];
						FlowSimulationTime /= CalGearTblDenominator[CalGearIndex];
						FlowSimulationTime /= InputValueLiterPerHour;

						FlowSimulationTimeOverFlow = FlowSimulationTime >>16;
						FlowSimulationTimeFraction = FlowSimulationTime & 0xFFFF;
						FlowSimulationTimeOverFlowCnt = FlowSimulationTimeOverFlow;
						Com2.bit.SimuationModeWaitFraction = 0;
						PluseGapTimeOverFlowCnt = 0;
						if(FlowSimulationTimeOverFlow)
							TA2CCR0= TA2R;  // 16초 후에 동작...
						else
							TA2CCR0= TA2R + FlowSimulationTimeFraction; 
						TA2CCTL0= CCIE;
					}
					else
						TA2CCTL0= 0;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				break;
#endif
			case FTM_METER_SAVE_PERIOD_SETTING:
				if(pRxDataPtr[4]=='=')
				{	
					Save_Interval_MIN = DecimalString2Hex(&pRxDataPtr[5]);
					*(uint16_t*)READ_INTTERVAL_INFO = Save_Interval_MIN;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4]=='?')
				{
					Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], Save_Interval_MIN, 1);
					len += 4;
					T_data.Data.LongData.Buffer[len++] = ',';
					Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], Save_Interval_MIN_Counter, 1);
					len += 4;
					T_data.Data.LongData.Buffer[len++] = '\r';
					T_data.Data.LongData.Buffer[len++] = '\n';
					SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
				}
				break;
			case FTM_METER_COM_PERIOD_SETTING:
				if(pRxDataPtr[4]=='=')
				{	
					Com_inertval_MIN = DecimalString2Hex(&pRxDataPtr[5]);
					*(uint16_t*)COM_INTTERVAL_INFO = Com_inertval_MIN;
					pData_s= my_strstr((char*)pRxDataPtr+6,",");
					if(pData_s)
					{
						pData_s++;
						Com_inertval_MIN_Counter = DecimalString2Hex((uint8_t*)pData_s);
						if(Com.bit.TimeDataReceived)
						{
							tempBcd = ConvertRTC2Minute();
							tempBcd += ONE_DAY_MINUETE;
							ComMinCntOffset_Fram = (tempBcd - Com_inertval_MIN_Counter) % Com_inertval_MIN;
						}
					}
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4]=='?')
				{
					Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], Com_inertval_MIN, 1);
					len += 4;
					T_data.Data.LongData.Buffer[len++] = ',';
					Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], Com_inertval_MIN_Counter, 1);
					len += 4;
					T_data.Data.LongData.Buffer[len++] = '\r';
					T_data.Data.LongData.Buffer[len++] = '\n';
					SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
				}
				break;	

			case FTM_METER_FLOW_SETTING:
				if(pRxDataPtr[4]=='=')
				{	
					pData_s =(char*)&pRxDataPtr[5];
					pData_e= my_strstr(pData_s+1,".");
					if(pData_e)
					{
						*pData_e = *(pData_e -1); // . 은 앞자리 숫자로 변경한다..
						len = pData_e - pData_s - 1; // . 앞자리 숫자 앞 까지 만 구한다..
						Dec_Counter_H = 0;
						while(len--)
						{
							Dec_Counter_H<<=4;
							Dec_Counter_H |= *pData_s - '0';
							pData_s++;
						}
						pData_s = pData_e;
						len = my_strlen(pData_s) -2; // \r\n은 빼준다..
						Dec_Counter_L = 0;
						for(buf_cnt = 0; buf_cnt < 4; buf_cnt++)
						{
							Dec_Counter_L<<=4;
							if(buf_cnt <  len)
							{
								Dec_Counter_L |= *pData_s - '0';
								pData_s++;
							}
						}
					}
					else
					{
						len= my_strlen(pData_s) - 3; // Lower 1 Digit \r\n은 빼준다..
						Dec_Counter_H = 0;
						while(len--)
						{
							Dec_Counter_H<<=4;
							Dec_Counter_H |= *pData_s - '0';
							pData_s++;
						}  
						Dec_Counter_L = *pData_s - '0';
						Dec_Counter_L <<= 12;
					}
					Dec_Counter_H_Fram = Dec_Counter_H;
					Dec_Counter_L_Fram = Dec_Counter_L;
#ifdef FEATURE_SUPPORT_REED_SWITCH
					InitialForwardStateCnt();
#endif
#ifdef FEATURE_SUPPORT_LC_SENSOR
					LCInitialForwardStateCnt();
#endif
					GearRotationNum = GEAR_ROTATE_INITIAL_NUM;
					
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4]=='?')
				{
					if(Dec_Counter_H)
					{	
						Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], Dec_Counter_H, 0);
						len += 4;
					}
					T_data.Data.LongData.Buffer[len++] = (Dec_Counter_L>>12) + '0';
					T_data.Data.LongData.Buffer[len++] = '.';
					T_data.Data.LongData.Buffer[len++] = ((Dec_Counter_L>>8) & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = ((Dec_Counter_L>>4) & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = (Dec_Counter_L & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = '\r';
					T_data.Data.LongData.Buffer[len++] = '\n';
					SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
				}
				break;
				
			case FTM_SERVICE_CODE:
				if(pRxDataPtr[4]=='=')
				{
					pData_e = my_strstr((char*)pRxDataPtr+5, "\r");
					len = (uint8_t*)pData_e - pRxDataPtr;
					pRxDataPtr[len] = 0;
					strcpy(ServiceCode_Fram, (char*)pRxDataPtr+5);
					*(uint8_t*)CIMI_INFO = 0xFF;
					SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
				}
				else if(pRxDataPtr[4]=='?')
				{
					if(ServiceCode_Fram[0] == 0xFF || ServiceCode_Fram[0] == '0')
						SendStringToUart1("GAMR\r\n");
					else
						SendStringToUart1(ServiceCode_Fram);
				}
				break;
			case FTM_UART_BAUD_RATE:
				if(pRxDataPtr[4]=='=')
					FTM_Uart_BaudRate_Change(pRxDataPtr);
				break;

			case FTM_KGS_CERTIFICATION_VERSION:
				if(pRxDataPtr[4]=='=')
				{
					Com3.bit.KgsCertificationVersion = pRxDataPtr[5]-'0';
					KgsCertificationVersion_Fram = Com3.bit.KgsCertificationVersion;
					SendNStringToUart1(_OK_ENTER, 4);
				}
				else if(pRxDataPtr[4]=='?')
					FTM_OnOff_Response(Com3.bit.KgsCertificationVersion);
				break;

			case FTM_USED_ALARM:
				if(pRxDataPtr[4]=='=')
				{	
					pData_s= strtok((char*)&pRxDataPtr[5],",");
					if(pData_s)
					{
						Leak_Alarm_Speed_LiterPerHour = DecimalString2Hex((uint8_t*)pData_s);
						*(uint16_t*)LEAK_ALARM_SPEED_LITERPERHOUR_INFO = Leak_Alarm_Speed_LiterPerHour;
						pData_s = strtok(NULL, ",");
						if(pData_s)
						{
#ifdef CUSTOMER_G_TECH
							Leak_Alarm_Speed_LiterPerHour = DecimalString2Hex((uint8_t*)pData_s);
							*(uint16_t*)LEAK_ALARM_ACCUMULATED_LITER_INFO = Leak_Alarm_Accumulated_Liter;
#elif (defined CUSTOMER_DAE_SUNG || defined 	CUSTOMER_DAE_HAN)
							Leak_Alarm_Rotate_Cnt = DecimalString2Hex((uint8_t*)pData_s);
							*(uint16_t*)LEAK_ALARM_ROTATE_CNT_INFO = Leak_Alarm_Rotate_Cnt;
#endif
#ifdef FEATURE_USING_LEAK_TIME_DETECT
							pData_s = strtok(NULL, ",");
							if(pData_s)
							{
								LeakFlowMeasureTimeLimit = DecimalString2Hex((uint8_t*)pData_s);
								*(uint8_t*)LEAK_FLOW_MEASURE_TIMELIMIT_INFO = LeakFlowMeasureTimeLimit;
							}
#endif							
						}
						SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
					}
				}
				else if(pRxDataPtr[4]=='?')
				{
					tempBcd = Hex2Bcd16(Leak_Alarm_Speed_LiterPerHour);
					T_data.Data.LongData.Buffer[len++] = ((tempBcd>>4) & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = (tempBcd & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = ',';
#ifdef CUSTOMER_G_TECH					
					tempBcd = Hex2Bcd16(Leak_Alarm_Accumulated_Liter);
					T_data.Data.LongData.Buffer[len++] = ((tempBcd>>4) & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = (tempBcd & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = ',';
#elif (defined CUSTOMER_DAE_SUNG || defined 	CUSTOMER_DAE_HAN)
					tempBcd = Hex2Bcd16(Leak_Alarm_Rotate_Cnt);
					T_data.Data.LongData.Buffer[len++] = ((tempBcd>>4) & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = (tempBcd & 0x0F) + '0';
#endif
#ifdef FEATURE_USING_LEAK_TIME_DETECT
					tempBcd = Hex2Bcd16(LeakFlowMeasureTimeLimit);
					T_data.Data.LongData.Buffer[len++] = ',';
					T_data.Data.LongData.Buffer[len++] = ((tempBcd>>4) & 0x0F) + '0';
					T_data.Data.LongData.Buffer[len++] = (tempBcd & 0x0F) + '0';
#endif					
					T_data.Data.LongData.Buffer[len++] = '\r';
					T_data.Data.LongData.Buffer[len++] = '\n';
					SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
				}
				break;

			case FTM_PULSE_OUT_TEST:
				if(pRxDataPtr[4]=='=')
				{
					Factory.PulseOutTest = pRxDataPtr[5]-'0';
					SendNStringToUart1(_OK_ENTER, 4);
				}
				else if(pRxDataPtr[4]=='?')
					FTM_OnOff_Response(Factory.PulseOutTest);
				break;

#ifdef FEATURE_SUPPORT_LC_SENSOR
			case FTM_LC_SENSOR_DATA:
				if(pRxDataPtr[4]=='=')
				{
					pData_s= strtok((char*)&pRxDataPtr[5],",");
					while(pData_s != NULL)
					{
						*((uint16_t*)ESIOSC_INFO + len) = String2Hex(pData_s);
						len++;
						pData_s = strtok(NULL, ",");
					}
					if(len >= ESI_BACKUP_REG_CNT)
					{
						*(uint8_t*)ESICALINITCOMPLETE_INFO = 1;
						SendNStringToUart1(_OK_ENTER, _OK_ENTER_LEN);
					}
					else
						SendNStringToUart1(_ERROR_ENTER, _ERROR_ENTER_LEN);
				}
				else if(pRxDataPtr[4]=='?')
				{
					if(*(uint8_t*)ESICALINITCOMPLETE_INFO == 1)
					{	
						for(index = 0; index < ESI_BACKUP_REG_CNT; index++)
						{
							Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], *((uint16_t*)ESIOSC_INFO + index), 0);
							len += 4;
							T_data.Data.LongData.Buffer[len++] = ',';
						}
						len--;
						T_data.Data.LongData.Buffer[len++] = '\r';
						T_data.Data.LongData.Buffer[len++] = '\n';
						SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
					}
					else
						SendNStringToUart1(_ERROR_ENTER, _ERROR_ENTER_LEN);
				}
				break;
#endif				
			 case FTM_STUCK_TEST:
		 		while(1);
				break;

			default:
				SendNStringToUart1(_ERROR_ENTER, _ERROR_ENTER_LEN);
				break;
		}
	}
	else if(!Com1.bit.Bypass2Modem)
		SendNStringToUart1(_ERROR_ENTER, _ERROR_ENTER_LEN);
}

void FTM_Uart_BaudRate_Change(uint8_t* pRxDataPtr)
{
#if 0
	if(pRxDataPtr[5] == '4' && pRxDataPtr[6] == '6')
	{
#ifdef FEATURE_UART1_SPEED_4800_BPS
		Com2.bit.UartSpeedMatchingWithModem = 1;
#endif
		UartBaudRate = UART_BAUD_406800BPS;
		SendNStringToUart1(BaudRateStrTbl[UartBaudRate], BPS_STRING_LEN);
		SendNStringToUart0("AT+NATSPEED=460800,30,0,2\r\n", 27, 0);
		__delay_cycles(WAIT_BAUDRATE_CHANGE);

		Clock_Setting_8Mhz();
		UCA1CTLW0 = (UCSWRST |UCSSEL__SMCLK);
		UCA1BRW = 17;
		UCA1MCTLW = 0x4A00;
		
		UCA0CTLW0 = (UCSWRST |UCSSEL__SMCLK);
		UCA0BRW = 17;
		UCA0MCTLW = 0x4A00;
	}
	else if(pRxDataPtr[5] == '2' && pRxDataPtr[6] == '3')
	{
#ifdef FEATURE_UART1_SPEED_4800_BPS
		Com2.bit.UartSpeedMatchingWithModem = 1;
#endif
		UartBaudRate = UART_BAUD_230400BPS;
		SendNStringToUart1(BaudRateStrTbl[UartBaudRate], BPS_STRING_LEN);
		SendNStringToUart0("AT+NATSPEED=230400,30,0,2\r\n", 27, 0);
		__delay_cycles(WAIT_BAUDRATE_CHANGE);

		Clock_Setting_8Mhz();
		UCA1CTLW0 = (UCSWRST|UCSSEL__SMCLK);
		UCA1BRW = 2;
		UCA1MCTLW = 0xBB21;

		UCA0CTLW0 = (UCSWRST|UCSSEL__SMCLK);
		UCA0BRW = 2;
		UCA0MCTLW = 0xBB21;
	}
	else 
#endif			
	if(pRxDataPtr[5] == '1' && pRxDataPtr[6] == '1')
	{
#ifdef FEATURE_UART1_SPEED_4800_BPS
		Com2.bit.UartSpeedMatchingWithModem = 1;
#endif
		UartBaudRate = UART_BAUD_115200BPS;
		SendNStringToUart1(BaudRateStrTbl[UartBaudRate], BPS_STRING_LEN);
		SendNStringToUart0("AT+NATSPEED=115200,30,0,2\r\n", 27, 0);
		__delay_cycles(WAIT_BAUDRATE_CHANGE);

		Clock_Setting_8Mhz();

		UCA1CTLW0 = (UCSWRST |UCSSEL__SMCLK);
		UCA1BRW = 4;
		UCA1MCTLW =  0x5551; //8000000/115200 = 69.4444, 69.4444 / 16 = 4.34 ,	UCBR = 4, UCBRF = 0.34*16 = 5, UCBRS = 0.4444 = 0x55

		UCA0CTLW0 = (UCSWRST |UCSSEL__SMCLK);
		UCA0BRW = 4;
		UCA0MCTLW = 0x5551;
//		SendNStringToUart0("AT\r\n", 4, 0);
	}
	else if(pRxDataPtr[5] == '9')
	{
#ifdef FEATURE_UART1_SPEED_4800_BPS
		Com2.bit.UartSpeedMatchingWithModem = 1;
#endif
		UartBaudRate = UART_BAUD_9600BPS;
		SendNStringToUart1(BaudRateStrTbl[UartBaudRate], BPS_STRING_LEN);
#ifdef FEATURE_MODULE_BAUD_RATE_UPGRADE	
		SendNStringToUart0("AT+NATSPEED=9600,30,0,2\r\n", 27, 0);
#endif
		__delay_cycles(2*WAIT_BAUDRATE_CHANGE);
		Clock_Setting_1Mhz();
		UCA1CTLW0 = (UCSWRST|UCSSEL__ACLK);
		UCA1BRW = ACLK_9600_BRW;
		UCA1MCTLW = ACLK_9600_UCBRS;
#ifdef FEATURE_MODULE_BAUD_RATE_UPGRADE
		UCA0CTLW0 = (UCSWRST|UCSSEL__ACLK);
		UCA0BRW = ACLK_9600_BRW;
		UCA0MCTLW = ACLK_9600_UCBRS;
#endif						
	}
#ifdef FEATURE_UART1_SPEED_4800_BPS
	else if(pRxDataPtr[5] == '4')
	{
		Com2.bit.UartSpeedMatchingWithModem = 1;
		UartBaudRate = UART_BAUD_4800BPS;
		SendNStringToUart1(BaudRateStrTbl[UartBaudRate], BPS_STRING_LEN);
#ifdef FEATURE_MODULE_BAUD_RATE_UPGRADE				
		SendNStringToUart0("AT+NATSPEED=4800,30,0,2\r\n", 27, 0);
#endif
		__delay_cycles(WAIT_BAUDRATE_CHANGE);
		Clock_Setting_1Mhz();
		UCA1CTLW0 = (UCSWRST|UCSSEL__ACLK);
		UCA1BRW = ACLK_4800_BRW;
		UCA1MCTLW = ACLK_4800_UCBRS;
#ifdef FEATURE_MODULE_BAUD_RATE_UPGRADE
		UCA0CTLW0 = (UCSWRST|UCSSEL__ACLK);
		UCA0BRW = ACLK_4800_BRW;
		UCA0MCTLW = ACLK_4800_UCBRS;
#endif
	}
#endif	
	UCA1CTLW0 &= ~UCSWRST;
	UCA1IFG = 0;
	UCA1IE |= UCRXIE;
	UCA0CTLW0 &= ~UCSWRST;
	UCA0IFG = 0;
	UCA0IE |= UCRXIE;
}

void FTM_KeyEvent_Response(void)
{
	if(FastEvent.bit.ReturnButton)
	{
		FastEvent.bit.ReturnButton = 0;
		SendNStringToUart1(string_ret_key_ok, 2);
		if(Factory.button)
			DI4_MEM |= CHAR_0;
	}
#ifdef FEATURE_PRO_DIG_INC_KEY_SUPPORT		
	if(Key.bit.ProKeyPressConfirmed)
	{	
		Key.bit.ProKeyPressConfirmed = 0;
		SendNStringToUart1(string_pro_key_ok, 2);
		if(Factory.button)
			DI5_MEM |= CHAR_0;
	}
	if(Key.bit.DigKeyPressConfirmed)
	{
		Key.bit.DigKeyPressConfirmed = 0;
		SendNStringToUart1(string_dig_key_ok, 2);
		if(Factory.button)
			DI6_MEM |= CHAR_0;
	}
	if(Key.bit.IncKeyPressConfirmed)
	{	
		Key.bit.IncKeyPressConfirmed = 0;
		SendNStringToUart1(string_inc_key_ok, 2);
		if(Factory.button)
			DI7_MEM |= CHAR_0;				
	}
	
	else if(DevTestState.lcd_all_on)
	{	
		DevTestState.lcd_all_on = 0;
		FTM_Display();
		if(Stflag.bit.Conti_Buzzer)
			Buzzer_Stop();
		CLR_LED;
		CLR_BUZZER;
	}
	else if(Factory.PulseOutTest)
		Factory.PulseOutTest = 0;
#endif
}

void FTM_Display(void)
{	
	LCDCMEMCTL = LCDCLRM; 		// Clear LCD memory
	DI1_MEM = (ICON_SET |CHAR1_A);
	DisplayFwVersion();
	if(Com3.bit.Uart1_On)
		ICON_COMM_MEM |= ICON_COMM;
	UpdateSubLcdMemDataRange(DI2_MEM_DIG, DI7_MEM_DIG, LCD_DOT_HIDE);
	ICON_DOT_MEM &= ~ICON_DOT_HIGH;
	Battary_Check_Update_Status	();
}

void FTM_Resut_Display(void)
{
	uint16_t tempBcd;
	uint8_t len = 0;
	if(Factory.lcd)
	{
		Factory.lcd = 0;
		LCDM2 = LCDM3 = LCDM4 = LCDM5 = LCDM6 = LCDM7 = LCDM13 = LCDM14 = LCDM17 = 0xFF;
		DevTestState.lcd_all_on = 1;
	}
	if(Factory.batt)
	{
		if(Com.bit.BattaryUpdateStatus)
		{
			Battary_Check_Update_Status();
			Factory.batt = 0;
			tempBcd = Hex2Bcd16(Battery.Voltage);
			T_data.Data.LongData.Buffer[len++] = ((tempBcd>>8) & 0x0F) + '0';
			T_data.Data.LongData.Buffer[len++] = '.';
			T_data.Data.LongData.Buffer[len++] = ((tempBcd>>4) & 0x0F) + '0';
			T_data.Data.LongData.Buffer[len++] = (tempBcd & 0x0F) +'0';
			T_data.Data.LongData.Buffer[len++] = '\r';
			T_data.Data.LongData.Buffer[len++] = '\n';
			SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
		}
	}
#ifdef FEATURE_PRESSURE_SENSOR
	if(Factory.pressure)
	{
		if(!Pressure_Status)
		{
			Factory.pressure = 0;

			Uint16Hex2StringChar(&T_data.Data.LongData.Buffer[len], Pressure.Counter, 1);
			len += 4;
			T_data.Data.LongData.Buffer[len++] = '\r';
			T_data.Data.LongData.Buffer[len++] = '\n';
			SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, len);
		}
	}
#endif

	if(Factory.flow)
	{	
#ifdef FEATURE_SUPPORT_REED_SWITCH
		if((Stflag.bit.Pulse0_Capture != DevTestState.Pulse0_state))
		{
			DevTestState.Pulse0_OK = 1;
			ICON_DOT_MEM |= ICON_DOT_HIGH;
		}
		if((Stflag.bit.Pulse1_Capture != DevTestState.Pulse1_state))
		{
			DevTestState.Pulse1_OK = 1;
			ICON_DOT_MEM |= ICON_DOT_LOW;
		}
		if(DevTestState.Pulse0_OK && DevTestState.Pulse1_OK)
		{
			Factory.flow = 0;
			SendNStringToUart1(string_flow_ok, 2);
		}
#endif		
#ifdef FEATURE_SUPPORT_LC_SENSOR	
		if(EsiCalState >= SET_DAC_WAIT_STATE)
		{
			Factory.flow = 0;
			SendNStringToUart1(string_flow_ok, 2);
		}
#endif		
	}
	if(Factory.flow_led_test_temp)
	{
		if(!(Stflag.bit.Pulse0_Capture || Stflag.bit.Pulse1_Capture))
		{
			ICON_S1TOS8_MEM |= ICON_FLOW;
			Buzzer_Infinite();
			SET_LED;
		}
		else if(Stflag.bit.Pulse0_Capture && Stflag.bit.Pulse1_Capture)
		{	
			ICON_S1TOS8_MEM &= ~ICON_FLOW;
			Buzzer_Stop();
		}
	}
#ifdef FEATURE_INJUSTICE_USE_CHECK
	if(Factory.cheat)
	{
		if(!READ_MAGNET_CHK)
		{
			Factory.cheat = 0;
			SendNStringToUart1(string_cheat_ok, 2);
		}
	}
#endif	
}


void FTM_OnOff_Response(uint8_t onoff)
{
	if(onoff)
		strcpy((char*)&T_data.Data.LongData.Buffer, ON_OK_STR); 				
	else
		strcpy((char*)&T_data.Data.LongData.Buffer, OFF_OK_STR);
	SendNStringToUart1((char*)&T_data.Data.LongData.Buffer, 7);

}

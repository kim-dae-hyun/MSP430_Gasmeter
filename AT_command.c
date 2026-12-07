#include "Cust_lgit_target.h"
#include <msp430.h>
#include <string.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "UUID_generate\uuid.h"
#include "Meter_Unit.h"
#include "AT_command.h"
#include "Buzzer.h"
#include "Util.h"
#include "Memory.h"
#include "Key.h"
#include "Util.h"
#include "Uart.h"
#include "Factory.h"
#include "FotaAddressDef.h"
#include "Meter_function.h"
#include "Timer.h"
#include "InfoMemory.h"
#include "Rtc.h"
#include "esiConfig.h"

//#define FEATURE_OMMIT_UUID	

//#define FEATURE_DEVICE_FOTA_DEBUG

const char	_OK[]="OK";
const char _ERROR[]="ERROR";

const char	_AT_RFPOWER_STR[]=	"AT+NUESTATS\r\n";
#define 	_AT_RFPOWER_STR_LEN					13

#ifdef FEATURE_RF_POWER_SIMPLE_COMMAND
const char	_AT_RFPOWER_SIMPLE_STR[]=	"AT+NUESTATS=CELL\r\n";
#define 	_AT_RFPOWER_SIMPLE_STR_LEN					18
#endif
const char	_AT_NBAND_STR[]= "AT+NBAND=5\r\n";
#define 	_AT_NBAND_STR_LEN					12

const char	_AT_STR[]= "AT\r\n";
#define 	_AT_STR_LEN					4

const char	_AT_BIPST_STR[]= "AT+MBIPST?\r\n";
#define 	_AT_BIPST_STR_LEN				12

const char	_BIPST_RSP_STR[]= "+MBIPST:";
#define 	_BIPST_RSP_STR_LEN				8


const char	_AT_CFUN0_STR[]= "AT+CFUN=0\r\n";                     //Protocol Stack Reset
#define 	_AT_CFUN0_STR_LEN					11

const char	_AT_CFUN1_STR[]= "AT+CFUN=1\r\n";                     //Protocol Stack Reset
#define 	_AT_CFUN1_STR_LEN					11


const char	_AT_NBR_STR[]= "AT+NRB\r\n";                          //SW Reset    // 
#define 	_AT_NBR_STR_LEN					8			

const char	_AT_CIMI_STR[]= "AT+CIMI\r\n";                         //IMSI 읽기 Device ID로 사용됨
#define 	_AT_CIMI_STR_LEN					9

const char	 _LGU_CIMI_RSP_STR[]= "45006";
const char	 _TEST_CIMI_RSP_STR[]= "00101";
#define 	_CIMI_RSP_STR_LEN					5



const char	 _AT_NCCID_STR[]= "AT+NCCID\r\n";                    //USIM의 ICCID 읽기 EndPoint 파라미터로 사용됨
#define 	_AT_NCCID_RSP_STR_LEN					10

const char	 _NCCID_RSP_STR[]= "+NCCID:";
#define 	_NCCID_RSP_STR_LEN					7


const char	 _AT_NCDP_STR[]= "AT+NCDP=";
#define 	_AT_NCDP_STR_LEN					9


#ifdef FEATURE_GET_CEREG_CELLID					
const char _AT_SET_CEREG_STR[]= "AT+CEREG=2\r\n";
#else
const char _AT_SET_CEREG_STR[]= "AT+CEREG=1\r\n";
#endif
#define 	_AT_SET_CEREG_STR_LEN					12

const char _AT_Q_CEREG_STR[]= "AT+CEREG?\r\n"; 
#define 	_AT_Q_CEREG_STR_LEN					11

const char _AT_GET_CCLK_STR[]= "AT+CCLK?\r\n"; 
#define 	_AT_GET_CCLK_STR_LEN					10


const char _AT_MLWEPNS_STR[]= "AT+MLWEPNS=";                        //EndPoint 설정
#define 	_AT_MLWEPNS_STR_LEN					11

const char _AT_MBOOTSTRAPMODE_STR[]= "AT+MBOOTSTRAPMODE=1\r\n";              //BootStrap 모드 설정
#define 	_AT_MBOOTSTRAPMODE_STR_LEN					21

const char _AT_CELL_RESELECTION_MODE_STR[]= "AT+NCONFIG=CELL_RESELECTION,TRUE\r\n";              //reselection 모드 설정
#define 	_AT_CELL_RESELECTION_MODE_STR_LEN					34


const char _AT_MLWGOBOOTSTRAP_STR[]= "AT+MLWGOBOOTSTRAP=1\r\n";
#define 	_AT_MLWGOBOOTSTRAP_STR_LEN					21

const char _AT_MLWSREGIND_STR[]= "AT+MLWSREGIND=0\r\n";
#define 	_AT_MLWSREGIND_STR_LEN					17

#ifdef FEATURE_MLWDEREG_EVERY_SENDING
const char _AT_MLWDEREG_REQ_STR[]="AT+MLWSREGIND=1\r\n";
#define 	_AT_MLWDEREG_REQ_STR_LEN					17	
#endif
#ifdef FEATURE_SMART_MLWUPDATE			
const char _AT_MLWUPDATE_REQ_STR[]="AT+MLWSREGIND=2\r\n";
#define 	_AT_MLWUPDATE_REQ_STR_LEN					17	
#endif

const char _AT_FOTA_MODE_SET_STR[]= "AT+MLWFOTAIND=1\r\n";
#define 	_AT_FOTA_MODE_SET_STR_LEN					17

const char _AT_MODULE_FOTA_DONWLOAD_RSP_STR[]= "AT+MLWFOTAIND=2\r\n";
#define 	_AT_MODULE_FOTA_DONWLOAD_RSP_STR_LEN					17

const char _AT_MODULE_FOTA_UPDATE_RSP_STR[]= "AT+MLWFOTAIND=4\r\n";
#define 	_AT_MODULE_FOTA_UPDATE_RSP_STR_LEN					17

const char _AT_MLWULDATA_STR[]= "AT+MLWULDATA="; //13byte
#define 	_AT_MLWULDATA_STR_LEN					13

const char _AT_MLWDLDATA_STR[]= "AT+MLWDLDATA=";
#define 	_AT_MLWDLDATA_STR_LEN					13



const char _DEFAUTL_NCDP_ADDRESS[]= "106.103.250.108,5783\r\n";
//const char _DEFAUTL_NCDP_ADDRESS[]= "106.103.233.155,5783\r\n";    //개발기 서버
#define 	_DEFAUTL_NCDP_ADDRESS_LEN					22


#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
const char _AT_UDP_SOCAT_CREATE_STR[]= "AT+NSOCR=DGRAM,17,1024,0\r\n";
#define 	_AT_UDP_SOCAT_CREATE_STR_LEN					26


const char _AT_UDP_SEND_DATA_STR[]= "AT+NSOST=";
#define 	_AT_UDP_SEND_DATA_STR_LEN					9


const char _AT_UDP_SOCAT_CLOSE_STR[]= "AT+NSOCL=";
#define 	_AT_UDP_SOCAT_CLOSE_STR_LEN					9

const char _DEFAUTL_UDP_ADDRESS[]= "10.120.182.10,50000,";
#define 	_DEFAUTL_UDP_ADDRESS_LEN					20

static char socket_id_str[SOCKET_ID_BUFF_SIZE];
static uint8_t socket_id_len;
#endif

#ifdef FEATURE_NCSEARFCN_RECOVER_SUPPORT
const char _AT_NCSEARFCN_STR[]= "AT+NCSEARFCN\r\n";
#define 	_AT_NCSEARFCN_STR_LEN					14
#endif

const char _AT_BIP_DISABLE_STR[]="AT+NCONFIG=ENABLE_BIP,FALSE\r\n";
#define 	_AT_BIP_DISABLE_LEN					29


#ifdef FEATURE_ENCRYPTION_SUPPORT
const char _AT_UICC_POWER_MODE_STR[]="AT+NUICC=";
#define _AT_UICC_POWER_MODE_STR_LEN	9

const char _AT_CSIM_STR[]= "AT+CSIM=";
#define 	_AT_CSIM_STR_LEN					8

const char _CSIM_OK[]="9000";


const char _AT_CSIM_SELECT_COMMAND[]= "32,00A404000AA000000251402828000100\r\n";
#define _AT_CSIM_SELECT_COMMAND_LEN	37

const char _CSIM_SYM_AUTH_COMMAND[]="8082000020";
#define _CSIM_SYM_AUTH_COMMAND_LEN	10


const char _CSIM_PUT_KEY_COMMAND[]="8424000030";
#define _CSIM_PUT_KEY_COMMAND_LEN	10

const char _CSIM_GCM_ENCRYPTION_COMMAND[]="8026000035";
#define _CSIM_GCM_ENCRYPTION_COMMAND_LEN	10


const char _AAD_DATA_STR[]="AADAADDATA";
#define _AAD_DATA_STR_LEN				10

#endif

void WaitBipStatusResponse(void)
{
	ICON_BAT_L0_MEM &= ~ICON_BAT_L0;
	while(1)
	{
		ICON_BAT_L0_MEM ^= ICON_BAT_L0;
		ICON_BAT_L1_MEM ^= ICON_BAT_L1;
		ICON_BAT_L2_MEM ^= ICON_BAT_L2;
		ICON_BAT_L3_MEM ^= ICON_BAT_L3;		
		ICON_BAT_L4_MEM ^= ICON_BAT_L4; 
		__delay_cycles(300000);
		if(Com1.bit.Uart0_Rx_Ind)
		{
			Com1.bit.Uart0_Rx_Ind = 0;		
			Rx_String_Parser();
			if(cus_strncmp(pRxDataArr[0], (const char*)_BIPST_RSP_STR, _BIPST_RSP_STR_LEN))
				break;
		}
	}
}


void NconfigBipDisable(void)
{
	DI1_MEM = CHAR1_u; //DS_DH
	while(1)
	{
		SendNStringToUart0(_AT_BIP_DISABLE_STR, _AT_BIP_DISABLE_LEN, 1);
		__delay_cycles(300000); //wait 0.3s
		if(Com1.bit.Uart0_Rx_Ind)
		{
			Com1.bit.Uart0_Rx_Ind = 0;		
			Rx_String_Parser();
			if(R_Status.OK && !R_Status.Data)  //Nuel OK 가 오는 경우가 있으므로 Data로 거른다..
				break;
		}
	}
	*(uint8_t *)FTM_RESULT_SAVE_INFO = FACTORY_TEST_NOT_PASSED;
}


void NbIot_MeterID_Update(void)
{
	int8_t loop;

	for(loop = 4; loop >= 0; loop--)
	{
		T_data.Basic.Mem.MeterID[loop] = (CTN_temp[2*loop] -'0')<<4; 
		T_data.Basic.Mem.MeterID[loop] |= CTN_temp[2*loop+1] -'0' ;
	}
	T_data.Basic.Mem.MeterID[5] = (CTN_temp[10] -'0') <<4; 
	T_data.Basic.Mem.MeterID[6]=0; 
	T_data.Basic.Mem.MeterID[7]=0;

	T_data.Basic.Mem.DeviceID = DEVICE_ID;
	T_data.Basic.Mem.Seq.RetryCnt=0;
	T_data.Basic.Mem.Stx= STX;
}

void NbIot_Module_Init(void)
{
	if(Com3.bit.KgsCertificationVersion)
	{	
		Com.bit.Module_Init_Success = 0;  // Fail로 처리해야 통신 동작이 안됨..
		AT_case = _AT_IDLE;
		Reg_State = REGISTERED;
		MLW_Reg_Event = MLW_STATE_OBSERVED;
		if(DispState == NORMAL_DISP_S)	// 초기화 전에 설정 상태인데 여기서 updatedisplay가 호출되면서 설정된 값이 초기화 되는 이슈로 normal 일때만 호출한다..
			UpdateDisplay();
		return;
	}

	UartComLock.bit.Uart0_Com_Lock =1;
	Com_Lock_Release_Counter = COM_LOCK_RELEASE_TIME;

	Com.bit.Module_Init_Timer = 1;
	Module_Init_Cnt = WAITING_TIME_MODULE_INIT;

	MLW_Reg_Event = MLW_STATE_INIT;//Reboot 하면 unavailable 상태로 전환한다..
	Module_Fota_MLWEvent = MODULE_FOTA_NONE_STATE;//Reboot 하면 unavailable 상태로 전환한다..
	Device_Fota_MLWEvent = DEVICE_FOTA_NONE_STATE;

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER    
	Com.bit.NetworkParameterSendTimerExpired = 1;
	Network_Parameter_Min_Counter = 0;
#endif  

	T_data.Basic.Mem.Stx= STX;  // SIM 이 없는 경우 DPLC 통신이 되게 하기 위해 
	T_data.Basic.Mem.DeviceID = DEVICE_ID; // SIM 이 없는 경우 DPLC 통신이 되게 하기 위해 

	Com.bit.DelayedSendATCmd = 1;
	DelayedSendATCmdCount = 1;
	Next_AT_Case = _AT_NUM_BOOT;   //Com1.bit.At_Tx_start = 1 is called at RTCIV_RTCRDYIFG
}

void NbIot_Module_Init_For_Fast_Boot(void)
{
	if(Com3.bit.KgsCertificationVersion)
	{	
		Com.bit.Module_Init_Success = 0;  // Fail로 처리해야 통신 동작이 안됨..	Com.bit.Module_Init_Success = 0;
		AT_case = _AT_IDLE;
		Reg_State = REGISTERED;
		MLW_Reg_Event = MLW_STATE_OBSERVED;
		if(DispState == NORMAL_DISP_S)	// 초기화 전에 설정 상태인데 여기서 updatedisplay가 호출되면서 설정된 값이 초기화 되는 이슈로 normal 일때만 호출한다..
			UpdateDisplay();
		return;
	}

	if(*(uint8_t*)CIMI_INFO != 0xFF)
        strcpy(CTN_temp, (char*)CIMI_INFO);

	Com.bit.Module_Init_Success = 1;

	UartComLock.bit.Uart0_Com_Lock =1;
	Com_Lock_Release_Counter = COM_LOCK_RELEASE_TIME;

	MLW_Reg_Event = MLW_STATE_INIT;//Reboot 하면 unavailable 상태로 전환한다..
	Module_Fota_MLWEvent = MODULE_FOTA_NONE_STATE;//Reboot 하면 unavailable 상태로 전환한다..
	Device_Fota_MLWEvent = DEVICE_FOTA_NONE_STATE;
#ifdef FEATURE_AUTOREG_SUPPORT	
	Com.bit.AutoObserveReg = 1;
#endif

	T_data.Basic.Mem.Stx= STX;  // SIM 이 없는 경우 DPLC 통신이 되게 하기 위해 
	T_data.Basic.Mem.DeviceID = DEVICE_ID; // SIM 이 없는 경우 DPLC 통신이 되게 하기 위해 

	Com.bit.DelayedSendATCmd = 1;
	DelayedSendATCmdCount = WAIT_TIME_AFTER_HW_RESET_HIGH;
	Next_AT_Case = _AT_NUM;	//초기화는 끝난 상태이므로.. _AT_NUM_BOOT 이 아닌 _AT_NUM 으로 간다..
	DI1_MEM = CHAR1_0; //DS_DH에만 해당..
}

void RF_Power_Data_Porcess(uint8_t bLogSave)
{
	uint32_t u32_temp;
	uint16_t u16_temp;
	uint16_t u16_data;
	char *pData_s;
	uint8_t loop;
	char LogBuf[40];
	uint8_t LogLen = 0;
#ifdef FEATURE_RF_POWER_SIMPLE_COMMAND			
	char *pData_e;
#endif

#ifdef FEATURE_RF_POWER_SIMPLE_COMMAND			
	if(Com.bit.NetworkParameterSendTimerExpired)
#endif				
	{ 
		for(loop = 0; loop < RxDataPtrCnt; loop++)
		{ 
			pData_s = pRxDataArr[loop];
			if(cus_strncmp(pData_s,"Signal power:", 13))
			{
				pData_s += 14; // -sign jump +1
				u16_temp = my_strlen(pData_s) -1; //centi decibell 이므로..소수점 아래는 버린다..
				u16_data =0;
				while(u16_temp--)
				{
					u16_data<<=4;
					u16_data |= *pData_s - '0';
					LogBuf[LogLen++] = *pData_s;
					pData_s++;
				}
				LogBuf[LogLen++] = ',';
				NuestatsData.rsrp =  __swap_bytes(u16_data);
			}
			else if(cus_strncmp(pData_s, "TX power:", 9))
			{
				if(*(uint8_t*)(pData_s+9) == '-')
				{
					TxPowerData.txpwrsign = 1;
					pData_s += 10;
				}
				else
				{
					TxPowerData.txpwrsign = 0;
					pData_s += 9;
				}
				u16_temp = my_strlen(pData_s)-1;//centi decibell 이므로..소수점 아래는 버린다..
				TxPowerData.txpwr =0;
				while(u16_temp--)
				{
					TxPowerData.txpwr<<=4;
					TxPowerData.txpwr |= *pData_s - '0';
					pData_s++;
				}
			}
			else if(cus_strncmp(pData_s, "Cell ID:", 8))
			{
					pData_s += 8;
					u32_temp=0;
					while(*pData_s)
					{
						u32_temp *= 10;
						u32_temp += (*pData_s) - '0';
						pData_s++;
					}
					NuestatsData.ecgi[0] = u32_temp>>24;
					NuestatsData.ecgi[1] = (u32_temp>>16) & 0xFF;
					NuestatsData.ecgi[2] = (u32_temp>>8) & 0xFF;
					NuestatsData.ecgi[3] = (u32_temp & 0xFF); 			
			}
			else if(cus_strncmp(pData_s, "SNR:", 4))
			{
				if(*(uint8_t*)(pData_s+4) == '-')
				{
					NuestatsData.sinrsign = 1;
					pData_s += 5;
					LogBuf[LogLen++] = '-';
				}
				else
				{
					NuestatsData.sinrsign = 0;
					pData_s += 4;
				}
				u16_temp = my_strlen(pData_s)-1;//centi decibell 이므로..소수점 아래는 버린다..
				NuestatsData.sinr =0;
				while(u16_temp--) 						
				{
					NuestatsData.sinr<<=4;
					NuestatsData.sinr |= *pData_s - '0';
					LogBuf[LogLen++] = *pData_s;
					pData_s++;
				}
				LogBuf[LogLen++] = ',';
			}
#ifdef FEATURE_RF_POWER_FULL_LOG
			else if(cus_strncmp(pData_s,"EARFCN:", 7))
			{
				pData_s += 7;
				while(*pData_s)
					LogBuf[LogLen++] = *pData_s++;
				LogBuf[LogLen++] = ',';
			}
			else if(cus_strncmp(pData_s,"PCI:", 4))
			{
				pData_s += 4;
				while(*pData_s)
					LogBuf[LogLen++] = *pData_s++;
				LogBuf[LogLen++] = ',';
			}
			else if(cus_strncmp(pData_s,"RSRQ:", 5))
			{
				pData_s += 5;
				while(*pData_s)
					LogBuf[LogLen++] = *pData_s++;
				if(bLogSave)
					Log_Save((uint8_t *)LogBuf, LogLen, DOWNLINK);
				break;
			}
#endif
		}
		if(NuestatsData.sinrsign && NuestatsData.sinr == 0x76) // RF Data Invalid
		{
			memset(&NuestatsData, 0x00, sizeof(NuestatsDataType));
			memset(&TxPowerData, 0x00, sizeof(TxPowerDataType));
		}
	}
#ifdef FEATURE_RF_POWER_SIMPLE_COMMAND			
	else
	{
		for(loop = 0; loop < RxDataPtrCnt; loop++)
		{ 
			if(cus_strncmp( pRxDataArr[loop] ,_AT_RFPOWER_SIMPLE_STR + 3 , 8))
			{ 
				pData_s = pRxDataArr[loop]+14;
				u16_temp = 2;
				while(u16_temp--)
				{ 
					pData_e= my_strstr(pData_s+1,",");
					pData_s = pData_e + 1;
				}
				if(*(pData_s)== '1')
				{
					pData_s= my_strstr(pData_s,",");
					if(pData_s)
					{
						pData_s += 2; // - 는 버린다..
						pData_e= my_strstr(pData_s+1,",");
						if(pData_e)
						{
							*pData_e = 0;
							u16_temp = my_strlen(pData_s) -1; //centi decibell 이므로..소수점 아래는 버린다..
							u16_data =0;
							while(u16_temp--) 						
							{
								u16_data<<=4;
								u16_data |= *pData_s - '0';
								pData_s++;
							}
							NuestatsData.rsrp =  __swap_bytes(u16_data);
						}  //if(pData_e)
					}  //if(pData_s)
					break;
				} 
			}
		}
	}
#endif			
}

void NBiot_Module_Tx(void)
{
	Com1.bit.At_Tx_start = 0;
	switch(AT_case)
	{
		case _AT_NUM_BOOT:										SendNStringToUart0(_AT_STR, _AT_STR_LEN, 0); break;
		case _AT_BIPST_QUERY:									SendNStringToUart0(_AT_BIPST_STR, _AT_BIPST_STR_LEN, 0); break;
		case _AT_RF_POWER:
#ifdef FEATURE_RF_POWER_SIMPLE_COMMAND
			if(!Com.bit.NetworkParameterSendTimerExpired)
				SendNStringToUart0(_AT_RFPOWER_SIMPLE_STR, _AT_RFPOWER_SIMPLE_STR_LEN, 0);
			else
#endif
			SendNStringToUart0(_AT_RFPOWER_STR, _AT_RFPOWER_STR_LEN, 0);
			break;
		case _AT_NCCID_NUM:									SendNStringToUart0(_AT_NCCID_STR, _AT_NCCID_RSP_STR_LEN, 0); break; 
		case _AT_CIMI_NUM:										SendNStringToUart0(_AT_CIMI_STR, _AT_CIMI_STR_LEN, 0); break;  
		case _AT_CFUN0_NUM:									SendNStringToUart0(_AT_CFUN0_STR, _AT_CFUN0_STR_LEN, 0); break;    
		case _AT_NBAND5_NUM:									SendNStringToUart0(_AT_NBAND_STR, _AT_NBAND_STR_LEN, 0);	 break;
		case _AT_FOTA_MODE_SET:							SendNStringToUart0(_AT_FOTA_MODE_SET_STR, _AT_FOTA_MODE_SET_STR_LEN, 0); break; 
		case _AT_MBOOTSTRAPMODE_NUM:				SendNStringToUart0(_AT_MBOOTSTRAPMODE_STR, _AT_MBOOTSTRAPMODE_STR_LEN, 0); break;
		case _AT_CELL_RESELECTION_MODE_NUM:		SendNStringToUart0(_AT_CELL_RESELECTION_MODE_STR, _AT_CELL_RESELECTION_MODE_STR_LEN, 0); break;		
		case _AT_NCDP_NUM: 									NB_tx_AT_NCDP(); break;
		case _AT_MLWEPNS_NUM: 								Nb_tx_AT_MLWEPNS();	 break;
		case _AT_MLWMBSPS_NUM:							Nb_tx_AT_MLWMBSPS(); break;
		default:	break;
 	}
	R_Status.all = 0; // 수정 0415 -- 추가
}
void NBiot_Module_Rx(void)
{
	Com1.bit.Uart0_Rx_Ind = 0;    
	Rx_String_Parser();  

	if(R_Status.OK)
	{
		Cmd_Retry_Count = 0;
		Com.bit.Wait_OK_Rsponse = 0;
#ifdef FEATURE_BOOT_STEP_DISPLAY	
		DisplayBootStep();
#endif	
	}
	 switch(AT_case)
	{
		case _AT_NUM_BOOT :
			if(R_Status.OK)
			{
				Com.bit.DelayedSendATCmd = 1;  //Modem의 RF에 대한 응답은 조금 시간이 걸린다..
				DelayedSendATCmdCount = 1;
				Next_AT_Case = _AT_RF_POWER;
			}
			else if(R_Status.Error)
			{
				Cmd_Retry_Count = 0;
				Com.bit.Wait_OK_Rsponse = 0;		// Retry Disabled.
 				AT_case = _AT_BIPST_QUERY; 
				Com1.bit.At_Tx_start = 1;
			}
			break; 
			
		case _AT_RF_POWER :
			if(R_Status.Data)
				RF_Power_Data_Porcess(0);
			if(R_Status.OK)
			{              
				AT_case = _AT_NCCID_NUM;
				Com1.bit.At_Tx_start = 1;
			}
			break;

		case _AT_BIPST_QUERY:
			if(R_Status.Data)
			{	
				if(cus_strncmp(pRxDataArr[0], (const char*)_BIPST_RSP_STR, _BIPST_RSP_STR_LEN))
				{	
					Bip_State = (Bip_Enum_Type)(*(pRxDataArr[0]+_BIPST_RSP_STR_LEN) - '0');
					DI1_MEM &= ~CHAR1_8;  //DS_DH
					if(Bip_State == BIP_SUCCESS)
					{
						SlowEvent.bit.Modul_Init_Fail_Alarm = 0;
						Com.bit.Module_Init_Timer = 1;
						ICON_COMM_MEM |= ICON_COMM;
						Module_Init_Cnt = WAITING_TIME_AFTER_PROVISIOING;
						AT_case = _AT_NUM_BOOT; 
						Com1.bit.At_Tx_start = 1;
					}
					else
					{
						DI1_MEM = CHAR1_U; //DS_DH
						Module_Init_Cnt = WAITING_TIME_OTA_PROVISIOING;
					}
				}
			}
			break; 

		case _AT_NCCID_NUM:
			if(R_Status.Data)
			{
				if(cus_strncmp(pRxDataArr[0], (const char*)_NCCID_RSP_STR, _NCCID_RSP_STR_LEN))
				{
					*(pRxDataArr[0]+26) = 0;  // 자리가 넘치는 경우 방지 
					strcpy(NCCID_Temp, (pRxDataArr[0]+_NCCID_RSP_STR_LEN));
					Com1.bit.IccidDataInd = 1;
				}
			}
			if(R_Status.OK)
			{
				if(Com1.bit.IccidDataInd)
				{
					AT_case = _AT_CIMI_NUM; 
					Com1.bit.At_Tx_start = 1;
				}
				else
				{
					Com.bit.DelayedSendATCmd = 1;
					DelayedSendATCmdCount = 1;
					Next_AT_Case = _AT_NCCID_NUM;
				}
			}
			break;

		case _AT_CIMI_NUM :
			if(R_Status.Data)
			{
				if(cus_strncmp(pRxDataArr[0], (const char*)_LGU_CIMI_RSP_STR, _CIMI_RSP_STR_LEN))
				{	
					*(pRxDataArr[0]+15) = 0;  // 자리가 넘치는 경우 방지 
					CTN_temp[0] = '0';
					strcpy(CTN_temp+1 , pRxDataArr[0]+_CIMI_RSP_STR_LEN);
					NbIot_MeterID_Update();
#ifdef FEATURE_SPREAD_COMM_TIMING
					ComSpread_Offset = (((CTN_temp[9] - '0')*10) + CTN_temp[10]- '0');// % 60;
#endif
					Com1.bit.CimiDataInd = 1;
					if(*(uint16_t*)CIMI_INFO != 0xFF)
					{
						if(cus_strcmp((char*)CIMI_INFO, CTN_temp)&& cus_strcmp((char*)NCCIDD_INFO, NCCID_Temp))
							Com.bit.IMSI_Matched = 1;
					}
				}
				else if(cus_strncmp(pRxDataArr[0], (const char*)_TEST_CIMI_RSP_STR, _CIMI_RSP_STR_LEN)) //FTM 모드로 자동 진입..
				{
					ComBlockEventFlag.bit.FTM_mode_flag = 1;
					Com1.bit.Uart1LogOn = 0;
					FTM_Display();
					CLR_LED;
				}
			}
			if(R_Status.OK)
			{
				if(Com1.bit.CimiDataInd)
				{
					if(Com.bit.IMSI_Matched)
					{
						Com.bit.Module_Init_Timer = 0;
						Com.bit.Module_Init_Success = 1;
#ifdef FEATURE_AUTOREG_SUPPORT								
						Com.bit.AutoObserveReg = 1;
#endif
						Next_AT_Case = _AT_SET_CREG_NUM;  // NBiot_Module_Tx_while 에서 돌기 위해서 delay 를 써야 한다..
						if(DispState == NORMAL_DISP_S)	// 초기화 전에 설정 상태인데 여기서 updatedisplay가 호출되면서 설정된 값이 초기화 되는 이슈로 normal 일때만 호출한다..
							UpdateDisplay();
					}
					else
						Next_AT_Case =_AT_CFUN0_NUM;
				}
				else
					Next_AT_Case = _AT_CIMI_NUM;
				Com.bit.DelayedSendATCmd = 1;
				DelayedSendATCmdCount = 1;
			}
			break; 
		case _AT_CFUN0_NUM :	
			if(R_Status.OK)
			{
				Com.bit.DelayedSendATCmd = 1;
				DelayedSendATCmdCount = 1;
				Next_AT_Case = _AT_NBAND5_NUM;
			}
			break;
		case _AT_NBAND5_NUM :
			if(R_Status.OK)
			{
				AT_case =  _AT_FOTA_MODE_SET;
				Com1.bit.At_Tx_start = 1;
			}
			break; 

		case _AT_FOTA_MODE_SET :
			if(R_Status.OK)
			{
				AT_case =  _AT_MBOOTSTRAPMODE_NUM;
				Com1.bit.At_Tx_start = 1;
			}
			break;					
			
		case _AT_MBOOTSTRAPMODE_NUM:
			if(R_Status.OK)
			{
				AT_case =  _AT_CELL_RESELECTION_MODE_NUM;
				Com1.bit.At_Tx_start = 1;
			}
			break;
		case _AT_CELL_RESELECTION_MODE_NUM:
			if(R_Status.OK)
			{
				AT_case =  _AT_NCDP_NUM;
				Com1.bit.At_Tx_start = 1;
			}
			break;		
				
		case _AT_NCDP_NUM:
			if(R_Status.OK)
			{
				AT_case = _AT_MLWEPNS_NUM;
				Com1.bit.At_Tx_start = 1;
			}
			break;
		case _AT_MLWEPNS_NUM:
			if(R_Status.OK)
			{
				AT_case = _AT_MLWMBSPS_NUM;
				Com1.bit.At_Tx_start = 1;
			//	Com.bit.DelayedSendATCmd = 1;
			//	DelayedSendATCmdCount = 1;
			//	Next_AT_Case = _AT_MLWMBSPS_NUM;
			}
			break;      
		case _AT_MLWMBSPS_NUM:
			if(R_Status.OK)
			{
				Com.bit.Module_Init_Timer = 0;
				Com.bit.Module_Init_Success = 1;
				strcpy((char*)CIMI_INFO, CTN_temp);
				strcpy((char*)NCCIDD_INFO, NCCID_Temp);	
				Com.bit.DelayedSendATCmd = 1;
				DelayedSendATCmdCount = 1;
				Next_AT_Case = _AT_NRB_NUM;
				Reg_State = NO_SERVICE;		//여기서 해주지 않으면. 초기 부팅 때 Auto Reg 동작으로 안테나가 사라지는 경우가 있음..
				MLW_Reg_Event = MLW_STATE_INIT;//Reboot 하면 unavailable 상태로 전환한다..
				if(DispState == NORMAL_DISP_S)	// 초기화 전에 설정 상태일 경우  여기서 updatedisplay가 호출되면서 설정된 값이 초기화 되는 이슈로 normal 일때만 호출한다..
					UpdateDisplay();
			}
			break;
		case _AT_IDLE:
			if(R_Status.Data)
			{
				if(Com1.bit.HwResetPinHigh)
				{	
					if(cus_strncmp( pRxDataArr[0] ,_BIPST_RSP_STR, _BIPST_RSP_STR_LEN))
						HWRebootWaitCnt = WAIT_TIME_AFTER_HW_RESET_HIGH;
				 }
			}
			break;
 	} // end switch(AT_case)
	R_Status.all = 0;		
}
void NBiot_Module_Tx_while(void)
{
	Com1.bit.At_Tx_start = 0;
	switch(AT_case)
	{
		case _AT_NUM:														SendNStringToUart0(_AT_STR , _AT_STR_LEN, 0); break;
		case _AT_CFUN0_NUM:											SendNStringToUart0(_AT_CFUN0_STR, _AT_CFUN0_STR_LEN, 0); break;
		case _AT_CFUN1_NUM:											SendNStringToUart0(_AT_CFUN1_STR, _AT_CFUN1_STR_LEN, 0);	 break;
		case _AT_Q_CEREG_NUM:										SendNStringToUart0(_AT_Q_CEREG_STR, _AT_Q_CEREG_STR_LEN, 0);	 break;
		case _AT_SET_CREG_NUM:										SendNStringToUart0(_AT_SET_CEREG_STR, _AT_SET_CEREG_STR_LEN, 0);break;
		case _AT_MLWGOBOOTSTRAP_NUM:						SendNStringToUart0(_AT_MLWGOBOOTSTRAP_STR, _AT_MLWGOBOOTSTRAP_STR_LEN, 0); break;
		case _AT_MLWREG_REQ:											SendNStringToUart0(_AT_MLWSREGIND_STR, _AT_MLWSREGIND_STR_LEN, 0); break; 
		case _AT_GET_CCLK:												SendNStringToUart0(_AT_GET_CCLK_STR, _AT_GET_CCLK_STR_LEN, 0); break;		
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER		
		case _AT_UDP_SOCKET_CREATE:								SendNStringToUart0(_AT_UDP_SOCAT_CREATE_STR, _AT_UDP_SOCAT_CREATE_STR_LEN, 0); socket_id_len = 0;break;
		case _AT_UDP_DATA_SEND:									Nb_Tx_UdpData(); break;
		case _AT_UDP_SOCKET_CLOSE:								Nb_Tx_Socket_Close(); break;
#endif
		case _AT_MODULE_FOTA_DONWLOAD_RSP:			SendNStringToUart0(_AT_MODULE_FOTA_DONWLOAD_RSP_STR, _AT_MODULE_FOTA_DONWLOAD_RSP_STR_LEN, 0); break; 
		case _AT_MODULE_FOTA_UPDATE_RSP:					SendNStringToUart0(_AT_MODULE_FOTA_UPDATE_RSP_STR, _AT_MODULE_FOTA_UPDATE_RSP_STR_LEN, 0); break; 

#ifdef FEATURE_MLWDEREG_EVERY_SENDING			
		case _AT_MLWPOST_DEREG_REQ:							SendNStringToUart0(_AT_MLWDEREG_REQ_STR, _AT_MLWDEREG_REQ_STR_LEN, 0); break;	
#endif		
#ifdef FEATURE_SMART_MLWUPDATE			
		case _AT_MLWPOST_UPDATE_REQ:							SendNStringToUart0(_AT_MLWUPDATE_REQ_STR, _AT_MLWUPDATE_REQ_STR_LEN, 0); break;
#endif		
#ifdef FEATURE_DEVICE_FOTA_UPDATE
		case _AT_DEVICE_FOTA_STATUS_REPORT:				Nb_Tx_Device_Fota_Report(); break;
#endif
#ifdef FEATURE_NCSEARFCN_RECOVER_SUPPORT
		case _AT_CLEAR_EARFCN:										SendNStringToUart0(_AT_NCSEARFCN_STR, _AT_NCSEARFCN_STR_LEN, 0); break;
#endif
		case _AT_RF_POWER:
#ifdef FEATURE_RF_POWER_SIMPLE_COMMAND
			if(!Com.bit.NetworkParameterSendTimerExpired)
				SendNStringToUart0(_AT_RFPOWER_SIMPLE_STR, _AT_RFPOWER_SIMPLE_STR_LEN, 0);
			else
#endif
			SendNStringToUart0(_AT_RFPOWER_STR, _AT_RFPOWER_STR_LEN, 0);
			break;
		case _AT_MLWDATA_SENDING:								Nb_tx_AT_MLWULDATA(); break;		
		case _AT_NRB_NUM	:												SendNStringToUart0(_AT_NBR_STR, _AT_NBR_STR_LEN, 0); break;
		default: break;
	}
	R_Status.all = 0; // 수정 0415 -- 추가
}
void NBiot_Module_Rx_while(void)
{
	Com1.bit.Uart0_Rx_Ind = 0;    
	Rx_String_Parser();
	
	if(R_Status.OK)
	{
		Cmd_Retry_Count = 0;
		Com.bit.Wait_OK_Rsponse = 0;
	}
	switch(AT_case)
	{
		case _AT_NRB_NUM :
			if(R_Status.OK)
			{	
				Com2.bit.Cfun0State = 0;
#ifdef FEATURE_AUTOREG_SUPPORT				
				Com.bit.AutoObserveReg = 0;
#endif
				TotalSwResetCnt++;
				Reg_State = NO_SERVICE;
				MLW_Reg_Event = MLW_STATE_INIT;//Reboot 하면 unavailable 상태로 전환한다..
				Module_Fota_MLWEvent = MODULE_FOTA_NONE_STATE;//Reboot 하면 unavailable 상태로 전환한다..
				Device_Fota_MLWEvent = DEVICE_FOTA_NONE_STATE;
				AT_case = _AT_SET_CREG_NUM; 
				Com1.bit.At_Tx_start = 1;
			}
			break;

		case _AT_NUM :
			if(R_Status.OK)
			{
				Com.bit.DelayedSendATCmd = 1;
				DelayedSendATCmdCount =1;
				if(Com2.bit.Cfun0State)		
					Next_AT_Case = _AT_NRB_NUM;
					//Next_AT_Case = _AT_CFUN1_NUM;
				else if(Reg_State == REGISTERED) // 과거에 망을 잡은 경우
				{
					if(MLW_Reg_Event == MLW_STATE_REG_UPDATED || MLW_Reg_Event == MLW_STATE_OBSERVED)
					{
						if(Com.bit.TimeDataReceived)
							Next_AT_Case= _AT_RF_POWER;
						else
							Next_AT_Case = _AT_GET_CCLK;
					}
					else if(MLW_Reg_Event ==MLW_STATE_DEREG || MLW_Reg_Event ==MLW_STATE_BOOTSTRAP)
						Next_AT_Case = _AT_MLWREG_REQ;
					else if(MLW_Reg_Event ==MLW_STATE_CANCELED)
						Next_AT_Case = _AT_MLWPOST_UPDATE_REQ;
					else 
						Next_AT_Case = _AT_MLWGOBOOTSTRAP_NUM;
				}
				else
					Next_AT_Case = _AT_SET_CREG_NUM;
			}
			break;

		case _AT_CFUN1_NUM:
			if(R_Status.OK)				
			{
				Com2.bit.Cfun0State = 0;
				Com.bit.DelayedSendATCmd = 1;
				DelayedSendATCmdCount =1;
				Next_AT_Case = _AT_SET_CREG_NUM;
			}
			break;
			
		case _AT_SET_CREG_NUM:
			if(R_Status.OK)				
			{
 				AT_case = _AT_Q_CEREG_NUM;
				Com1.bit.At_Tx_start = 1;
			}
			break;

		case _AT_Q_CEREG_NUM :
			if(Reg_State == REGISTERED)
			{
				ICON_RAD_MEM &= ~ICON_RAD; 
				Com1.bit.Cereg_MLW_Waiting = 0;

				if(Device_Fota_MLWEvent == DEVICE_FOTA_OBSERVE_STATE)
				{
					if(Com.bit.TimeDataReceived)
						AT_case = _AT_RF_POWER;
					else
						AT_case = _AT_GET_CCLK;
					Com.bit.DelayedSendATCmd = 0;
					Com1.bit.Cereg_MLW_Waiting = 0;           
					Com1.bit.At_Tx_start = 1;
				}
				else if(MLW_Reg_Event == MLW_STATE_REG_UPDATED || MLW_Reg_Event == MLW_STATE_OBSERVED)
				{
					if(Com.bit.TimeDataReceived)
						Next_AT_Case = _AT_RF_POWER;
					else
						Next_AT_Case = _AT_GET_CCLK;
					Com1.bit.Cereg_MLW_Waiting = 0;           
					Com.bit.DelayedSendATCmd = 1;
					DelayedSendATCmdCount = WAITING_TIME_DEVICE_FOTA_OBSERVE;
				}
#ifdef FEATURE_AUTOREG_SUPPORT					
				else if(Com.bit.AutoObserveReg)
				{
					Com.bit.AutoObserveReg = 0;
					AT_case = _AT_MLWREG_WAIT;
					Com1.bit.Cereg_MLW_Waiting = 1;
					Cereg_MLW_Waiting_Counter = LWM2M_OBSERVE_WAITING_TIME;
				}
#endif				
				else if(MLW_Reg_Event == MLW_STATE_DEREG || MLW_Reg_Event == MLW_STATE_BOOTSTRAP) 
				{
					AT_case = _AT_MLWREG_REQ;
					Com1.bit.At_Tx_start = 1;
				}
				else if(MLW_Reg_Event == MLW_STATE_CANCELED)
				{
					AT_case = _AT_MLWPOST_UPDATE_REQ;
					Com1.bit.At_Tx_start = 1;
				}
				else
				{
					AT_case = _AT_MLWGOBOOTSTRAP_NUM; 
					Com1.bit.At_Tx_start = 1;
				}
			}
			else// if(R_Status.OK)
			{
				Com1.bit.Cereg_MLW_Waiting = 1;
				Cereg_MLW_Waiting_Counter = CEREG_WAITING_TIME;
			}
			break;
			
		case _AT_MLWGOBOOTSTRAP_NUM:
			if(MLW_Reg_Event == MLW_STATE_BOOTSTRAP)
			{
#ifdef FEATURE_MLWDEREG_EVERY_SENDING
				if(Com.bit.TimeDataReceived)
					AT_case = _AT_RF_POWER;
				else
					AT_case = _AT_GET_CCLK;
#else			
				AT_case = _AT_MLWREG_REQ;
#endif				
				Com1.bit.At_Tx_start = 1;
				Com1.bit.Cereg_MLW_Waiting =0;
			}
			else if(MLW_Reg_Event == MLW_STATE_REG_UPDATED || MLW_Reg_Event == MLW_STATE_OBSERVED)
			{
				if(Com.bit.TimeDataReceived)
					Next_AT_Case = _AT_RF_POWER;
				else
					Next_AT_Case = _AT_GET_CCLK;
				Com1.bit.Cereg_MLW_Waiting = 0;           
				Com.bit.DelayedSendATCmd = 1;
				DelayedSendATCmdCount = WAITING_TIME_DEVICE_FOTA_OBSERVE;
			}
			else
			{
				Com1.bit.Cereg_MLW_Waiting =1;
				Cereg_MLW_Waiting_Counter =BOOT_STRAP_WAITING_TIME;
			}
			break;
			
#ifdef FEATURE_AUTOREG_SUPPORT				
		case _AT_MLWREG_WAIT	:
#endif
		case _AT_MLWREG_REQ :
				if(R_Status.MLWDeviceFotaEvent)
				{	
					if(Device_Fota_MLWEvent == DEVICE_FOTA_OBSERVE_STATE)
					{
						if(Com.bit.TimeDataReceived)
							AT_case = _AT_RF_POWER;
						else
							AT_case = _AT_GET_CCLK;
						Com.bit.DelayedSendATCmd = 0;
						Com1.bit.Cereg_MLW_Waiting = 0;           
						Com1.bit.At_Tx_start = 1;
					}
				}
				else if(R_Status.MLWRegEvent)
				{
					if(MLW_Reg_Event == MLW_STATE_REG_UPDATED || MLW_Reg_Event == MLW_STATE_OBSERVED)
					{
						if(Com.bit.TimeDataReceived)
							Next_AT_Case = _AT_RF_POWER;
						else
							Next_AT_Case = _AT_GET_CCLK;
						Com1.bit.Cereg_MLW_Waiting = 0;           
						Com.bit.DelayedSendATCmd = 1;
						DelayedSendATCmdCount = WAITING_TIME_DEVICE_FOTA_OBSERVE;
					}
					else if(MLW_Reg_Event == MLW_STATE_BOOTSTRAP) //SREGIND=0을 보냈을 때.. EVENTIND=4로 오는 경우..
					{
						Com1.bit.Cereg_MLW_Waiting =0;
						Com1.bit.At_Tx_start = 1; 
					}
				}
				if(R_Status.OK)
				{
					if(!Com1.bit.Cereg_MLW_Waiting)
					{
						Com1.bit.Cereg_MLW_Waiting = 1;
						Cereg_MLW_Waiting_Counter = LWM2M_OBSERVE_WAITING_TIME;
					}
				}
			break;
			
		case _AT_GET_CCLK :
			if(R_Status.Data)
			{
				if(cus_strncmp( pRxDataArr[0] ,_AT_GET_CCLK_STR+2 ,5))
				{
					Com.bit.TimeDataReceived = 1;
					RTCCTL13 |= RTCHOLD;
					while(!(RTCCTL13 & RTCRDY)); //Real-time clock ready
					RTCYEAR = (0xFF00 & RTCYEAR ) | ((*(pRxDataArr[0]+6)-'0')<<4) | (*(pRxDataArr[0]+7)-'0');
					RTCMON =((*(pRxDataArr[0]+9)-'0')<<4) | (*(pRxDataArr[0]+10)-'0');
					RTCDAY = ((*(pRxDataArr[0]+12)-'0')<<4) | (*(pRxDataArr[0]+13)-'0');													// Day = 0x01 = 1th
					RTCHOUR= ((*(pRxDataArr[0]+15)-'0')<<4) | (*(pRxDataArr[0]+16)-'0');												// Hour = 0x10
					RTCMIN = ((*(pRxDataArr[0]+18)-'0')<<4) | (*(pRxDataArr[0]+19)-'0');													// Minute = 0x32
					RTCSEC = ((*(pRxDataArr[0]+21)-'0')<<4) | (*(pRxDataArr[0]+22)-'0');												// Seconds = 0x45 
					RTCCTL13 &= ~(RTCHOLD);									// Start RTC	 					
#ifdef FEATURE_PERSISTANT_COMM_TIMING_SYNC
					ComSaveAutoTimingSync();
#endif
				}
			}
			if(R_Status.OK)
			{
				AT_case = _AT_RF_POWER; 
				Com1.bit.At_Tx_start = 1;
			}
			break;

		case _AT_RF_POWER :
			if(R_Status.Data)			
				RF_Power_Data_Porcess(1);
			if(R_Status.OK)
			{
				ICON_RAD_MEM &=~ ICON_RAD;
				ICON_ANT_MEM &=~ ICON_ANT;

				if(T_data.Basic.Mem.Command != 0)//there is a message to send...
                {
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER				
					if(T_data.Basic.Mem.Command == P_NETWORK_PARAM_SEND)
						AT_case = _AT_UDP_SOCKET_CREATE;
					else
#endif
#ifdef FEATURE_DEVICE_FOTA_UPDATE
					if(T_data.Basic.Mem.Command == P_DEVICE_FOTA_REPORT_SEND)
						AT_case = _AT_DEVICE_FOTA_STATUS_REPORT;
					else
#endif
						AT_case = _AT_MLWDATA_SENDING;

					Com1.bit.At_Tx_start = 1;
				}
				else
				{
					DelayedPostProcessCounter = DELAYED_POST_DEREG_WAITING_TIME;
					Com3.bit.DelayedPostProcess =1; 
				}
			}
			break;     

		case _AT_MLWDATA_SENDING :
			if(R_Status.Data)
			{	
				if(cus_strncmp( pRxDataArr[0] , _AT_MLWDLDATA_STR, 13))	// 같다면...
					Uart0_Rx_Process();
			}
			if(R_Status.OK)
			{
				Com.bit.AckWaiting = 1;
				AckWaitingCnt = 0;
			}
			else if(R_Status.MLWDeviceFotaEvent)
			{
				if(Device_Fota_MLWEvent == DEVICE_FOTA_OBSERVE_STATE)
				{
					Com.bit.DelayedSendATCmd = 0;
					Com.bit.AckWaiting = 0;
					Com1.bit.At_Tx_start = 1; 
				}
			}            
			else if(R_Status.MLWRegEvent)
			{
				if(MLW_Reg_Event == MLW_STATE_OBSERVED || MLW_Reg_Event == MLW_STATE_REG_UPDATED)
				{
					Next_AT_Case = _AT_MLWDATA_SENDING;
					Com.bit.AckWaiting = 0;
					Com.bit.DelayedSendATCmd = 1;
					DelayedSendATCmdCount = WAITING_TIME_DEVICE_FOTA_OBSERVE;
				}
				else if(MLW_Reg_Event ==MLW_STATE_CANCELED)
				{
					Com.bit.AckWaiting = 0;
					AT_case = _AT_MLWPOST_UPDATE_REQ;
					Com1.bit.At_Tx_start = 1;
				}
			}
			else if(R_Status.Cereg)
			{
				if(Reg_State == REGISTERED)
				{
					Next_AT_Case = _AT_MLWDATA_SENDING;
					Com.bit.AckWaiting = 0;
					Com.bit.DelayedSendATCmd = 1;
					DelayedSendATCmdCount = WAITING_TIME_DEVICE_FOTA_OBSERVE;
				}
			}
			break;

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
		case _AT_UDP_SOCKET_CREATE:  
			if(R_Status.Data)
			{ 
				socket_id_len = my_strlen(pRxDataArr[0]);
				strcpy(socket_id_str,  pRxDataArr[0]);
			}
			if(R_Status.OK)
			{
				if(socket_id_len)
				{
					AT_case = _AT_UDP_DATA_SEND;
					Com1.bit.At_Tx_start = 1;
				}
				else
				{
					Com3.bit.DelayedPostProcess =1;
					DelayedPostProcessCounter = DELAYED_POST_DEREG_WAITING_TIME;
				}
			}
			break;

		case _AT_UDP_DATA_SEND:
			if(R_Status.OK)
			{
				AT_case = _AT_UDP_SOCKET_CLOSE;
				Com1.bit.At_Tx_start = 1;
				T_data.Basic.Mem.Command = 0;
			}
			break;

		case _AT_UDP_SOCKET_CLOSE:
			if(R_Status.OK)
			{
				Com3.bit.DelayedPostProcess =1;
				DelayedPostProcessCounter = DELAYED_POST_DEREG_WAITING_TIME;
			}
			break;
#endif

		case _AT_MODULE_FOTA_DONWLOAD_RSP :
			if(R_Status.MLWModuleFotaEvent)
			{	
				if(Module_Fota_MLWEvent == MODULE_FOTA_UPDATE_QUARY_STATE) //update quary 상태이면 .. update 하라고 보낸다...
				{
					AT_case = _AT_MODULE_FOTA_UPDATE_RSP;
					Com1.bit.At_Tx_start = 1;
				}
			}
			break;
		case _AT_MODULE_FOTA_UPDATE_RSP :
			if(R_Status.OK)
			{
				Reg_State = NO_SERVICE;
				MLW_Reg_Event = MLW_STATE_INIT;//Reboot 하면 unavailable 상태로 전환한다..
				Module_Fota_MLWEvent = MODULE_FOTA_NONE_STATE;//Reboot 하면 unavailable 상태로 전환한다..
			}
			if(R_Status.MLWRegEvent)
			{	
				if(MLW_Reg_Event == MLW_STATE_OBSERVED) //update 가 끝나고 재 부티이 되었다..
				{
					DelayedPostProcessCounter = MODULE_FOTA_FINISH_WAITING_TIME;
					Com3.bit.DelayedPostProcess =1; 
				}
			}
			break;          
#ifdef FEATURE_MLWDEREG_EVERY_SENDING			
					case _AT_MLWPOST_DEREG_REQ :
						if(MLW_Reg_Event == MLW_STATE_DEREG)
						{
							Device_Fota_MLWEvent = DEVICE_FOTA_NONE_STATE;
							Module_Fota_MLWEvent = MODULE_FOTA_NONE_STATE;
							Com_Lock_Release_Counter = 0;
						}
						break;
#endif
#ifdef FEATURE_SMART_MLWUPDATE			
		case _AT_MLWPOST_UPDATE_REQ:
			if(R_Status.MLWRegEvent)
			{	
				if(MLW_Reg_Event == MLW_STATE_OBSERVED || MLW_Reg_Event == MLW_STATE_REG_UPDATED)
				{	
					Com1.bit.Cereg_MLW_Waiting = 0;
					if(T_data.Basic.Mem.Command != 0)//there is a message to send...
	                {
						AT_case = _AT_MLWDATA_SENDING;
						Com1.bit.At_Tx_start = 1;
					}
					else
					{
						DelayedPostProcessCounter = DELAYED_POST_DEREG_WAITING_TIME;
						Com3.bit.DelayedPostProcess =1; 
					}			
				}
			}
			if(R_Status.OK)
			{
				if(!Com1.bit.Cereg_MLW_Waiting)
				{
					Com1.bit.Cereg_MLW_Waiting = 1;
					Cereg_MLW_Waiting_Counter = LWM2M_OBSERVE_WAITING_TIME;
				}
			}
			break;
#endif

#ifdef FEATURE_DEVICE_FOTA_UPDATE
		case _AT_DEVICE_FOTA_STATUS_REPORT:
			if(R_Status.OK)
			{	
				if(Device_Fota_Result != DEVICE_FOTA_RESULT_INIT)	//한번 모내고 나면 init으로 바꾼다..
				{
					Device_Fota_Result = DEVICE_FOTA_RESULT_INIT;
					*(Device_FOTA_Result_Type*)FOTA_RESULT_ADDRESS = DEVICE_FOTA_RESULT_INIT;
				}
				AT_case = _AT_DEVICE_FOTA_DATA_RECEIVE;
				Com3.bit.DelayedPostProcess =1;
				DelayedPostProcessCounter = DEVICE_FOTA_DATA_RECEIVE_WAITING_TIME;
			}
			break;
		case _AT_DEVICE_FOTA_DATA_RECEIVE:
			if(R_Status.Data)
			{
				if(cus_strncmp( pRxDataArr[0] , _AT_MLWDLDATA_STR, 13))	// 같다면...
				{
					if( pRxDataArr[0][_AT_MLWDLDATA_STR_LEN] == '1' &&  pRxDataArr[0][_AT_MLWDLDATA_STR_LEN+1] == ',' )
					{
						Com3.bit.DelayedPostProcess = 0;
						Uart0_Fota_Data_Process(&pRxDataArr[0][_AT_MLWDLDATA_STR_LEN+2]);
					}
					else
						Uart0_Rx_Process();
				}
			}
			break;
#endif
		case _AT_CFUN0_NUM:
			if(R_Status.OK)
			{
				Com2.bit.Cfun0State = 1;
				Reg_State = NO_SERVICE;
				MLW_Reg_Event = MLW_STATE_INIT;//Reboot 하면 unavailable 상태로 전환한다..
				Module_Fota_MLWEvent = MODULE_FOTA_NONE_STATE;//Reboot 하면 unavailable 상태로 전환한다..
				Device_Fota_MLWEvent = DEVICE_FOTA_NONE_STATE;
				
				if(Cfun0_Cause == CFUN0_ACK_WAITING)
				{
					if(T_data.Basic.Mem.Seq.RetryCnt <= Max_Data_Retry_Count - MAX_HW_RESET_CNT)
					{
						Com.bit.DelayedSendATCmd = 1;
						DelayedSendATCmdCount = 3;
						Next_AT_Case = _AT_NRB_NUM;
					}
					else if(T_data.Basic.Mem.Seq.RetryCnt == Max_Data_Retry_Count)
					{	
						Module_HW_Reset_Process();
					}
				}
				else if(Cfun0_Cause == CFUN0_MLWREG_WAITING)
				{
					if( SW_Reboot_Counter <= MAX_SW_RESET_CNT)
					{
						Com.bit.DelayedSendATCmd = 1;
						DelayedSendATCmdCount = 3;
						Next_AT_Case = _AT_NRB_NUM;
					}
					else if(HW_Reboot_counter <= MAX_HW_RESET_CNT)
					{
						Module_HW_Reset_Process();
					}
				}
				else if(Cfun0_Cause == CFUN0_NEARFCN_CLEAN)
				{
					Com.bit.DelayedSendATCmd = 1;
					DelayedSendATCmdCount = 3;
					Next_AT_Case = _AT_CLEAR_EARFCN;
				}
				else if(Cfun0_Cause == CFUN0_FOTA_UPDATE_READY)
				{	
					PMMCTL0 = PMMPW | PMMSWBOR; 	// This triggers a Software BOR, due to MPU reset
					//PMMCTL0 = PMMPW | PMMSWPOR; 	// This triggers a Software POR
				}
				else if(Cfun0_Cause == CFUN0_COMM_FAIL)
				{
					UartComLock.bit.Uart0_Com_Lock = 0;
					AT_case = _AT_IDLE;
				}
				Cfun0_Cause = CFUN0_NONE;
			}
			break;

#ifdef FEATURE_NCSEARFCN_RECOVER_SUPPORT
		case _AT_CLEAR_EARFCN:
			AT_case = _AT_NRB_NUM;
			Com1.bit.At_Tx_start = 1;
			break;
#endif

		case _AT_IDLE :
			if(Module_Fota_MLWEvent == MODULE_FOTA_DOWNLOAD_QUARY_STATE) //전송 대기 상태이면..
			{
				AT_case = _AT_MODULE_FOTA_DONWLOAD_RSP;
				Com1.bit.At_Tx_start = 1; 
				UartComLock.bit.Uart0_Com_Lock = 1;
				Com_Lock_Release_Counter = FOTA_LOCK_RELEASE_TIME;
			}
			if(R_Status.Data)
			{
				if(Com1.bit.HwResetPinHigh)
				{ 
					if(cus_strncmp( pRxDataArr[0] ,_BIPST_RSP_STR, _BIPST_RSP_STR_LEN))
						HWRebootWaitCnt = WAIT_TIME_AFTER_HW_RESET_HIGH;
				 }
			}
			break;
		default: 
			break;		
	}
	R_Status.all = 0;
}

void NB_tx_AT_NCDP(void)
{
	strcpy((char*)T_data.Data.Raw, _AT_NCDP_STR);
#ifdef FEATURE_NCDP_SET_COMMAND
	if('0' <= Nb_NCDP_Fram[0] && Nb_NCDP_Fram[0] <= '9')
		strcpy((char*)T_data.Data.Raw+8, Nb_NCDP_Fram);
	else
#endif
	strcpy((char*)T_data.Data.Raw+8, _DEFAUTL_NCDP_ADDRESS);
	SendNStringToUart0((char*)T_data.Data.Raw, my_strlen((char*)T_data.Data.Raw), 0);
}

void Nb_tx_AT_MLWEPNS(void)
{ 
#ifdef FEATURE_OMMIT_UUID	
	strcpy((char*)T_data.Data.Raw, (char*)_AT_STR);
#else
	memset((char*)T_data.Data.Raw, 0x00, MD5_HASH_BUFFER_SIZE);	
	strcpy((char*)T_data.Data.Raw, CTN_temp);
	strcpy((char*)T_data.Data.Raw+my_strlen(CTN_temp), NCCID_Temp);

	simple_uuid_create_md5_from_name((char*)R_data.Raw, T_data.Data.Raw, my_strlen((char*)T_data.Data.Raw));
	if(ServiceCode_Fram[0] != 0xFF)
	{
		memcpy((char*)&R_data.Raw[21], ServiceCode_Fram,4);
		strcpy((char*)&R_data.Raw[25], "\r\n");
	}
	memcpy((char*)T_data.Data.Raw, (char*)_AT_MLWEPNS_STR, _AT_MLWEPNS_STR_LEN);
	strcpy((char*)T_data.Data.Raw+_AT_MLWEPNS_STR_LEN, (char*)R_data.Raw);
#endif

	SendNStringToUart0((char*)T_data.Data.Raw, my_strlen((char*)T_data.Data.Raw), 0);
}

void Nb_tx_AT_MLWMBSPS(void)
{
	strcpy((char*)T_data.Data.Raw,"AT+MLWMBSPS=serviceCode=GAMR|deviceSerialNo=000001|ctn=01212345678|iccId=123456|deviceModel=WDLD-LU002-F|mac=\r\n");
	if(ServiceCode_Fram[0] != 0x0FF)
		memcpy(T_data.Data.Raw+24, ServiceCode_Fram, 4);
	if(*(uint8_t*)FTM_SN_SAVE_INFO != 0xFF)
		memcpy((char*)T_data.Data.Raw+ 44, (char*)(FTM_SN_SAVE_INFO), FTM_SN_LENGTH);
	memcpy((char*)T_data.Data.Raw + 55, CTN_temp, 11);	
	memcpy((char*)T_data.Data.Raw+73, NCCID_Temp+13, 6); 
	memcpy(T_data.Data.Raw+99, Meter_Type_Arr, 3);
	SendNStringToUart0((char*)T_data.Data.Raw, 111, 0);
}

void Nb_tx_AT_MLWULDATA(void )
{
	uint8_t temp_Bcc[5];
	int16_t loop;
	uint16_t data_len;
	uint16_t at_cmd_len;
	char* pTxDataPtr;
	uint16_t log_len;
	uint16_t FrameLength;

	ICON_RAD_MEM |= ICON_RAD;
	ICON_ANT_MEM |= ICON_ANT;
	
	if(!FastEvent.all)
	{
		TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
		TA0CCTL2 = CCIE;
	}
	FastEvent.bit.Tx_Icon_On	 = 1;
	Tx_icon_on_Counter	 = 16;

#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	if(T_data.Basic.Mem.Command == P_NORMAL_READ)
	{
		data_len = Make_Periodic_Data();
		T_data.Basic.Mem.Lengh = __swap_bytes(data_len);
		if(!T_data.Basic.Mem.Packet.Next)
			T_data.Data.Normal[T_data.Basic.Mem.Packet.no-1].Rssi = NuestatsData.rsrp;		
	}
	else
		data_len = __swap_bytes(T_data.Basic.Mem.Lengh);
#else	
	data_len = __swap_bytes(T_data.Basic.Mem.Lengh);
#endif

	temp_Bcc[0] = temp_Bcc[1] = 0x00;
	for(loop = sizeof(basic_Mem) + data_len - 1; loop >= 0; loop--)  //Retry Count 값이 오르면.. BCC값을 재 계산 해야 하므로 여기서 한다..
	{
		temp_Bcc[0] ^=*(T_data.Basic.Raw+loop);
		temp_Bcc[1] +=*(T_data.Basic.Raw+loop);
	}
	temp_Bcc[2] = '\r';
	temp_Bcc[3] = '\n';
	temp_Bcc[4] = 0;// 없으면 uart가 안끝난다. 주의!
	memcpy(T_data.Data.Raw+data_len, temp_Bcc, 5);
	
#ifdef FEATURE_LOG_SAVE
	//Log_Save(T_data.Basic.Raw, sizeof(basic_Mem) +	data_len +2 , UPLINK); //\r\n을 제거 -2
	log_len = sizeof(basic_Mem) + data_len; 
	if(log_len > LOG_DATA_MLW_TX_LEN)
		log_len = LOG_DATA_MLW_TX_LEN;
	Log_Save(T_data.Basic.Raw, log_len , UPLINK); //\r\n을 제거 -2
#endif	

	FrameLength = data_len + sizeof(basic_Mem) + 2; ////BCC1+BCC2
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	ConvertData2HexStringReverse(T_data.Data.SendString.GasData, T_data.Basic.Raw, FrameLength); 
	T_data.Data.SendString.GasData[2*FrameLength] = '\r';
	T_data.Data.SendString.GasData[2*FrameLength + 1] = '\n';

	if(FrameLength >= 100)
	{
		pTxDataPtr =T_data.Data.SendString.AtComLenComma;
		strcpy(pTxDataPtr ,_AT_MLWULDATA_STR);
		T_data.Data.SendString.AtComLenComma[13] = (FrameLength/100) + '0';
		at_cmd_len = sizeof(SendCommdHeaderType) + 2*FrameLength;
		FrameLength %= 100;
	}
	else
	{
		pTxDataPtr = T_data.Data.SendString.AtComLenComma + 1;
		strcpy(pTxDataPtr ,_AT_MLWULDATA_STR);
		at_cmd_len = sizeof(SendCommdHeaderType) + 2*FrameLength -1;
	}

	T_data.Data.SendString.AtComLenComma[14] = FrameLength/10  + '0';
	T_data.Data.SendString.AtComLenComma[15] = (FrameLength %10) + '0';
	T_data.Data.SendString.AtComLenComma[16] = ',';
	
	SendNStringToUart0(pTxDataPtr, at_cmd_len +2,  1); // \r+\n
#else
	if(FrameLength >=100)
	{
		at_cmd_len = sizeof(SendCommdHeaderType);
		pTxDataPtr = (char*)T_data.Raw;
	}
	else
	{
		at_cmd_len = sizeof(SendCommdHeaderType) - 1;
		pTxDataPtr = (char*)T_data.Raw + 1;
	}
	
	SendNStringToUart0(pTxDataPtr, at_cmd_len, sizeof(basic_Mem) +  data_len + 4);	// bcc1+bcc2+\r+\n
#endif	
}

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
void Nb_Tx_UdpData(void)
{
	int16_t temp;
	RadioQualityBody *pRadioQualityData;
	uint16_t data_len;
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT	
	uint8_t* wPtr;
#endif
	T_data.Basic.Mem.Command = P_NETWORK_PARAM_SEND;

	ICON_RAD_MEM |= ICON_RAD;
	ICON_ANT_MEM |= ICON_ANT;
	
	if(!FastEvent.all)
	{
		TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
		TA0CCTL2 = CCIE;
	}
	FastEvent.bit.Tx_Icon_On = 1;
	Tx_icon_on_Counter	 = 16;

	strcpy((char*)T_data.Data.RadioQuality.SendCommand, _AT_UDP_SEND_DATA_STR);
	strcpy((char*)T_data.Data.RadioQuality.body, socket_id_str);
	T_data.Data.RadioQuality.body[socket_id_len] = ',';
	strcpy((char*)T_data.Data.RadioQuality.body + socket_id_len +1, _DEFAUTL_UDP_ADDRESS);
	//10+strlen(_DEFAUTL_UDP_ADDRESS)=30
	data_len = sizeof(RadioQualityBody) - 3; //\r\n null 은 길이에 포함시키지 않는다.  
//	T_data.Data.RadioQuality.body[ socket_id_len +1 +my_strlen(_DEFAUTL_UDP_ADDRESS)] = (data_len/10) +'0';
//	T_data.Data.RadioQuality.body[ socket_id_len +1 +my_strlen(_DEFAUTL_UDP_ADDRESS) + 1] = (data_len -((data_len/10)*10)) +'0';
//	T_data.Data.RadioQuality.body[ socket_id_len +1 +my_strlen(_DEFAUTL_UDP_ADDRESS) + 2] = ',';
	T_data.Data.RadioQuality.body[ socket_id_len +21] = (data_len/10) +'0';
	T_data.Data.RadioQuality.body[ socket_id_len +22] = (data_len%10) +'0';
	T_data.Data.RadioQuality.body[ socket_id_len +23] = ',';

	pRadioQualityData = (RadioQualityBody*)(T_data.Data.RadioQuality.body + socket_id_len + 24);

	pRadioQualityData->MsgVer = 0x04;

	pRadioQualityData->CTN[0] = 0x00;
	for(temp = 5; temp > 0; temp--)
	{
		pRadioQualityData->CTN[temp] = (CTN_temp[2*temp -1] -'0') <<4; 
		pRadioQualityData->CTN[temp] |= CTN_temp[2*temp] -'0';
	}

	pRadioQualityData->battery.disp_type = 0x01;
	temp = Hex2Bcd16(Battery.Voltage);
	pRadioQualityData->battery.value[1] = temp & 0xFF;
	temp >>=8;
	pRadioQualityData->battery.value[0] = temp & 0xFF;

	pRadioQualityData->NuestatsData = NuestatsData;

	pRadioQualityData->model.length = MODEL_NAME_INFO_SIZE;
	memcpy(pRadioQualityData->model.name,"WDLD-LU002-F", MODEL_NAME_INFO_SIZE); 
	memcpy(pRadioQualityData->model.name + 7, Meter_Type_Arr, 3);

	pRadioQualityData->firmware.length = FIRMWARE_VERSION_INFO_SIZE;
	pRadioQualityData->firmware.name[0] = ( _SW_VERSION_HEX_ >>8 &0x0F) +'0';
	pRadioQualityData->firmware.name[1] = ( _SW_VERSION_HEX_ >>4 &0x0F) +'0';
	pRadioQualityData->firmware.name[2] = ( _SW_VERSION_HEX_ &0x0F) +'0'; 

	pRadioQualityData->TxPowerData = TxPowerData;

	pRadioQualityData->Position = 0x00;
	pRadioQualityData->nCell = 0x00;
	pRadioQualityData->UeInfo = 0x44;	
#ifdef FEATURE_LOG_SAVE
	Log_Save(T_data.Data.Raw, socket_id_len +32, UPLINK);
#endif

#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	ConvertData2HexStringReverse((uint8_t*)pRadioQualityData, (uint8_t*)pRadioQualityData, data_len); 
	wPtr = (uint8_t*)pRadioQualityData;
	*(wPtr + 2*data_len) = '\r';
	*(wPtr + (2*data_len) +1) = '\n';
	SendNStringToUart0((char*)T_data.Data.Raw, socket_id_len + 2*data_len +35, 1);  //socket_id_len + 33 + 2*data_len +2(0D0A)
#else
	pRadioQualityData->tailbuf[0] = '\r';
	pRadioQualityData->tailbuf[1] = '\n';
	pRadioQualityData->tailbuf[2] = 0x00;// 없으면 uart가 안끝난다. 주의!
	SendNStringToUart0((char*)T_data.Data.Raw, socket_id_len + 33, data_len +2); // \r\n(2)
#endif
	//_AT_UDP_SEND_DATA_STR(9)+socket_id_len + comma(1)+ _DEFAUTL_UDP_ADDRESS(20)+length(3)= socket_id_len + 33
	// data_len + \r\n(2) = data_len +2
}

void Nb_Tx_Socket_Close(void)
{
	strcpy((char*)T_data.Data.Raw, _AT_UDP_SOCAT_CLOSE_STR);
	strcpy((char*)T_data.Data.Raw + _AT_UDP_SOCAT_CLOSE_STR_LEN, socket_id_str);
	T_data.Data.Raw[socket_id_len +_AT_UDP_SOCAT_CLOSE_STR_LEN] = '\r';
	T_data.Data.Raw[socket_id_len +_AT_UDP_SOCAT_CLOSE_STR_LEN + 1] = '\n';
	T_data.Data.Raw[socket_id_len +_AT_UDP_SOCAT_CLOSE_STR_LEN + 2] = 0x00;// 없으면 uart가 안끝난다. 주의!

	SendNStringToUart0((char*)T_data.Data.Raw, socket_id_len +_AT_UDP_SOCAT_CLOSE_STR_LEN + 2, 0);
}

#endif

#ifdef FEATURE_DEVICE_FOTA_UPDATE
void Nb_Tx_Device_Fota_Report(void)
{
	uint8_t len;
	uint8_t* pFotaReportData;
	uint16_t FwInBcd;
	uint8_t temp;
	
	T_data.Basic.Mem.Command = P_DEVICE_FOTA_REPORT_SEND;  //Reset 되는 겨웅에 대한 대비..
	strcpy((char*)T_data.Data.Raw, _AT_MLWULDATA_STR);
	T_data.Data.Raw[_AT_MLWULDATA_STR_LEN] = '1';
	T_data.Data.Raw[_AT_MLWULDATA_STR_LEN+1] = ',';

	//T_data.Data.Raw[_AT_MLWULDATA_STR_LEN+2] = (len /10) + '0';
	//T_data.Data.Raw[_AT_MLWULDATA_STR_LEN+3] = (len %10) + '0';
	T_data.Data.Raw[_AT_MLWULDATA_STR_LEN+4] = ',';
	
	pFotaReportData = &T_data.Data.Raw[_AT_MLWULDATA_STR_LEN+5];
	len = 0;
	strcpy((char*)pFotaReportData, "fwVr=");
	len+=5;
	pFotaReportData[len++] = ((_SW_VERSION_HEX_>>8) & 0x0F) + '0';
	pFotaReportData[len++] = ((_SW_VERSION_HEX_>>4) & 0x0F) + '0';
	pFotaReportData[len++] = ((_SW_VERSION_HEX_) & 0x0F) + '0';
	pFotaReportData[len++] = '|';
	strcpy((char*)&pFotaReportData[len], "fwSt=");
	len+=5;
	pFotaReportData[len++] = Device_Fota_Status + '0';
	pFotaReportData[len++] = '|';
	strcpy((char*)&pFotaReportData[len], "fwRt=");
	len+=5;
	pFotaReportData[len++] = Device_Fota_Result + '0';
	if(Device_Fota_fwIn && Device_Fota_Status == DEVICE_FOTA_STATUS_PROGRESS)
	{
		pFotaReportData[len++] = '|';
		strcpy((char*)&pFotaReportData[len], "fwIn=");
		len+=5;
		FwInBcd = Hex2Bcd16(Device_Fota_fwIn);
		if(Device_Fota_fwIn >= 1000)
		{
			temp = (FwInBcd>>12);
			pFotaReportData[len++] = temp + '0';
		}
		if(Device_Fota_fwIn >= 100)
		{
			temp = (FwInBcd>>8);
			pFotaReportData[len++] = temp + '0';
		}
		if(Device_Fota_fwIn >= 10)
		{
			temp = (FwInBcd>>4);
			pFotaReportData[len++] = temp + '0';
		}
		temp = (FwInBcd>>4);
		pFotaReportData[len++] = temp + '0';
	}
	T_data.Data.Raw[_AT_MLWULDATA_STR_LEN+2] = (len /10) + '0';
	T_data.Data.Raw[_AT_MLWULDATA_STR_LEN+3] = (len %10) + '0';

#ifdef FEATURE_LOG_SAVE
	Log_Save(pFotaReportData, len, UPLINK); //\r\n을 제거 -2
#endif	

#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	ConvertData2HexStringReverse((uint8_t*)pFotaReportData, (uint8_t*)pFotaReportData, len); 
	*(pFotaReportData + (2*len)) = '\r';
	*(pFotaReportData + (2*len) +1) = '\n';
	SendNStringToUart0((char*)T_data.Data.Raw, _AT_MLWULDATA_STR_LEN + 2*len + 7 , 1); //channel(1)+comma(1)+len(2)+comma(1) +\r\n(2) = 7
#else
	pFotaReportData[len++] = '\r';
	pFotaReportData[len++] = '\n';
	pFotaReportData[len] = 0;
	SendNStringToUart0((char*)T_data.Data.Raw, _AT_MLWULDATA_STR_LEN + 5, len);	//channel(1)+comma(1)+len(2)+comma(1) = 5
#endif	
}
#endif

void Rx_String_Parser(void)
{
	char *devide_ptr;
	uint8_t temp;
#ifdef FEATURE_GET_CEREG_CELLID					
	char *pCellId_s;
	char *pCellId_e;
	uint8_t len;
	int8_t index;
#endif

	while(TA3CCTL3 & CCIE);  //수신중이면.. 대기..
	R_Status.all = 0;
#ifdef FEATURE_DEVICE_FOTA_UPDATE
	if(AT_case == _AT_DEVICE_FOTA_DATA_RECEIVE)
	{
		T_data.Data.LongData.Buffer[LongData_RxLen] = 0;
		LongData_RxLen = 0;
		devide_ptr= strtok((char*)T_data.Data.LongData.Buffer,"\r\n");
		if(devide_ptr != NULL)
		{	
			R_Status.Data = 1; 
			pRxDataArr[0]= devide_ptr;
		}
		return;
	}
#endif
#ifdef FEATURE_LONG_DATA_BUFFER_EXTEND_USING_TX_BUFFER
	if(AT_case == _AT_RF_POWER)
	{
		T_data.Data.LongData.Buffer[LongData_RxLen] = 0;
		LongData_RxLen = 0;
		devide_ptr=	strtok((char*)T_data.Data.LongData.Buffer,"\r\n");
	}
	else
#endif
	if(!Com1.bit.Uart0RxBufferIndex)	
	{	
		Com1.bit.Uart0RxBufferIndex = 1;
		Uart0_Rx0_Buffer[Uart0_RX0_Len] = 0;    	
		Uart0_RX0_Len = 0;  
		devide_ptr = strtok((char*)Uart0_Rx0_Buffer,"\r\n");
	}
	else
	{	
		Com1.bit.Uart0RxBufferIndex = 0;
		Uart0_Rx1_Buffer[Uart0_RX1_Len] = 0;    	
		Uart0_RX1_Len = 0;  
		devide_ptr = strtok((char*)Uart0_Rx1_Buffer,"\r\n");
	}
	
	RxDataPtrCnt = 0;
	while(devide_ptr != NULL)
	{
		if(cus_strncmp ( devide_ptr, _OK, 2))  
		{
			R_Status.OK = 1;
#ifdef FEATURE_LOG_SAVE
			Log_Save((uint8_t*)_OK, 2,DOWNLINK);
#endif
		}
		else if(cus_strncmp ( devide_ptr, _ERROR, 5)) 
		{
			R_Status.Error = 1;
#ifdef FEATURE_LOG_SAVE
			Log_Save((uint8_t*)_ERROR, 5, DOWNLINK);
#endif
		}
		else if(cus_strncmp( devide_ptr ,"AT+MLWEVTIND=",13))
		{
#ifdef FEATURE_LOG_SAVE
			Log_Save((uint8_t*)devide_ptr, my_strlen(devide_ptr),DOWNLINK);
#endif
			temp = (*(devide_ptr+13)-'0');
			if(temp <= MLW_STATE_BOOTSTRAP || temp == MLW_STATE_CANCELED)
			{
				R_Status.MLWRegEvent = 1;
				MLW_Reg_Event = (MLW_REG_Enum_Type)temp;
#ifdef FEATURE_SMART_MLWUPDATE
				if(MLW_Reg_Event == MLW_STATE_REG_UPDATED || MLW_Reg_Event == MLW_STATE_OBSERVED)
				{
					ObserverTimerCnt = ONE_DAY_MINUETE - Com_inertval_MIN - Com_inertval_MIN_Counter;
					Com3.bit.OvserveTimeOut = 0;
				}
#endif
			}
			else if(temp <= MODULE_FOTA_UPDATE_QUARY_STATE)
			{
				R_Status.MLWModuleFotaEvent = 1;
				Module_Fota_MLWEvent = (Module_FOTA_Enum_Type)temp;
			}
			else
			{	
				R_Status.MLWDeviceFotaEvent = 1;
				Device_Fota_MLWEvent = (Device_FOTA_Enum_Type)temp;
			}
			if(Reg_State != REGISTERED)
				Reg_State = REGISTERED;
		}
		else if(cus_strncmp( devide_ptr ,"+CEREG:",7))
		{
			R_Status.Cereg = 1;
#ifdef FEATURE_LOG_SAVE
			Log_Save((uint8_t*)devide_ptr, my_strlen(devide_ptr),DOWNLINK);
#endif
			if( *(devide_ptr + 8) == ',')
				Reg_State = (Reg_Enum_Type)(*(devide_ptr+9) - '0');
			else
				Reg_State = (Reg_Enum_Type)(*(devide_ptr+7) - '0');
#ifdef FEATURE_GET_CEREG_CELLID //CEREG=2 전에 Inservice 들어오는 경우 해당 값을 못 가져 온다.. 보완 필요..
			if(Reg_State == REGISTERED && (*(devide_ptr+13) == ','))
			{
				pCellId_s = devide_ptr+14;
				pCellId_e= my_strstr(pCellId_s, ",");
				memset(NuestatsData.ecgi[index], 0x00, 4);	
				if(pCellId_e)
				{
					len = pCellId_e - pCellId_s;
					for(index = len-1; index >= 0; index-=2)
					{
						temp = *(pCellId_s + index);
						NuestatsData.ecgi[index>>1]= (temp> '9' ? (temp -0x37) : (temp -'0')); // -'A' +0xA =0x41-0x0A = 0x37
						if(index - 1 >= 0)
						{	
							temp = *(pCellId_s + index - 1);
							temp = (temp>  '9' ? (temp -0x37) : (temp -'0'));
							temp <<= 4;
							NuestatsData.ecgi[index>>1] |= temp;
						}
					}
				}
			}
#endif			
		}
		else
		{
			R_Status.Data = 1; 
			pRxDataArr[RxDataPtrCnt++]= devide_ptr;
			if(RxDataPtrCnt >= DATA_PTR_CNT_MAX)
				RxDataPtrCnt = 0;
#ifdef FEATURE_LOG_SAVE
			if( !(AT_case & _AT_NO_LOGING_AT_PARSER_MASK))
				Log_Save((uint8_t *)devide_ptr, my_strlen(devide_ptr),DOWNLINK);
#endif
		}
		devide_ptr = strtok(NULL, "\r\n");
	}
}
#ifdef FEATURE_DEVICE_FOTA_UPDATE
void Uart0_Fota_Data_Process(char* pData)
{
	static uint32_t TotalCheckSum = 0;
	static uint16_t LastIndexNum = 0;
	static uint16_t CurrWriteIndex = 0;

	uint32_t ReceivedCheckSum;
	uint32_t MeasuredCheckSum;
	uint16_t CurrDownloadIndex;
	uint16_t len;
	uint16_t temp16;
	char *pData_s;
	char *pData_e;
	uint8_t temp_num;

	#ifdef FEATURE_DEVICE_FOTA_DEBUG
	static char dbgbuff[30];
	uint8_t index = 0;
	#endif
	
	pData_s = pData;
	pData_e= my_strstr(pData_s+1,",");
	if(pData_e)
	{
		*pData_e = 0;
		temp16 = my_strlen(pData_s);
	}
	len = 0;
	while(temp16--)
	{
		len *= 10;
		len += (*pData_s -'0');
		pData_s++;
	}
	pData_s = pData_e + 1;

	for(temp16 = 0;  temp16 <len; temp16++)
	{
		temp_num = (uint8_t)*pData_s++;
		*(pData+temp16) = (temp_num>  '9' ? (temp_num -0x37) : (temp_num -'0')); // -'A' +0xA =0x41-0x0A = 0x37
		*(pData+temp16) <<= 4;
		temp_num = (uint8_t)*pData_s++;
		*(pData+temp16) |= (temp_num>  '9' ? (temp_num -0x37) : (temp_num -'0')); // -'A' +0xA =0x41-0x0A = 0x37
	} 

	CurrDownloadIndex = pData[0];
	CurrDownloadIndex <<= 8;
	CurrDownloadIndex |= pData[1]; // Curr Index 

	if(CurrDownloadIndex == 0x0000)	// Information Block
	{
		LastIndexNum = pData[2];
		LastIndexNum <<= 8;
		LastIndexNum |= pData[3]; // Last Index 

		TotalCheckSum = pData[4];
		TotalCheckSum <<= 8;
		TotalCheckSum |= pData[5];
		TotalCheckSum <<= 8;
		TotalCheckSum |= pData[6];
		TotalCheckSum <<= 8;
		TotalCheckSum |= pData[7];

#ifdef FEATURE_DEVICE_FOTA_DEBUG
		strcpy(dbgbuff, "PART_0");
		index +=6;
#endif		
#ifdef FEATURE_LOG_SAVE
		Log_Save("PART0", 5, DOWNLINK);
#endif	
		Device_Fota_fwIn = 1;
		CurrWriteIndex = 0;
		Device_Fota_Status = DEVICE_FOTA_STATUS_PROGRESS;
		*(Device_FOTA_Status_Type*)FOTA_STATUS_ADDRESS = DEVICE_FOTA_STATUS_PROGRESS;
		Com_Lock_Release_Counter = FOTA_LOCK_RELEASE_TIME;
	}
	else if(	Device_Fota_fwIn == CurrDownloadIndex)// Data Block
	{
		ReceivedCheckSum = pData[2];
		ReceivedCheckSum <<= 8;
		ReceivedCheckSum |= pData[3];
		ReceivedCheckSum <<= 8;
		ReceivedCheckSum |= pData[4];
		ReceivedCheckSum <<= 8;
		ReceivedCheckSum |= pData[5];
		MeasuredCheckSum = crc32HW((uint8_t*)&pData[6], len - 6);
		if(ReceivedCheckSum == MeasuredCheckSum)
		{	
#ifdef FEATURE_DEVICE_FOTA_DEBUG		
			strcpy(dbgbuff, "PART  OK");
			dbgbuff[4]=CurrDownloadIndex + 0x30;
			index +=8;
#endif			
#ifdef FEATURE_LOG_SAVE
			Log_Save("PART OK", 7, DOWNLINK);
#endif	
			Device_Fota_fwIn++;
			for(temp16 = 6; temp16 < len; temp16++)
			{
				//ImageDownloadData[CurrWriteIndex++] = pData[temp16];
				__data20_write_char(DOWNLOAD_PACKAGE_START_ADDRESS+CurrWriteIndex, pData[temp16]);
				CurrWriteIndex++;
				CurrWriteIndex &= (DOWNLOAD_PACKAGE_MAX_SIZE - 1);
			}
			if(CurrDownloadIndex== LastIndexNum)
			{
				Device_Fota_fwIn = 0;
				MeasuredCheckSum = crc32HW((uint8_t*)DOWNLOAD_PACKAGE_START_ADDRESS, CurrWriteIndex);
				
				if(TotalCheckSum == MeasuredCheckSum)
				{
#ifdef FEATURE_DEVICE_FOTA_DEBUG		
					strcpy(dbgbuff, "TOTAL OK");
					index +=8;
#endif					
#ifdef FEATURE_LOG_SAVE
					Log_Save("TOTAL OK", 8, DOWNLINK);
#endif	
					*(Device_FOTA_Status_Type*)FOTA_STATUS_ADDRESS = DEVICE_FOTA_STATUS_DOWNLOAD_COMPLETE;
					Device_Fota_Status = DEVICE_FOTA_STATUS_DOWNLOAD_COMPLETE;
					Save_Config();

					Cfun0_Cause = CFUN0_FOTA_UPDATE_READY;
					Com.bit.DelayedSendATCmd = 1;
					DelayedSendATCmdCount = 1;
					Next_AT_Case = _AT_CFUN0_NUM;	 //Com1.bit.At_Tx_start = 1 is called at RTCIV_RTCRDYIFG
				}
				else
				{
#ifdef FEATURE_DEVICE_FOTA_DEBUG		
					strcpy(dbgbuff, "TOTAL ERROR");
					index +=11;
#endif					
#ifdef FEATURE_LOG_SAVE
					Log_Save("TOTAL_CRC ERROR", 6, DOWNLINK);
#endif	
					Device_Fota_Result = DEVICE_FOTA_RESULT_INTEGRITY_FAILURE;
					*(Device_FOTA_Result_Type*)FOTA_RESULT_ADDRESS = DEVICE_FOTA_RESULT_INTEGRITY_FAILURE;
				}
			}
		}
		else
		{	
#ifdef FEATURE_DEVICE_FOTA_DEBUG		
			strcpy(dbgbuff, "PART  ERROR");
			dbgbuff[4]=CurrDownloadIndex + 0x30;
			index +=11;
#endif	
#ifdef FEATURE_LOG_SAVE
			Log_Save("PART_CRC ERROR", 6, DOWNLINK);
#endif
		}
	}
	else // Data 블력 순서가 꼬인 경우..
	{
#ifdef FEATURE_DEVICE_FOTA_DEBUG		
		strcpy(dbgbuff, "SEQ : ERROR");
		dbgbuff[3]=CurrDownloadIndex + 0x30;
		dbgbuff[5]=Device_Fota_fwIn + 0x30;
		index +=11;
#endif
#ifdef FEATURE_LOG_SAVE
		Log_Save("SEQ ERROR", 9, DOWNLINK);
#endif
	}
#ifdef FEATURE_DEVICE_FOTA_DEBUG
	dbgbuff[index++] = '\r';
	dbgbuff[index++] = '\n';
	SendNStringToUart1(dbgbuff, index);
#endif		
}
#endif

void UartCollisionCheck(void)
{
	Com.bit.Wait_OK_Rsponse = 0;
	Com.bit.AckWaiting = 0;
	Com1.bit.Cereg_MLW_Waiting = 0;
	
	Com3.bit.DelayedPostProcess = 1;
	DelayedPostProcessCounter = 0;
	if(T_data.Basic.Mem.Command == P_NORMAL_READ)
		ComWaitSig.bit.Ready_Normal = 1;
	else if (T_data.Basic.Mem.Command == P_EMC_READ)
		ComWaitSig.bit.Ready_EMC = 1;
	else if (T_data.Basic.Mem.Command == P_COM_READ)
		ComWaitSig.bit.Ready_Com = 1;
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
	else if (T_data.Basic.Mem.Command == P_NETWORK_PARAM_SEND)
		ComWaitSig.bit.Ready_NetworkParameter = 1;
#endif		
#ifdef FEATURE_DEVICE_FOTA_UPDATE
	else if (T_data.Basic.Mem.Command == P_DEVICE_FOTA_REPORT_SEND)
		ComWaitSig.bit.Ready_DevoceFotaReport = 1;
#endif
	T_data.Basic.Mem.Command =0;
}

void Uart0_Rx_Process(void)
{ 
	uint8_t 	rx_len;
	uint8_t 	temp_num;
	uint8_t 	*temp_ptr;
	int16_t 	loop;
	uint8_t 	Rx_Bcc1;
	uint8_t 	Rx_Bcc2;
	uint8_t 	log_save_len;
	uint8_t 	ID_ok;
	uint8_t 	X_bcc = 0;
	uint8_t 	S_bcc = 0;

	if(cus_strncmp( pRxDataArr[0]+13,"1,15",4)) // NACK
	{//AT+MLWDLDATA=1,15
		ICON_COMM_MEM ^= ICON_COMM;
		if(!FastEvent.all)
		{
			TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
			TA0CCTL2 = CCIE;
		}

		FastEvent.bit.Rx_Icon_On = 1;
		Rx_icon_on_Counter = 16;

		if(T_data.Basic.Mem.Command  != P_NORMAL_READ )//주기 메시지가 아닌  다른 메시지는 재 전송 한다..
		{
			Com1.bit.At_Tx_start = 1;   //nack 일때는 즉시 재전송한다..
		}
		else
		{
			Com3.bit.DelayedPostProcess =1;
			DelayedPostProcessCounter = DELAYED_POST_DEREG_WAITING_TIME;
		}
		
#ifdef FEATURE_LOG_SAVE
		Log_Save("1,15", 4,DOWNLINK);
#endif
	}
	else if(cus_strncmp( pRxDataArr[0]+13,"1,06",4))//  ACK
	{ // ACK는 Reset 용도 , OK는 restart의 용도.       
		Com.bit.AckWaiting = 0;	//ack가 왔다...
		ICON_COMM_MEM ^= ICON_COMM;
		if(!FastEvent.all)
		{
			TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
			TA0CCTL2 = CCIE;
		}
		FastEvent.bit.Rx_Icon_On = 1;
		Rx_icon_on_Counter = 16;          

		Com3.bit.DelayedPostProcess =1;
		DelayedPostProcessCounter = DELAYED_POST_DEREG_WAITING_TIME;

#ifdef FEATURE_LOG_SAVE
		Log_Save("1,06", 4, DOWNLINK);
#endif
		if(T_data.Basic.Mem.Command == P_NORMAL_READ)
		{
			Sent_Counter = Sending_Counter;
			SENT_COUNTER_Fram = Sending_Counter;
		}
		else if(T_data.Basic.Mem.Command == P_COM_READ)
			Buzzer_OneShot(BUZZER_RING_250MS_TICK);
		if(T_data.Basic.Mem.Command)  //ACK가 여러번 내려오는 경우가 있음..
		{
			T_data.Basic.Mem.Command = 0;
			T_data.Basic.Mem.Seq.no++;
		}
	}
	else 
	{
		rx_len = (*(pRxDataArr[0]+13) -'0')*10;
		rx_len += *(pRxDataArr[0]+14)-'0';

		temp_ptr = (uint8_t*)&(pRxDataArr[0][16]);

		for(loop = 0;  loop <rx_len-2; loop++) //BCC1 BCCC2 =2
		{
			temp_num = *temp_ptr++;
			*(R_data.Raw+loop) = (temp_num>  '9' ? (temp_num -0x37) : (temp_num -'0')); // -'A' +0xA =0x41-0x0A = 0x37
			*(R_data.Raw+loop) <<= 4;
			temp_num = *temp_ptr++;
			*(R_data.Raw+loop) |= (temp_num>  '9' ? (temp_num -0x37) : (temp_num -'0')); // -'A' +0xA =0x41-0x0A = 0x37

			X_bcc ^= *(R_data.Raw+loop);
			S_bcc += *(R_data.Raw+loop);
		} 

#ifdef FEATURE_LOG_SAVE
		log_save_len = ( rx_len > LOG_DATA_UNIT_LEN + 2) ? LOG_DATA_UNIT_LEN : rx_len -2;  //\r\n 는 저장할 필요가 없음..
		Log_Save(R_data.Raw, log_save_len, DOWNLINK);
#endif
		temp_num = *temp_ptr++;
		Rx_Bcc1= (temp_num> '9' ? (temp_num -0x37) : (temp_num -'0')); // -'A' +0xA =0x41-0x0A = 0x37
		Rx_Bcc1 <<= 4;
		temp_num = *temp_ptr++;
		Rx_Bcc1 |= (temp_num>  '9' ? (temp_num -0x37) : (temp_num -'0')); // -'A' +0xA =0x41-0x0A = 0x37

		temp_num = *temp_ptr++;
		Rx_Bcc2 = (temp_num>  '9' ? (temp_num -0x37) : (temp_num -'0')); // -'A' +0xA =0x41-0x0A = 0x37
		Rx_Bcc2 <<= 4;
		temp_num = *temp_ptr++;
		Rx_Bcc2 |= (temp_num>  '9' ? (temp_num -0x37) : (temp_num -'0')); // -'A' +0xA =0x41-0x0A = 0x37

		ID_ok = 1;
		for(loop = 0; loop < 8; loop++)
		{
			if(T_data.Basic.Mem.MeterID[loop] != R_data.Basic.Mem.MeterID[loop])
			{
				ID_ok = 0;
				break;
			}
		}
		if(( X_bcc == Rx_Bcc1) && ( S_bcc == Rx_Bcc2) && ID_ok)
		{
			if(R_data.Basic.Mem.Seq.no != Uart0LastRxSeqNo)
			{	
				if(T_data.Basic.Mem.Command == P_NORMAL_READ)
				{
					Sent_Counter = Sending_Counter;
					SENT_COUNTER_Fram = Sending_Counter;
				}
				else if(T_data.Basic.Mem.Command == P_COM_READ)
					Buzzer_OneShot(BUZZER_RING_250MS_TICK);
				T_data.Basic.Mem.Command = 0;
				T_data.Basic.Mem.Seq.no++;
				Com3.bit.Rx_Data_BCC_OK = 1;  //메시지를 처리하고 응답을 한다..
			}
			else
			{
				T_data.Basic.Mem.Seq.RetryCnt++;
				//if(T_data.Basic.Mem.Seq.RetryCnt <= Max_Data_Retry_Count)  // 이경우는 재시도 제한을 걸지 않는다..
					Com1.bit.At_Tx_start =1; //재 전송한다..
			}
			Com.bit.AckWaiting = 0;  //ack가 왔다...
			ICON_COMM_MEM ^= ICON_COMM;
			if(!FastEvent.all)
			{
				TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
				TA0CCTL2 = CCIE;
			}
			FastEvent.bit.Rx_Icon_On	 = 1;
			Rx_icon_on_Counter		 = 16; 
			Uart0LastRxSeqNo = R_data.Basic.Mem.Seq.no;
		}
		else
		{
			Log_Save("BCC Not Matched", 15,DOWNLINK);
			Com1.bit.At_Tx_start =1;
		}
	}
}

void Uart1_Rx_Process(void)
{
	//uint8_t loop_counter;
	int8_t i;
	uint8_t  XOR_Bcc1;
	uint8_t  SUM_Bcc2;
	uint8_t  R_Bcc1;
	uint8_t  R_Bcc2;
#ifdef CUSTOMER_G_TECH	
	uint8_t RxLen;
	uint8_t XorBcc = 0;
#endif	
	
	Com1.bit.Uart1_Rx_Ind =0;

	memcpy(R_data.Raw, Uart1_Rx_Buffer, Uart1_RX_Len);
	Uart1_RX_Len =0;
	if(cus_strncmp((char*)R_data.Raw, "AG+E", 4))
	{
		if(R_data.Raw[4] == 'C')
			ComWaitSig.bit.Ready_Com = 1;
		else
		{
			ComBlockEventFlag.bit.FTM_mode_flag = 1;
			Com1.bit.Uart1LogOn = 0;
			FTM_Display();
			SendNStringToUart1(_OK_ENTER, 4);
			CLR_LED;
		}
		return;
	}
#ifdef CUSTOMER_G_TECH
	if(R_data.Basic.GTmem.Stx == GTECH_STX)
	{
		for(i=1; i< 16; i++)
		{
			if(R_data.Basic.Raw[i] == GTECH_EXT)
				break;
		}
		if(i == 16) // unvalid data
			return;
		else
			RxLen = i + 1;


		for(i = 0; i< RxLen - 3; i++)
			XorBcc ^= R_data.Basic.Raw[i];
		

		XOR_Bcc1  = (XorBcc & 0xF0) >> 4;
		XOR_Bcc1 |=  0x30;
		SUM_Bcc2= (XorBcc & 0x0F);
		SUM_Bcc2 |=  0x30;

		R_Bcc1 = R_data.Basic.Raw[RxLen-3];
		R_Bcc2= R_data.Basic.Raw[RxLen-2];
		if((XOR_Bcc1 == R_Bcc1) && (SUM_Bcc2 == R_Bcc2))
		{
			Com1.bit.Uart1_Response = 1; // DPLC로 들어온 data 이므로 DPLC로 보낸다.
			Com3.bit.Uart1_GTECH_RxData_BCC_OK = 1;
			if(UartComLock.bit.Uart0_Com_Lock)	//Uart0으로 통신 중에 Uart1이 치고 들어오면.. uart0은 통신을 종료하고 재 시작하도록 한다..
				UartCollisionCheck();
		}
	}
	else
#endif
	if(R_data.Basic.Mem.Stx == STX)
	{	
		R_data.Basic.Mem.Lengh = __swap_bytes(R_data.Basic.Mem.Lengh);

		XOR_Bcc1 = SUM_Bcc2 =0;
		for(i=(R_data.Basic.Mem.Lengh + sizeof(basic_Mem))-1; i >= 0; i--)
		{
			XOR_Bcc1 ^= *(R_data.Raw +i);
			SUM_Bcc2 += *(R_data.Raw +i);
		}
		R_Bcc1 = R_data.Data.Raw[R_data.Basic.Mem.Lengh];
		R_Bcc2 = R_data.Data.Raw[R_data.Basic.Mem.Lengh+1];

		if((XOR_Bcc1 ==R_Bcc1) && (SUM_Bcc2 == R_Bcc2))
		{
			Com1.bit.Uart1_Response = 1; // DPLC로 들어온 data 이므로 DPLC로 보낸다.
			if(T_data.Basic.Mem.Command == P_NORMAL_READ )
			{
				Sent_Counter = Sending_Counter;
				SENT_COUNTER_Fram = Sending_Counter;
			}
			T_data.Basic.Mem.Seq.no++;							
			Com3.bit.Rx_Data_BCC_OK = 1;

			if(UartComLock.bit.Uart0_Com_Lock)	//Uart0으로 통신 중에 Uart1이 치고 들어오면.. uart0은 통신을 종료하고 재 시작하도록 한다..
				UartCollisionCheck();
		}
		else
			SendNStringToUart1(_ERROR, 5);
	}
}
#ifdef CUSTOMER_G_TECH
void Uart1_GTECH_RxData_Process(void) 
{
	uint32_t temp32;
	uint16_t tempBcd;
	uint16_t RxData;
	uint16_t TxData;

	uint8_t XorBcc = 0;
	uint8_t DataLen = 0;
	uint8_t i;
	Com3.bit.Uart1_GTECH_RxData_BCC_OK = 0;

	T_data.Basic.GTmem.Stx = GTECH_STX;
	
	switch( R_data.Basic.GTmem.Command)
	{
		case GTECH_Q_Q33_LITER_PER_HOUR_READ:
			T_data.Basic.GTmem.Command = GTECH_P_Q33_LITER_PER_HOUR_READ;
			tempBcd = Hex2Bcd16(OverQ3_Alarm_Flow_Speed_LiterPerHour/10);
			T_data.Basic.GTmem.Wdata[0] = tempBcd;
			T_data.Basic.GTmem.Wdata[1] = 0;
			DataLen = 6;
			break;
		case GTECH_Q_Q33_LITER_PER_HOUR_WRITE:
			tempBcd = R_data.Basic.GTmem.Wdata[0];
			RxData = Bcd2Hex(tempBcd);
			RxData *= 10;
			OverQ3_Alarm_Flow_Speed_LiterPerHour = RxData;
			*(uint16_t*)OVERQ3_ALARM_FLOW_SPEED_LITERPERHOUR_INFO = OverQ3_Alarm_Flow_Speed_LiterPerHour;
			T_data.Basic.GTmem.Command = GTECH_P_Q33_LITER_PER_HOUR_WRITE;
			DataLen = 2;
			if(DispState == OVER_FLOW_ALARM_SPEED_DISP_S)
				UpdateDisplay();
			break;

		case GTECH_Q_USED_LEAK_ALARM_SPEED_TIME_READ:
			T_data.Basic.GTmem.Command = GTECH_P_USED_LEAK_ALARM_SPEED_TIME_READ;
			tempBcd = Hex2Bcd16(Leak_Alarm_Speed_LiterPerHour);
			T_data.Basic.GTmem.Wdata[0] = (tempBcd << 0x08);
			tempBcd = Hex2Bcd16(LeakFlowMeasureTimeLimit);
			T_data.Basic.GTmem.Wdata[1] = tempBcd;
			DataLen = 6;
			break;

		case GTECH_Q_USED_LEAK_ALARM_SPEED_TIME_WRITE:
			tempBcd = R_data.Basic.GTmem.Raw[1];
			RxData = Bcd2Hex(tempBcd);
			Leak_Alarm_Speed_LiterPerHour = RxData;
			*(uint16_t*)LEAK_ALARM_SPEED_LITERPERHOUR_INFO = Leak_Alarm_Speed_LiterPerHour;
			//tempBcd = R_data.Basic.Raw[5];  //요자리는 무효한 값임..
			//tempBcd <<= 0x08;
			tempBcd = R_data.Basic.GTmem.Raw[2];
			RxData = Bcd2Hex(tempBcd);
			LeakFlowMeasureTimeLimit = RxData;
			T_data.Basic.GTmem.Command = GTECH_P_USED_LEAK_ALARM_SPEED_TIME_WRITE;
			DataLen = 2;
			if(DispState == LEAK_ALARM_FLOW_SPEED_DISP_S || DispState == LEAK_ALARM_MEASURE_TIME_DISP_S)
				UpdateDisplay();
			break;

		case GTECH_Q_PMODE_REVERT_TIME_READ:
			T_data.Basic.GTmem.Command = GTECH_P_PMODE_REVERT_TIME_READ;
			tempBcd = Hex2Bcd8(UnusedLeakRevertHour);
			T_data.Basic.GTmem.Wdata[0] = tempBcd;
			T_data.Basic.GTmem.Wdata[1] = 0;
			DataLen = 6;
			break;
			
		case GTECH_Q_PMODE_REVERT_TIME_WRITE:
			tempBcd = R_data.Basic.GTmem.Wdata[0];
			RxData = Bcd2Hex(tempBcd);
			if(RxData > 0xFF)
				RxData = 0xFF;
			UnusedLeakRevertHour = RxData;
			*(uint8_t*)UNUSED_LEAK_REVERT_HOUR_TIME_INFO = UnusedLeakRevertHour;
			T_data.Basic.GTmem.Command = GTECH_P_PMODE_REVERT_TIME_WRITE;
			DataLen = 2;
			if(DispState == UNUSED_LEAK_REVERT_TIME_DISP_S)
				UpdateDisplay();
			break;

		case GTECH_Q_USED_LEAK_ALARM_LITER_READ:
			T_data.Basic.GTmem.Command = GTECH_P_USED_LEAK_ALARM_LITER_READ;
			tempBcd = Hex2Bcd8(Leak_Alarm_Accumulated_Liter);
			T_data.Basic.GTmem.Wdata[0] = tempBcd<<0x08;
			T_data.Basic.GTmem.Wdata[1] = 0;
			DataLen = 6;
			break;

		case GTECH_Q_USED_LEAK_ALARM_LITER_WRITE:
			tempBcd = R_data.Basic.GTmem.Raw[1];
			RxData = Bcd2Hex(tempBcd);
			Leak_Alarm_Accumulated_Liter = (uint8_t)RxData;
			*(uint8_t*)LEAK_ALARM_ACCUMULATED_LITER_INFO = Leak_Alarm_Accumulated_Liter;
			Leak_Alarm_Rotate_Cnt = RxData * CalGearTblDenominator[CalGearIndex] / CalGearTblNumerator[CalGearIndex];
			T_data.Basic.GTmem.Command = GTECH_P_USED_LEAK_ALARM_LITER_WRITE;
			DataLen = 2;
			if(DispState == LEAK_ALARM_ACCUMULATED_LITER_DISP_S)
				UpdateDisplay();
			break;

		case GTECH_Q_CAL_GEAR_READ:
			T_data.Basic.GTmem.Command = GTECH_P_CAL_GEAR_READ;
			TxData = (CalGearIndex +1) * 500;
			tempBcd = Hex2Bcd16(TxData);
			T_data.Basic.GTmem.cwcData.cData1 = 0;
			T_data.Basic.GTmem.cwcData.wData = tempBcd;
			T_data.Basic.GTmem.cwcData.cData2 = 0;
			DataLen = 6;
			break;
			
		case GTECH_Q_CAL_GEAR_WRITE:
			temp32 = R_data.Basic.GTmem.LData >> 0x08;
			if(temp32 >  0x0500)
				CalGearIndex = 1;
			else
				CalGearIndex = 0;
			CalGearIndex_Fram = CalGearIndex;
			T_data.Basic.GTmem.Command = GTECH_P_CAL_GEAR_WRITE;
			DataLen = 2;
			if(DispState == CAL_GEAR_DISP_S)
				UpdateDisplay();
			break;	

		case GTECH_Q_PMODE_SET:
			ComBlockEventFlag.bit.Unused_test = 1;
#ifdef FEATURE_SUPPORT_REED_SWITCH			
			PrevPulseStateForUnusedTest = CurPulseState;
#endif
			T_data.Data.UnusedTestMode.Result = 0;
			UpdateDisplay();
			T_data.Basic.GTmem.Command = GTECH_P_PMODE_SET;
			DataLen = 2;
			break;
		case GTECH_Q_PMODE_UNSET:
			if(ComBlockEventFlag.bit.Error_State || ComBlockEventFlag.bit.Unused_test) 
			{
				Key.bit.ReturnLongConfirmed = 1;
				ReturnKeyProcess();
			}
			T_data.Basic.GTmem.Command = GTECH_P_PMODE_UNSET;
			DataLen = 2;
			break;

		case GTECH_Q_ACCUMULATED_LITER_READ:
			T_data.Basic.GTmem.Command = GTECH_P_ACCUMULATED_LITER_READ;
			T_data.Basic.GTmem.Wdata[0] = Dec_Counter_L;
			T_data.Basic.GTmem.Wdata[1] = Dec_Counter_H;
			DataLen = 6;
			break;

		case GTECH_Q_ACCUMULATED_LITER_WRITE:
			Dec_Counter_L = R_data.Basic.GTmem.Wdata[0];
			Dec_Counter_H =  R_data.Basic.GTmem.Wdata[1];
			Dec_Counter_L_Fram = Dec_Counter_L;
			Dec_Counter_H_Fram = Dec_Counter_H;
			T_data.Basic.GTmem.Command = GTECH_P_ACCUMULATED_LITER_WRITE;
			DataLen = 2;
			if((DispState == FLOW_ACCUMULATED_LITER_DISP_S) || (DispState == NORMAL_DISP_S && (Com3.bit.Uart1_On || Com3.bit.MeterValueDisplay)))
				UpdateDisplay();
			break;

		case GTECH_Q_INSTANCE_SPEED_READ:
			T_data.Basic.GTmem.Command = GTECH_P_INSTANCE_SPEED_READ;
			tempBcd = Hex2Bcd16Out24(InstantFlowSpeedLiterPerHour, (uint8_t*)&TxData);
			tempBcd >>= 4; // 
			tempBcd |= (TxData <<12);
			T_data.Basic.GTmem.Wdata[0] = tempBcd;
			T_data.Basic.GTmem.Wdata[1] = 0x00;
			DataLen = 6;
   			break;

		case GTECH_Q_UNUSED_TIME_READ:
			T_data.Basic.GTmem.Command = GTECH_P_UNUSED_TIME_READ;
			temp32 = UnusedTimeMin;
			temp32 *= 60; // convert second;
			temp32 = Hex2Bcd32(temp32);
			T_data.Basic.GTmem.LData = temp32;
			DataLen = 6;
			break;

#ifdef FEATURE_USING_LEAK_TIME_DETECT
		case GTECH_Q_USED_LEAK_TIME_READ:
			T_data.Basic.GTmem.Command = GTECH_P_USED_LEAK_TIME_READ;
			tempBcd = Hex2Bcd16(UsedLeakLimitTimerCnt);
			T_data.Basic.GTmem.Wdata[0] = tempBcd;
			T_data.Basic.GTmem.Wdata[1] = 0;
			DataLen = 6;
			break;
#endif

		case GTECH_Q_USED_LEAK_LITER_READ:
			T_data.Basic.GTmem.Command = GTECH_P_USED_LEAK_LITER_READ;
			TxData = 10* Leak_Measured_Rotate_Cnt *CalGearTblNumerator[CalGearIndex] /CalGearTblDenominator[CalGearIndex];
			T_data.Basic.GTmem.Wdata[0] = 0x0000;
			tempBcd = Hex2Bcd16(TxData);
			T_data.Basic.GTmem.Wdata[1] = tempBcd;
			DataLen = 6;
			break;

		case GTECH_Q_EVENT_STATUS_READ:
			T_data.Basic.GTmem.Command = GTECH_P_EVENT_STATUS_READ;
			T_data.Basic.GTmem.Wdata[0] = 0;
			T_data.Basic.GTmem.Wdata[1] = 0;
			if(St1.bit.UnusedGasLeak)
				T_data.Basic.GTmem.Raw[0] |= 0x04;
			if(St2.bit.UsedGasLeak)
				T_data.Basic.GTmem.Raw[0] |= 0x02;
			if(St1.bit.OverFlow)
				T_data.Basic.GTmem.Raw[0] |= 0x01;
			DataLen = 6;            
			break;

		default:
			return;
	}

	for(i = 0; i< DataLen; i++)
		XorBcc ^= T_data.Basic.Raw[i];

	if(DataLen)
	{	
		T_data.Basic.Raw[DataLen++]  = (XorBcc & 0xF0) >> 4;
		T_data.Basic.Raw[DataLen] |=  0x30;
		T_data.Basic.Raw[DataLen++]= (XorBcc & 0x0F);
		T_data.Basic.Raw[DataLen] |=  0x30;
		T_data.Basic.Raw[DataLen++] = GTECH_EXT;
		SendNStringToUart1((char*)T_data.Basic.Raw,  DataLen);
	}
}
#endif

// 정상적으로 받은 DATA를 가지고 저장과 처리 tX도 한다.
void Rx_Data_Process(void)  
{
	//uint8_t temp_01;
	uint16_t u16_temp;
	Com3.bit.Rx_Data_BCC_OK = 0;
	switch( R_data.Basic.Mem.Command)
	{
		case Q_NORMAL_READ:
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT	
		if(Com1.bit.Uart1_Response)
		{	
			u16_temp = Make_Periodic_Data();
			Make_TX_Frame(u16_temp ,P_NORMAL_READ);
		}
		else
		{
			T_data.Basic.Mem.Command = P_NORMAL_READ;
			if(AT_case != _AT_MLWDATA_SENDING)	//AT_Case 가 Sending 중일 때.  (MLW Event는 FOTA로 인해 변경될 수 있으므로 사용하면 안됨..)
				AT_case = _AT_NUM;
			Com1.bit.At_Tx_start = 1;
		}
#else
			u16_temp = Make_Periodic_Data();
			Make_TX_Frame(u16_temp ,P_NORMAL_READ);
#endif			
			break;
		case Q_MODIFY_SUM: 
			Dec_Counter_H = __swap_bytes(R_data.Data.Modify_Sum.Mofify_Flow_H);// menory의 구조상의 문제. MSB <> LSB  
			Dec_Counter_L = __swap_bytes(R_data.Data.Modify_Sum.Mofify_Flow_L);// menory의 구조상의 문제. MSB <> LSB
			Dec_Counter_H_Fram = Dec_Counter_H;
			Dec_Counter_L_Fram = Dec_Counter_L;
#ifdef FEATURE_SUPPORT_REED_SWITCH
			InitialForwardStateCnt();
#endif
#ifdef FEATURE_SUPPORT_LC_SENSOR
			LCInitialForwardStateCnt();
#endif
			GearRotationNum = GEAR_ROTATE_INITIAL_NUM;
			T_data.Data.Modify_Sum.Mofify_Flow_H = R_data.Data.Modify_Sum.Mofify_Flow_H;
			T_data.Data.Modify_Sum.Mofify_Flow_L = R_data.Data.Modify_Sum.Mofify_Flow_L;

			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			if((DispState == FLOW_ACCUMULATED_LITER_DISP_S) || (DispState == NORMAL_DISP_S && (Com3.bit.Uart1_On || Com3.bit.MeterValueDisplay)))
				UpdateDisplay();

			Make_TX_Frame(P_MODIFY_SUM_LENGH ,P_MODIFY_SUM);
			break;
		case Q_TIME_SYNC:
			Com.bit.TimeDataReceived = 1;
			RTCCTL13 |= RTCHOLD;
			while(!(RTCCTL13 & RTCRDY)); //Real-time clock ready
			RTCYEAR = (0xFF00 & RTCYEAR ) | R_data.Data.SYNC_Time.ymdhms.Year;  // Year = 0x2017
			RTCMON = R_data.Data.SYNC_Time.ymdhms.Month;                        // Month = 0x03 = Mar
			RTCDAY = R_data.Data.SYNC_Time.ymdhms.Day;                          // Day = 0x01 = 1th
			RTCHOUR= R_data.Data.SYNC_Time.ymdhms.Hours;                        // Hour = 0x10
			RTCMIN = R_data.Data.SYNC_Time.ymdhms.Min;                          // Minute = 0x32
			RTCSEC = R_data.Data.SYNC_Time.ymdhms.Sec;                          // Seconds = 0x45      
			RTCCTL13 &= ~(RTCHOLD);									// Start RTC	 

			T_data.Data.SYNC_Time.ymdhms.Year = R_data.Data.SYNC_Time.ymdhms.Year;
			T_data.Data.SYNC_Time.ymdhms.Month = R_data.Data.SYNC_Time.ymdhms.Month;
			T_data.Data.SYNC_Time.ymdhms.Day = R_data.Data.SYNC_Time.ymdhms.Day;
			T_data.Data.SYNC_Time.ymdhms.Hours = R_data.Data.SYNC_Time.ymdhms.Hours;
			T_data.Data.SYNC_Time.ymdhms.Min = R_data.Data.SYNC_Time.ymdhms.Min;
			T_data.Data.SYNC_Time.ymdhms.Sec = R_data.Data.SYNC_Time.ymdhms.Sec; 

#ifdef FEATURE_PERSISTANT_COMM_TIMING_SYNC
			ComSaveAutoTimingSync();
#endif
			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_TIME_SYNC_LENGH ,P_TIME_SYNC);
			break;
		case Q_COM_INERVAL_SET:
			if(R_data.Data.Interval.min_H == 0 &&  R_data.Data.Interval.min_M == 0 && R_data.Data.Interval.min_L == 0 )  // 0 이면 현재 주기 전송
			{
				u16_temp = Hex2Bcd16( Com_inertval_MIN );
				T_data.Data.Interval.min_L = (u16_temp & 0xFF);
				u16_temp>>= 8;
				T_data.Data.Interval.min_M = (u16_temp & 0xFF);
				u16_temp>>= 8;
				T_data.Data.Interval.min_H = (u16_temp & 0xFF);        
			}
			else
			{
				Com_inertval_MIN = (R_data.Data.Interval.min_H & 0x0F)*10000 + ((R_data.Data.Interval.min_M & 0xF0)>>4)*1000 +  (R_data.Data.Interval.min_M & 0x0F)*100 + ((R_data.Data.Interval.min_L& 0xF0)>>4)*10 + (R_data.Data.Interval.min_L & 0x0F);
				*(uint16_t*)COM_INTTERVAL_INFO = Com_inertval_MIN;

				T_data.Data.Interval.min_H = R_data.Data.Interval.min_H;
				T_data.Data.Interval.min_M = R_data.Data.Interval.min_M;
				T_data.Data.Interval.min_L = R_data.Data.Interval.min_L; 
#ifdef FEATURE_PERSISTANT_COMM_TIMING_SYNC
				if(Com_inertval_MIN_Counter> Com_inertval_MIN) //주기 값이 적을 경우에는 현재 시간이 count 0가 되는 지점이므로...gap이 된다..
					ComWaitSig.bit.Ready_Normal = 1;	//아래 count 값을 초기화 하므로.. 여기서 설정해야 한다..
				u16_temp = ConvertRTC2Minute();
				ComMinCntOffset_Fram = u16_temp % Com_inertval_MIN;
				Com_inertval_MIN_Counter = 0;	//통신에 의한 것도 있을 수 있으므로..초기화 한다..
#endif
			}
			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_COM_INERVAL_SET_LENGH ,P_COM_INERVAL_SET);
			break;
		case Q_SAVE_INTVAL_SET:
			if(R_data.Data.CheckDataU16 == 0) 
			{
				u16_temp = Hex2Bcd16( Save_Interval_MIN );
				T_data.Data.ReadSave_Interval.min_L = (u16_temp & 0xFF);
				u16_temp>>= 8;
				T_data.Data.ReadSave_Interval.min_H = (u16_temp & 0xFF);        
			}
			else
			{
				Save_Interval_MIN = (R_data.Data.ReadSave_Interval.min_H >>4) *1000 + (R_data.Data.ReadSave_Interval.min_H &0x0F) *100 + ((R_data.Data.ReadSave_Interval.min_L >>4) *10 + (R_data.Data.ReadSave_Interval.min_L &0x0F));
				*(uint16_t*)READ_INTTERVAL_INFO = Save_Interval_MIN;

				T_data.Data.ReadSave_Interval.min_H = R_data.Data.ReadSave_Interval.min_H;
				T_data.Data.ReadSave_Interval.min_L = R_data.Data.ReadSave_Interval.min_L;
#ifdef FEATURE_PERSISTANT_COMM_TIMING_SYNC
				if(Save_Interval_MIN_Counter> Save_Interval_MIN) //주기 값이 적을 경우에는 현재 시간이 count 0가 되는 지점이므로...gap이 된다..
				{
					if(!ADC_Status)
						ADC_Status = ADC_INIT; 							// 수정 
					Stflag.bit.Save_GasFlow_Data_Ind = 1;	//아래 count 값을 초기화 하므로.. 여기서 설정해야 한다..
				}
				u16_temp = ConvertRTC2Minute();
#ifdef FEATURE_ABSOLUTE_TIME_SAVE_DATA
				Save_Interval_MIN_Counter = u16_temp % Save_Interval_MIN;
#else
				SaveMinCntOffset_Fram = u16_temp % Save_Interval_MIN;
				Save_Interval_MIN_Counter = 0;	//통신에 의한 것도 있을 수 있으므로..초기화 한다..
#endif	
#endif
			} 
			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;
			Make_TX_Frame(P_READ_SAVE_INTVAL_SET_LENGH ,P_READ_SAVE_INTVAL_SET); 
			break;
		case Q_PRESSURE_INTVAL_SET:
			if(R_data.Data.CheckDataU16 == 0 ) 
			{
				u16_temp= Hex2Bcd16( Pressure_inteval_MIN );
				T_data.Data.Pressure_Interval.min_L = (u16_temp & 0xFF);
				u16_temp>>= 8;
				T_data.Data.Pressure_Interval.min_H = (u16_temp & 0xFF);        
			}
			else
			{
				Pressure_inteval_MIN = (R_data.Data.Pressure_Interval.min_H >>4) *1000 + (R_data.Data.Pressure_Interval.min_H &0x0F) *100 + ((R_data.Data.Pressure_Interval.min_L >>4) *10 + (R_data.Data.Pressure_Interval.min_L &0x0F));
				*(uint16_t*)PRESS_INTTERVAL_INFO = Pressure_inteval_MIN;

				T_data.Data.Pressure_Interval.min_H = R_data.Data.Pressure_Interval.min_H;
				T_data.Data.Pressure_Interval.min_L = R_data.Data.Pressure_Interval.min_L;
#ifdef FEATURE_PRESSURE_PERIOD_CONTROL_VALVE_TEST
				if(Pressure_inteval_MIN == 60)
					Close_Valve();
				else
					Open_Valve();
#endif
			} 
			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_PRESSURE_INTVAL_SET_LENGH ,P_PRESSURE_INTVAL_SET);
			break;
		case Q_RETRY_TIME_SET:
			if(R_data.Data.Retry.RetryCnt == 0)
				T_data.Data.Retry.RetryCnt =Max_Data_Retry_Count;     
			else
			{
				Max_Data_Retry_Count = R_data.Data.Retry.RetryCnt;
				*(uint8_t*)RETRY_COUNTER_FRAM = Max_Data_Retry_Count;
				T_data.Data.Retry.RetryCnt = Max_Data_Retry_Count;
			} 
			T_data.Data.Retry.Reserved = 0;
			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_REQ_RETRY_TIME_LENGH ,P_REQ_RETRY_TIME); 
			break;
		case Q_MODEM_B_SET_DAY:
			if(Stflag.bit.Battery_set == 0)
			{
				Battery_Set_yy = T_data.Data.B_Set.Year = R_data.Data.B_Set.Year;
				Battery_Set_mm = T_data.Data.B_Set.Month = R_data.Data.B_Set.Month;
				Battery_Set_dd = T_data.Data.B_Set.Day = R_data.Data.B_Set.Day;
				Stflag.bit.Battery_set = 1;
			}
			else
			{
				T_data.Data.B_Set.Year = Battery_Set_yy;
				T_data.Data.B_Set.Month = Battery_Set_mm;
				T_data.Data.B_Set.Day = Battery_Set_dd;
			}
			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_MODEM_B_SET_DAY_LENGH ,P_MODEM_B_SET_DAY);       
			break;
		case Q_METER_SETUP_R:
			T_data.Data.Setup_R.Meter_Jong = Meter_Jong;
			T_data.Data.Setup_R.Meter_Type = Meter_Type_Arr[2];

			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_METER_SETUP_R_LENGH ,P_METER_SETUP_R);       
			break;
		case Q_METER_SETUP_W:
			if(R_data.Data.Setup_W.WritePassWord == WRITE_PASSWORD)
			{
				Meter_Jong = R_data.Data.Setup_W.Meter_Jong;
				Meter_Type_Arr[0] = '0';
#ifdef CUSTOMER_DAE_HAN				
				Meter_Type_Arr[1] = '0';
#elif defined CUSTOMER_G_TECH
				Meter_Type_Arr[1] = '1';
#elif defined CUSTOMER_DAE_SUNG
				Meter_Type_Arr[1] = '2';
#endif
				Meter_Type_Arr[2] = R_data.Data.Setup_W.Meter_Type; 
				MeterTypeParameterInit();
				T_data.Data.Setup_W.Result = 0;
				*(uint8_t*)METER_JONG_INFO = Meter_Jong;
				memcpy((uint8_t*)(METER_TYPE_INFO), Meter_Type_Arr, 3);
				*(uint16_t*)CIMI_INFO = 0xFF;
			}
			else 
			{
				T_data.Data.Setup_W.Result = 1;
			}
			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_METER_SETUP_W_LENGH ,P_METER_SETUP_W);
			break;
		case Q_STATUS_NOW:
			Make_Instance_Data();
			Make_TX_Frame(P_COM_LENGH ,P_COM_READ);				
			break;
		case Q_UNUSED_TEST_MODE:
			if(R_data.Data.UnusedTestMode.WritePassWord == WRITE_PASSWORD)
			{
				ComBlockEventFlag.bit.Unused_test = 1;
#ifdef FEATURE_SUPPORT_REED_SWITCH							
				PrevPulseStateForUnusedTest = CurPulseState;
#endif
				T_data.Data.UnusedTestMode.Result = 0;
				UpdateDisplay();
			}
			else
				T_data.Data.UnusedTestMode.Result = 1;

			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_UNUSED_TEST_MODE_LENGTH , P_UNUSED_TEST_MODE);
			break;

		case Q_All_ALARM_OFF:
			if(R_data.Data.AlarmOff.WritePassWord== WRITE_PASSWORD)
			{	
				if(ComBlockEventFlag.bit.Error_State || ComBlockEventFlag.bit.Unused_test) 
				{
					Key.bit.ReturnLongConfirmed = 1;
					ReturnKeyProcess();
				}
				T_data.Data.AlarmOff.Result = 0;
			}
			else
				T_data.Data.AlarmOff.Result = 1;

			T_data.Basic.Mem.Packet.Next = 0;
			T_data.Basic.Mem.Packet.no = 1;

			Make_TX_Frame(P_All_ALARM_OFF_LENGTH , P_All_ALARM_OFF);
			break;
	}  
}

void Make_TX_Frame(uint16_t data_len, uint8_t command)
{
	uint16_t FrameLength;
	int16_t loop;

	uint8_t Bcc1_Xor =0;
	uint8_t Bcc2_Sum =0;
	
	NbIot_MeterID_Update();
	T_data.Basic.Mem.Command = command;
	T_data.Basic.Mem.Lengh = __swap_bytes(data_len);
	
	if(!Com1.bit.Uart1_Response)
	{
#ifdef FEATURE_UART_TX_INTERRUPT_SENDING
		FrameLength	= sizeof(basic_Mem) + data_len + 2; //BCC1+BCC2
		if(FrameLength >= 100)
		{
			strcpy(T_data.SendCommandHeader.AtComLenComma ,_AT_MLWULDATA_STR);
			T_data.SendCommandHeader.AtComLenComma[13] = (FrameLength/100) + '0';
			FrameLength %= 100;
		}
		else
			strcpy(T_data.SendCommandHeader.AtComLenComma +1 ,_AT_MLWULDATA_STR);
		
		T_data.SendCommandHeader.AtComLenComma[14] = FrameLength/10  + '0';
		T_data.SendCommandHeader.AtComLenComma[15] = (FrameLength %10) + '0';
		T_data.SendCommandHeader.AtComLenComma[16] = ',';
#endif			
		if(AT_case != _AT_MLWDATA_SENDING)	//AT_Case 가 Sending 중일 때.  (MLW Event는 FOTA로 인해 변경될 수 있으므로 사용하면 안됨..)
			AT_case = _AT_NUM;
		Com1.bit.At_Tx_start = 1;
	}
	else
	{  
		FrameLength = sizeof(basic_Mem) + data_len;
		for(loop = FrameLength-1; loop >= 0; loop--)
		{
			Bcc1_Xor ^=*(T_data.Basic.Raw+loop);
			Bcc2_Sum +=*(T_data.Basic.Raw+loop);
		}

		T_data.Basic.Raw[FrameLength++] =Bcc1_Xor;
		T_data.Basic.Raw[FrameLength++] =Bcc2_Sum;

		SendNStringToUart1((char*)T_data.Basic.Raw,  FrameLength);
	}
}



uint16_t Make_Periodic_Data(void )
{  
	uint16_t length = 0;
	Sending_Counter = Sent_Counter;         // 마지막 주소 카운터  

	T_data.Basic.Mem.Packet.no = 0;

	while(Sending_Counter != Save_Counter)
	{
		memcpy(T_data.Data.Normal+T_data.Basic.Mem.Packet.no, GasMeterData + Sending_Counter, BYTE_PER_ONE_PACKET);

		length +=BYTE_PER_ONE_PACKET; 
		T_data.Basic.Mem.Packet.no++;
		Sending_Counter++;
		Sending_Counter &= GAS_DATA_SAVE_MASK;
		if(T_data.Basic.Mem.Packet.no >= SEND_PACKET_NUM_MAX)
			break;
	}
	if(T_data.Basic.Mem.Packet.no == 0)
	{
		memcpy(T_data.Data.Normal, GasMeterData+((Sending_Counter -1)&GAS_DATA_SAVE_MASK), BYTE_PER_ONE_PACKET);
		length =BYTE_PER_ONE_PACKET; 
		T_data.Basic.Mem.Packet.no = 1; 
	}
	if(Sending_Counter != Save_Counter)
		T_data.Basic.Mem.Packet.Next = 1;
	else
		T_data.Basic.Mem.Packet.Next = 0;
	return length;
}

void Make_Instance_Data(void)
{
	T_data.Basic.Mem.Packet.Next = 0;
	T_data.Basic.Mem.Packet.no = 1;
	Save_GaseData_InMemory(&T_data.Data.Normal[0], 1);
}

void ComWaitSigProcess(void)
{
	uint16_t length;
    UartComLock.bit.Uart0_Com_Lock = 1;
	Com_Lock_Release_Counter	 = COM_LOCK_RELEASE_TIME;
	Uart0LastRxSeqNo = 0xFF;

//	T_data.Basic.Mem.Seq.RetryCnt=0;
	NbIot_MeterID_Update();
	if(ComWaitSig.bit.Ready_EMC)
	{
		ComWaitSig.bit.Ready_EMC = 0; 
		Make_Instance_Data();
		Make_TX_Frame(P_EMC_LENGH ,P_EMC_READ);	
	}
	else if(ComWaitSig.bit.Ready_Com )
	{
		ComWaitSig.bit.Ready_Com = 0;
		Make_Instance_Data();
		Make_TX_Frame(P_COM_LENGH ,P_COM_READ);				
	}
	else if(ComWaitSig.bit.Ready_Normal)
	{	
		ComWaitSig.bit.Ready_Normal = 0;
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT	
		if(Com1.bit.Uart1_Response)
		{ 
			length = Make_Periodic_Data();
			Make_TX_Frame(length ,P_NORMAL_READ);
		}
		else
		{
			T_data.Basic.Mem.Command = P_NORMAL_READ;
			if(AT_case != _AT_MLWDATA_SENDING)	//AT_Case 가 Sending 중일 때.  (MLW Event는 FOTA로 인해 변경될 수 있으므로 사용하면 안됨..)
				AT_case = _AT_NUM;
			Com1.bit.At_Tx_start = 1;
		}
#else
			length = Make_Periodic_Data();
			Make_TX_Frame(length ,P_NORMAL_READ);
#endif			
	}
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
	else if(ComWaitSig.bit.Ready_NetworkParameter)
	{	
		ComWaitSig.bit.Ready_NetworkParameter = 0;
		AT_case = _AT_UDP_SOCKET_CREATE;
		Com1.bit.At_Tx_start = 1;
	}
#endif	
#ifdef FEATURE_DEVICE_FOTA_UPDATE
	else if(ComWaitSig.bit.Ready_DevoceFotaReport)
	{	
		ComWaitSig.bit.Ready_DevoceFotaReport = 0;
		AT_case = _AT_DEVICE_FOTA_STATUS_REPORT;
		Com1.bit.At_Tx_start = 1;
	}
#endif
}


#ifdef FEATURE_ENCRYPTION_SUPPORT
void Select_Command_Send(void)
{
	memcpy(T_data.Data.LongData.Buffer, _AT_CSIM_STR, _AT_CSIM_STR_LEN);
	memcpy(T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN, _AT_CSIM_SELECT_COMMAND, _AT_CSIM_SELECT_COMMAND_LEN);
	SendNStringToUart0((char*)T_data.Data.LongData.Buffer, _AT_CSIM_STR_LEN + _AT_CSIM_SELECT_COMMAND_LEN, 0);
}

void Symmetrric_Authenticate_Command_Send(char* pSRandom, char* pSCrypto)
{
	memcpy(T_data.Data.LongData.Buffer, _AT_CSIM_STR, _AT_CSIM_STR_LEN);
	memcpy(T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN, "42,", 3);
	memcpy(T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN+3,_CSIM_SYM_AUTH_COMMAND , _CSIM_SYM_AUTH_COMMAND_LEN);
	memcpy(T_data.Data.LongData.Buffer +  _AT_CSIM_STR_LEN+3+_CSIM_SYM_AUTH_COMMAND_LEN, pSRandom, 16);
	memcpy(T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN+3+_CSIM_SYM_AUTH_COMMAND_LEN + 16, pSCrypto, 16);
	memcpy(T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN+3+_CSIM_SYM_AUTH_COMMAND_LEN + 16 +16 , "\r\n",2);
	SendNStringToUart0((char*)T_data.Data.LongData.Buffer,  _AT_CSIM_STR_LEN+3+_CSIM_SYM_AUTH_COMMAND_LEN + 16 +16+2, 0);
}

void Put_Key_Command_Send(char* pEncDevMasterKey, char* pMac)
{
	memcpy(T_data.Data.LongData.Buffer, _AT_CSIM_STR, _AT_CSIM_STR_LEN);
	memcpy(T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN, "106,", 4);
	memcpy(T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN+4,_CSIM_PUT_KEY_COMMAND , _CSIM_PUT_KEY_COMMAND_LEN);
	memcpy(T_data.Data.LongData.Buffer +  _AT_CSIM_STR_LEN+4+_CSIM_SYM_AUTH_COMMAND_LEN, pEncDevMasterKey, 64); 
	memcpy(T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN+4+_CSIM_SYM_AUTH_COMMAND_LEN + 64, pMac, 32);
	strcpy((char*)T_data.Data.LongData.Buffer + _AT_CSIM_STR_LEN+4+_CSIM_SYM_AUTH_COMMAND_LEN + 64 +32 , "\r\n");
	SendNStringToUart0((char*)T_data.Data.LongData.Buffer,  _AT_CSIM_STR_LEN+4+_CSIM_SYM_AUTH_COMMAND_LEN + 64 +32+2, 0);
}


void GCM_Encryption_Command_Send(char* pPlaindata, uint16_t PlaindataLen)
{
	uint16_t SendDataLen;
	uint16_t index = 0;

	memcpy(T_data.Data.LongData.Buffer, _AT_CSIM_STR, _AT_CSIM_STR_LEN);
	index = _AT_CSIM_STR_LEN;

	SendDataLen = PlaindataLen*2 + _CSIM_GCM_ENCRYPTION_COMMAND_LEN + _AAD_DATA_STR_LEN;
	
	if(SendDataLen >=100)
	{
		T_data.Data.LongData.Buffer[index++] = SendDataLen /100+'0';
		SendDataLen %= 100;
	}
	T_data.Data.LongData.Buffer[index++] = SendDataLen /10 +'0';
	T_data.Data.LongData.Buffer[index++] =(SendDataLen %10) + '0';
	T_data.Data.LongData.Buffer[index++] =',';

	memcpy(T_data.Data.LongData.Buffer +index, _CSIM_GCM_ENCRYPTION_COMMAND , _CSIM_GCM_ENCRYPTION_COMMAND_LEN);
	index += _CSIM_GCM_ENCRYPTION_COMMAND_LEN;
	
	memcpy(T_data.Data.LongData.Buffer+index, _AAD_DATA_STR, _AAD_DATA_STR_LEN);
	index += _AAD_DATA_STR_LEN;

	ConvertData2HexStringReverse(T_data.Data.LongData.Buffer+index, (uint8_t*)pPlaindata, PlaindataLen);

	index += (PlaindataLen*2);
	strcpy((char*)T_data.Data.LongData.Buffer+index, "\r\n");
}
#endif

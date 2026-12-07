#ifndef __PROTOCOL_H__
#define  __PROTOCOL_H__

#include "Cust_lgit_target.h"
#include "AT_command.h"
#include "FotaAddressDef.h"

//#include "typedef_SM.h"
/*
DH-PRTCL-002 
VER 1.21
2017 February 24
9600 bps 1 8 Non-parity 1
１인용 표준
2016-02-18 부터 시행되는 “명령어 기반 전자식 가스미터 통신 관련 물리적 구조 및 프로토콜” 표준번호:
KS-B-5000: 2016 을 기준으로 작성하였으며 무선 통신망을 추가하였음.
２정의
２-１IoT Server
통신망의 최상위단으로서 계기의 자료를 클라이언트 통하여 자료를 취합하며 클라이언트를 통하여 각각의
계기로 명령을 전달하는 서버이다.
２-２계기
서비스를 제공하는 장치. 일반적으로 계기는 요청된 데이터를 요청된 데이터를 제공하거나 요청된 기능을
수행하는 계기로서 동작한다.
２-３클라이언트
계기에 서비스를 요청하는 장치. 일반적으로 계기 관련 정보를 취득하여 부가 서비스를 제공하기 위한
데이터 수집장치를 의미한다.
３수신 데이터 검증
３-１COMMAND TYPE 필드의 Bit 7 이 1 인경우, ACK 프레임이므로 함께 연결된 다른 디바이스들은
무시한다.
３-２COMMAND TYPE 필드의 Bit 7 이 0 인경우, DEVICE ID 와 SUB-ID 가 자신의 제어 대상이 아닌
경우에는 무시한다.
３-３제어 대상이 자신인 경우에는 BCC1 과 BCC2 를 검증한 후 COMMAND 를 실행하고 ACK 한다.
３-４BCC 가 일치하지 않으면 명령어 수행을 하지않으며 응답도 하지 않는다.
*/

//４-１데이터 프레임 기본 구조
//STX|Meter ID|Seq.No|DEVICE ID|Packet No|COMMAND TYPE|LENGTH(2 Byte)|DATA N|BCC1|BCC2
// 1            8          1             1               1                   1                        2                    N         1         1

#define			MD5_HASH_BUFFER_SIZE		128




#define			ONE_DAY_MINUETE			1440	// 24*60 

#define			MAX_SW_RESET_CNT			1	//

#define			MAX_HW_RESET_CNT			1	//

#define			WAIT_TIME_AFTER_HW_RESET_LOW			3	//
#define			WAIT_TIME_AFTER_HW_RESET_HIGH		16	//

#define			COMMAND_MAX_RETRY_CNT			2	//
#define			MLWULDATA_GUARD_TIME			1	// 1second
#define			COM_LOCK_RELEASE_TIME			360//15min //10 min   300	// 5min
#define			FOTA_LOCK_RELEASE_TIME		900//15min //10 min   300	// 5min

#define 		POWER_ON_TIME_SAVE_MAX_NUM			8


#ifdef FEATURE_SEND_PACKET_MAX_20
#define 		SEND_PACKET_NUM_MAX			20
#else
#define 		SEND_PACKET_NUM_MAX			10
#endif

#define			GAS_DATA_SAVE_MASK	(GAS_DATA_SAVE_MAX_NUM - 1)
#define			LOG_DATA_MASK				(LOG_DATA_MAX_SIZE - 1)

#ifdef FEATURE_LOG_SAVE
#define			LOG_DATA_UNIT_LEN 				20
#define			LOG_DATA_MLW_TX_LEN			35
#endif

#define 		WAITING_TIME_MODULE_INIT	60//30
#define 		WAITING_TIME_OTA_PROVISIOING	120
#define 		WAITING_TIME_AFTER_PROVISIOING	30



#define 		NRB_RETRY_WAITING_TIME		10
#define 		MLWULDATA_ACK_WAITING_TIME		40
#define 		RETRY_WAITING_TIME_1SEC		1
#define 		RETRY_WAITING_TIME_3SEC		3
#define 		RETRY_WAITING_TIME_5SEC		5


#define 		WAITING_TIME_DEVICE_FOTA_OBSERVE	8



#ifdef FEATURE_DEVICE_FOTA_UPDATE
#define 		TX_DATA_RXBUFF_MAX	1050
#endif

#define 		UART0_RXBUFF_MAX	68

#define			DATA_PTR_CNT_MAX	16

#define 		UART1_RXBUFF_MAX	32


#define 		CEREG_WAITING_TIME		45
#define 		BOOT_STRAP_WAITING_TIME		40
#define 		LWM2M_OBSERVE_WAITING_TIME		40
#define 		DEVICE_FOTA_DATA_RECEIVE_WAITING_TIME	30
#define 		MODULE_FOTA_FINISH_WAITING_TIME		60    // FOTA 가 끝난 후 60 초 동안 대기한다..
#ifdef FEATURE_MLWDEREG_EVERY_SENDING
#define 		DELAYED_POST_DEREG_WAITING_TIME		3
#else
#define 		DELAYED_POST_DEREG_WAITING_TIME		0
#endif
#define 		MODULE_FOTA_OBSERVATION_WAITING_TIME		5

#define 		DEVICE_FOTA_UPDATE_GUARD_TIME			2  // 2초 

#define			MLW_COMMAND_COMMAN_MAX_LEN			17


#ifdef FEATURE_LOG_SAVE
#define 		UPLINK 			0x80
#define 		DOWNLINK 	0x00
#endif


#define 		DEVICE_ID		0x39


#define         UNIT_PULSE      250  // 1 PULSE 250cc 
#define         STX             0xF7
#define         ACK             0x06
#define         NACK            0x15

//4-１-４DEVICE ID
#define         E_METER         0x31
#define         COLD_WATER      0x32
#define         HOT_WATER       0x33
#define         HEAT_METER      0x34
#define         COLD_HEAT_METER      0x35
#define         EX1             0x36
#define         EX2             0x37
#define         EX3             0x38
#define         GAS_METER       0x39
#define         HEAT_PRESS_CAL  0x41
#define         MAKSIK          0x42
#define         EX4             0x43
#define         EX5             0x44
#define         EX6             0x45
#define         EX7             0x46
#define         EX8             0x47
#define         EX9             0x48
#define         EX10            0x49

#define 		GTECH_STX			0xA2
#define 		GTECH_Q_Q33_LITER_PER_HOUR_READ  0x51
#define 		GTECH_P_Q33_LITER_PER_HOUR_READ  0x61

#define 		GTECH_Q_Q33_LITER_PER_HOUR_WRITE  0x41
#define 		GTECH_P_Q33_LITER_PER_HOUR_WRITE  0xAA

#define 		GTECH_Q_USED_LEAK_ALARM_SPEED_TIME_READ  0x55
#define 		GTECH_P_USED_LEAK_ALARM_SPEED_TIME_READ  0x65

#define 		GTECH_Q_USED_LEAK_ALARM_SPEED_TIME_WRITE  0x45
#define 		GTECH_P_USED_LEAK_ALARM_SPEED_TIME_WRITE  0xAA

#define 		GTECH_Q_PMODE_REVERT_TIME_READ  0x56
#define 		GTECH_P_PMODE_REVERT_TIME_READ  0x66

#define 		GTECH_Q_PMODE_REVERT_TIME_WRITE  0x46
#define 		GTECH_P_PMODE_REVERT_TIME_WRITE  0xAA

#define 		GTECH_Q_USED_LEAK_ALARM_LITER_READ  0x5E
#define 		GTECH_P_USED_LEAK_ALARM_LITER_READ  0x6E

#define 		GTECH_Q_USED_LEAK_ALARM_LITER_WRITE  0x4E
#define 		GTECH_P_USED_LEAK_ALARM_LITER_WRITE  0xAA


#define 		GTECH_Q_PMODE_SET  0x81
#define 		GTECH_P_PMODE_SET  0xAA

#define 		GTECH_Q_PMODE_UNSET  0x82
#define 		GTECH_P_PMODE_UNSET  0xAA

#define 		GTECH_Q_CAL_GEAR_READ  0x58
#define 		GTECH_P_CAL_GEAR_READ  0x68

#define 		GTECH_Q_CAL_GEAR_WRITE  0x48
#define 		GTECH_P_CAL_GEAR_WRITE  0xAA



#define 		GTECH_Q_ACCUMULATED_LITER_READ  0x50
#define 		GTECH_P_ACCUMULATED_LITER_READ  0x60

#define 		GTECH_Q_ACCUMULATED_LITER_WRITE  0x40
#define 		GTECH_P_ACCUMULATED_LITER_WRITE  0xAA

#define 		GTECH_Q_INSTANCE_SPEED_READ  0x5A
#define 		GTECH_P_INSTANCE_SPEED_READ  0x6A

#define 		GTECH_Q_UNUSED_TIME_READ  0x5B
#define 		GTECH_P_UNUSED_TIME_READ  0x6B

#define 		GTECH_Q_USED_LEAK_TIME_READ  0x59
#define 		GTECH_P_USED_LEAK_TIME_READ  0x69

#define 		GTECH_Q_USED_LEAK_LITER_READ  0x5C
#define 		GTECH_P_USED_LEAK_LITER_READ  0x6C


#define 		GTECH_Q_PROTOCOL_READ  0x5C
#define 		GTECH_P_PROTOCOL_READ  

#define 		GTECH_Q_EVENT_STATUS_READ  0x80
#define 		GTECH_P_EVENT_STATUS_READ  0x90

#define 		GTECH_EXT  0xA3


// COMMAND TYPE (예 Bit7=0: Server ? Meter, Bit7=1: Meter ? Server)
// Command table define

#define         Q_NORMAL_READ     0x01 
#define         Q_STATUS_NOW      0x03 
#define         Q_MODIFY_SUM    0x04 // 수정될 누적유량 BCD 4 수정될 누적 값(0x12, 0x34, 0x56, 0x78)

#define         Q_VALVE_STOP      0x40
#define         Q_VALVE_RETURN    0x41  

#define         Q_TIME_SYNC    0X50     
#define         Q_SAVE_INTVAL_SET   0x52	//４-５-１１ 계량 검침 주기 설정(0x52) 요청 데이터 분단위 주기 설정(0 면 저장된 주기분)
#define         Q_COM_INERVAL_SET       0x51	//４-５-９ 통신 응답 주기 설정(0x51) 요청 데이터   분단위 응답 설정(0 면 저장된 데이터 요청)
#define         Q_PRESSURE_INTVAL_SET   0x53	//４-５-１３ 압력 센서 스캔 주기 설정(0x53) 요청 데이터

#define         Q_RETRY_TIME_SET  0x60 	//통신 Retry 회수 BCD 1 통신에러 발생시 Retry 최대 회수(Max. 7)
#define         Q_MODEM_B_SET_DAY   0x61	//４-５-１７ 모뎀 배터리 설치일(0x61) 읽기 데이터 현재 년월일(0x17, 0x02, 0x11)

#define         Q_METER_SETUP_R   0x70	//４-５-２３ 다기능용 계량기 Setup Write(0x70) 데이터
#define         Q_METER_SETUP_W  	 0x71	//４-５-２３ 다기능용 계량기 Setup Write(0x71) 데이터
#define			Q_UNUSED_TEST_MODE			0x72
#define			Q_All_ALARM_OFF						0x73

#define         P_NORMAL_READ     0x81 //적산값&순시값&압력(0x01, 가스미터/막식) 요청 데이터(누적유량 자리수,순간유량 자리수,압력 자리수)
#define         P_EMC_READ        0x82 		//긴급 메시지
#define         P_COM_READ        0x83 		//통신 메시지 
#define         P_MODIFY_SUM    0x84 		//수정된 누적유량 BCD 4 수정된 누적 값(0x12, 0x34, 0x56, 0x78)
#define         P_NETWORK_PARAM_SEND    0x8E 		//네트워크 파라미터 전송 
#define         P_DEVICE_FOTA_REPORT_SEND    0x8F 		//Device Fota Report


#define         P_TIME_SYNC    0XD0 	//분단위 데이터 BCD 2 분단위 응답 설정
#define         P_COM_INERVAL_SET       0xD1	//４-５-１０ 통신 응답 주기 설정(0xD1) 응답 데이터 분단위 응답 설정(Default: 360)
#define         P_READ_SAVE_INTVAL_SET        0xD2		//４-５-１２ 계량 검침 주기 설정(0xD2) 응답 데이터 분단위 주기 설정값(Default: 60)
#define         P_PRESSURE_INTVAL_SET   0xD3		//분단위 응답 설정(Default: 360)

#define         P_REQ_RETRY_TIME  0xE0 		//통신 Retry 회수 BCD 1 통신에러 발생시 저장된 Retry 회수
#define         P_MODEM_B_SET_DAY   0xE1		//４-５-１８ 모뎀 배터리 설치일(0xE1) 응답 데이터 설치일(0x17, 0x01, 0x01)

#define         P_METER_SETUP_R   0xF0		//４-５-２４ 계량기 Setup Write(0xF0) 응답 데이터
#define         P_METER_SETUP_W   0xF1	//４-５-２４ 계량기 Setup Write(0xF1) 응답 데이터
#define			P_UNUSED_TEST_MODE			0xF2
#define			P_All_ALARM_OFF				0xF3


#define			P_MODIFY_SUM_LENGH              4
#define			P_TIME_SYNC_LENGH               6
#define			P_COM_INERVAL_SET_LENGH         3
#define			P_READ_SAVE_INTVAL_SET_LENGH    2
#define			P_PRESSURE_INTVAL_SET_LENGH     2
#define			P_REQ_RETRY_TIME_LENGH          1
#define			P_MODEM_B_SET_DAY_LENGH         3
#define			P_METER_SETUP_R_LENGH           2
#define			P_METER_SETUP_W_LENGH           1
#define			P_VALVE_STOP_LENGH              20
#define			P_VALVE_RETURN_LENGH            20
#define			P_COM_LENGH                     20
#define			P_EMC_LENGH                     20
#define			P_UNUSED_TEST_MODE_LENGTH	1
#define			P_All_ALARM_OFF_LENGTH				1



typedef enum
{
#ifdef FEATURE_UART1_SPEED_4800_BPS
	UART_BAUD_4800BPS,
#endif
	UART_BAUD_9600BPS,
	UART_BAUD_115200BPS,
	UART_BAUD_230400BPS,
	UART_BAUD_406800BPS,
	UART_BAUD_MAX
}UartBaudRateType;


typedef enum
{
	_AT_POWER_UP =0x00,
	_AT_NUM_BOOT=0x02, 
	_AT_BIPST_QUERY=0x04, 
	_AT_NCCID_NUM=0x06,
	_AT_CIMI_NUM=0x08,
	_AT_CFUN0_NUM=0x0A,
	_AT_NBAND5_NUM=0x0C,
	_AT_FOTA_MODE_SET=0x0E,
	_AT_MBOOTSTRAPMODE_NUM=0x10,

	_AT_CELL_RESELECTION_MODE_NUM=0x12,
	_AT_NCDP_NUM=0x14,
	_AT_MLWEPNS_NUM=0x16,
	_AT_MLWMBSPS_NUM=0x18,

	
	_AT_NUM=0x1A, 
	_AT_CFUN1_NUM=0x1C,
	_AT_Q_CEREG_NUM=0x1E,
	_AT_NPSMR_SET=0x20,
	_AT_SET_CREG_NUM=0x22,

	_AT_MLWGOBOOTSTRAP_NUM=0x24,
	_AT_MLWREG_WAIT=0x26,
	_AT_MLWREG_REQ=0x28,
	_AT_GET_CCLK=0x2A,

	_AT_UDP_SOCKET_CREATE=0x2C,
	_AT_UDP_DATA_SEND=0x2E,
	_AT_UDP_SOCKET_CLOSE=0x30,

	_AT_MODULE_FOTA_DONWLOAD_RSP=0x32,
	_AT_MODULE_FOTA_UPDATE_RSP=0x34,

	_AT_MLWPOST_UPDATE_REQ = 0x36,

	_AT_MLWPOST_DEREG_REQ = 0x38,

	_AT_DEVICE_FOTA_STATUS_REPORT = 0x3A,

	_AT_CLEAR_EARFCN = 0x3C,

//0x40~0x4E 는 Loging을 하지 않는다..
	_AT_MLWDATA_SENDING=0x40,
	_AT_DEVICE_FOTA_DATA_RECEIVE = 0x42,
	_AT_NRB_NUM=0x44,
	_AT_RF_POWER=0x46,
	_AT_IDLE=0x48,

	_AT_MAX = 0x7F
}at_case_type;

#define  _AT_NO_LOGING_AT_PARSER_MASK  0x40



typedef enum
{
	MLW_STATE_INIT = -1,
	MLW_STATE_REG =0,
	MLW_STATE_DEREG =1,
	MLW_STATE_REG_UPDATED =2,
	MLW_STATE_OBSERVED =3,
	MLW_STATE_BOOTSTRAP =4,
	MLW_STATE_CANCELED =9
}MLW_REG_Enum_Type;

typedef enum
{
	MODULE_FOTA_NONE_STATE =0,
	MODULE_FOTA_OBSERVE_STATE =5,
	MODULE_FOTA_DOWNLOAD_QUARY_STATE= 6,
	MODULE_FOTA_UPDATE_QUARY_STATE =7
}Module_FOTA_Enum_Type;

typedef enum
{
	DEVICE_FOTA_NONE_STATE =0,
	DEVICE_FOTA_OBSERVE_STATE =8
}Device_FOTA_Enum_Type;


typedef enum
{
	NO_SERVICE =0,
	REGISTERED = 1,
	SEARCHING =2,
	REG_DENIED =3,
	UNKNOWN =4,
	REGISTERED_ROAMING=5,
	REGISTERED_SMS_ONLY=6,
	REGISTERED_SMS_ONLY_ROAMING=7,
	ATTACHED_EMERGENCY_BEARER = 8,
	REGISTERED_CSFB_NOT_PREFERRED =9,
	REGISTERED_CSFB_NOT_PREFERRED_ROAMING =10,

	MAX_REGISTERED = 0x7F
}Reg_Enum_Type;

typedef enum
{
	BIP_SUCCESS =0,
	BIP_ONGOING = 1,
	BIP_FAIL =2
}Bip_Enum_Type;


typedef enum
{
	CFUN0_NONE,
	CFUN0_ACK_WAITING,
	CFUN0_MLWREG_WAITING,
	CFUN0_NEARFCN_CLEAN,
	CFUN0_FOTA_UPDATE_READY,
	CFUN0_COMM_FAIL,
	CFUN0_POWER_OFF	
}Cfun0_Enum_Type;

#pragma pack(1)

//５-４Status
typedef struct {
	uint8_t MemoryError           : 1;  // 메모리
	uint8_t ReverseFlow           : 1;  // 역방향
	uint8_t UnusedGasLeak               : 1;  // 미사용 중 가스누출
	uint8_t OverFlow                : 1;  // 과부하 유량 감지

	uint8_t Unused72H                : 1;  // 미사용
	uint8_t MainBatteryLow         : 1;  // 메인 
	uint8_t MultiBateryLow         : 1;  // 다기능
	uint8_t Reserved              : 1;  
}st1_bit;

typedef union sT1
{
	uint8_t all;
	st1_bit   bit;  
}sT1;

typedef struct {
	uint8_t ValveSt              : 1;// 차단밸브 상태 
	uint8_t SumFlowCut           : 1;// 합계유량 차단
	uint8_t IncFlowCut           : 1;// 증가유량 차단
	uint8_t OverTimeCut          : 1; //연속시간 감지/차단

	uint8_t OverPreCut           : 1; //압력상승 감지/차단
	uint8_t LowPreCut            : 1; //압력저하 감지/차단 
	uint8_t UsedGasLeak              : 1; //사용중 미소누출 감지/차단
	uint8_t InjusticeUse            : 1; //부정사용 
}st2_bit;
typedef union sT2
{
	uint8_t all;
	st2_bit   bit;  
}sT2;

typedef struct 
{ 
	uint8_t EarthquakeCut         : 1; //지진센서 차단
	uint8_t GasSensorCut         : 1; //가스센서 차단
	uint8_t Co2SensorCut               : 1; //CO2    차단 
	uint8_t UserCut              : 1; //사용자   차단

	uint8_t SupplierCut            : 1; //공급자   차단
	uint8_t GasUsed720h	 : 1;
	uint8_t Reserved1             : 1;
	uint8_t Reserved2             : 1;
}st3_bit;
typedef union sT3
{
	uint8_t     all;
	st3_bit   bit;  
}sT3;

typedef struct tiMe 
{
	uint8_t Year;
	uint8_t Month;
	uint8_t Day;
	uint8_t Hours;
	uint8_t Min;
	uint8_t Sec;
}tiMe;
//   case 1 가스미터/막식 

//4-１-２Meter ID 8 자리 고유 번호(16 Nibble)
//012-5678-1234,  0x01, 0x25, 0x67, 0x81, 0x23, 0x40, 0x00, 0x00

// 4 -１-３Seq. No 시퀀스 번호 및 재전송 횟수
typedef struct sEq
{
	uint8_t no               : 5;  
	uint8_t RetryCnt          : 3;  
}sEq;

//4 -１-５Packet No 응답 패킷 수
//데이터 내에 포함되는 응답 패킷 수를 표시한다. (1 개는 1, 4 개는 4)
//가스계량기의 최대 저장량은 10K byte 를 저장해야 하며 데이터 저장순서는 FIFO 로 처리한다.
//응답 패킷 수 범위: 1 ~ 20(최대 패킷 데이터)
typedef struct pAcket
{
	uint8_t no               : 7;  
	uint8_t Next             : 1;
}pAcket;
//４-１-７LENGTH DATA N 의 길이이며, 이 값이 ‘0’이면 DATA N 필드가 없이 바로 XOR, SUM 이 된다.
//2byte 로 Hex 값이다. 예 277 ? 0x01, 0x15

typedef struct {
	uint8_t AddupDigit_H    :4;// 0x53: 5 는 정수부, 3 은 소수부 자리수
	uint8_t AddupDigit_L    :4;

	uint8_t InstantDigit_H  :4;// 0x33: 3 은 정수부, 3 은 소수부 자리수
	uint8_t InstantDigit_L  :4;

	uint8_t PressDigit_H    :4; //0x22: 2 는 정수부, 2 는 소수부 자리수
	uint8_t PressDigit_L    :4;
}reQ_NORMAL_READ;


typedef struct {
	tiMe   ymdhms;//년월일(0x17, 0x02, 0x11),시분초(0x15, 0x45, 0x01) 
	uint16_t Rssi;//감도값 * -1(0x01, 0x10)
	uint16_t AddupFlow_H;//총 누적된 값(0x12, 0x34,
	uint16_t AddupFlow_L;//                      0x56, 0x78)
	uint8_t  InstanFlow_00;//현재 유속(0x01,
	uint16_t InstanFlow_L;//             0x23, 0x45) 
	uint16_t  PressDigit;//현재 압력
	sT3           St3;  
	sT2           St2;
	sT1           St1;    
}reP_NORMAL_READ;
//-----------------------------------------------------------------------------
typedef struct 
{
	uint16_t Mofify_Flow_H;// 0x53: 5 는 정수부, 3 은 소수부 자리수
	uint16_t Mofify_Flow_L; 
}reQ_MODIFY_SUM;

typedef struct 
{
	uint16_t Mofify_Flow_H;// 0x53: 5 는 정수부, 3 은 소수부 자리수
	uint16_t Mofify_Flow_L; 
}reP_MODIFY_SUM;


typedef struct 
{
	tiMe   ymdhms;//년월일(0x17, 0x02, 0x11),시분초(0x15, 0x45, 0x01)
}reQ_TIME_SYNC;

typedef struct 
{
	tiMe   ymdhms;//년월일(0x17, 0x02, 0x11),시분초(0x15, 0x45, 0x01)
}reP_TIME_SYNC;
//------------------------------------------------------------------------------

typedef struct 
{
	uint8_t min_H;
	uint8_t min_M;
	uint8_t min_L;
}reQ_COM_INERVAL_SET;

typedef struct 
{
	uint8_t min_H;
	uint8_t min_M;
	uint8_t min_L;
}reP_COM_INERVAL_SET;
//------------------------------------------------------------------------------
typedef struct 
{
	uint8_t min_H;
	uint8_t min_L;
}reQ_READ_SAVE_INTVAL_SET;

typedef struct 
{
	uint8_t min_H;
	uint8_t min_L;
}reP_READ_SAVE_INTVAL_SET;
//------------------------------------------------------------------------------
typedef struct 
{
	uint8_t min_H;
	uint8_t min_L;
}reQ_PRESSURE_INTVAL_SET;

typedef struct 
{
	uint8_t min_H;
	uint8_t min_L;
}reP_PRESSURE_INTVAL_SET;

//------------------------------------------------------------------------------
typedef struct 
{
	uint8_t RetryCnt          : 3; 
	uint8_t Reserved         : 5;  
}reQ_RETRY_TIME;

typedef struct 
{
	uint8_t RetryCnt          : 3; 
	uint8_t Reserved         : 5;  
}reP_RETRY_TIME;

//------------------------------------------------------------------------------
typedef struct 
{
	uint8_t Year;
	uint8_t Month;
	uint8_t Day;
}reQ_MODEM_B_SET_DAY;

typedef struct 
{
	uint8_t Year;
	uint8_t Month;
	uint8_t Day;
}reP_MODEM_B_SET_DAY;
//------------------------------------------------------------------------------
//４-５-２２ 계량기 Setup Read(0x70) 읽기 데이터
//요청 데이터 없음
//typedef struct 
//{
//
//}reQ_METER_SETUP_R;

typedef struct 
{
	uint8_t         Meter_Jong; //0x32 = 다기능용 계량기
	uint8_t         Meter_Type;
}reP_METER_SETUP_R;


typedef struct 
{
	uint32_t       WritePassWord; //Write Password
	uint8_t         Meter_Jong; //0x32 = 다기능용 계량기
	uint8_t         Meter_Type;
}reQ_METER_SETUP_W;
typedef struct 
{
	uint8_t Result;
}reP_METER_SETUP_W;  


typedef struct 
{
	uint32_t        WritePassWord; //Write Password
}reQ_UNUSED_TEST_MODE;
typedef struct 
{
	uint8_t Result;
}reP_UNUSED_TEST_MODE;


typedef struct 
{
	uint32_t        WritePassWord; //Write Password
}reQ_All_ALARM_OFF;
typedef struct 
{
	uint8_t Result;
}reP_All_ALARM_OFF;

#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
#define MODEL_NAME_INFO_SIZE					12
#define FIRMWARE_VERSION_INFO_SIZE  		3
#define SOCKET_ID_BUFF_SIZE						4

typedef struct
{
	uint8_t ecgi[4];
	uint16_t rsrp;
	uint8_t sinrsign;
	uint8_t sinr;
}NuestatsDataType;


typedef struct
{
	uint8_t txpwrsign;
	uint8_t txpwr;
}TxPowerDataType;

typedef struct
{
	uint8_t disp_type;
	uint8_t value[2];
}BatteryLevelType;

typedef struct
{
	uint8_t length;
	uint8_t name[MODEL_NAME_INFO_SIZE];
}ModelNameType;

typedef struct
{
	uint8_t length;
	uint8_t name[FIRMWARE_VERSION_INFO_SIZE];
}FirmwareVerType;

typedef struct
{
	uint8_t sign;
	uint8_t txpwr;
}TxPowerLevelType;

typedef struct 
{
	uint8_t MsgVer;
	uint8_t CTN[6];
	BatteryLevelType battery;
	NuestatsDataType NuestatsData;
	ModelNameType model;
	FirmwareVerType firmware;	
	TxPowerDataType TxPowerData;
	uint8_t Position;
	uint8_t nCell;
	uint8_t UeInfo;
	uint8_t tailbuf[3];	
}RadioQualityBody;

typedef struct
{
	uint8_t SendCommand[9]; //AT+NSOST=
	uint8_t body[sizeof(RadioQualityBody) + SOCKET_ID_BUFF_SIZE + 20+ 5]; //socket id +  ip_port  + length(2) + 2*comma = 5 
}RadioQualityType;
#endif


// 4-１데이터 프레임 기본 구조
typedef struct
{
	char				AtComLenComma[MLW_COMMAND_COMMAN_MAX_LEN]; 
}SendCommdHeaderType;

typedef struct 
{
	uint8_t			Stx;
	uint8_t			MeterID[8];    // 9
	sEq			Seq;      // 10
	uint8_t			DeviceID; // 11
	pAcket		Packet;   // 12
	uint8_t			Command;  // 13
	uint16_t		Lengh;	//15
}basic_Mem;

typedef struct
{
	uint8_t cData1;
	uint16_t wData;
	uint8_t cData2;
}DataCWCType;

typedef struct 
{
	uint8_t			Stx;
	uint8_t			Command;
	union
	{
		uint8_t Raw[4];
		uint16_t Wdata[2];
		DataCWCType cwcData;
		uint32_t LData;
	};
}GTBasic_Mem;

typedef union data_Basic
{
	uint8_t					Raw[sizeof(basic_Mem)];
	basic_Mem			Mem;
	GTBasic_Mem		GTmem;
}data_Basic;


#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
typedef struct
{
	reP_NORMAL_READ GuardBufferForSendString;  //Do not modify this data
	char	AtComLenComma[MLW_COMMAND_COMMAN_MAX_LEN]; 
	uint8_t GasData[2*(sizeof(basic_Mem) + (SEND_PACKET_NUM_MAX * sizeof(reP_NORMAL_READ)))];
}SendStringType;
#endif

#ifdef FEATURE_LONG_DATA_BUFFER_EXTEND_USING_TX_BUFFER
typedef struct
{
	reP_NORMAL_READ GuardBufferForLongData;  //Do not modify this data
	uint8_t	Buffer[TX_DATA_RXBUFF_MAX]; 
}LongDataReceiveType;
#endif


typedef union Q_data_mem
{
	uint8_t                         Raw[UART1_RXBUFF_MAX];
	reQ_NORMAL_READ               Normal;
	reQ_MODIFY_SUM                Modify_Sum;
	reQ_TIME_SYNC                 SYNC_Time;
	reQ_COM_INERVAL_SET           Interval;
	reQ_READ_SAVE_INTVAL_SET      ReadSave_Interval;
	reQ_PRESSURE_INTVAL_SET       Pressure_Interval;
	reQ_RETRY_TIME                Retry;
	reQ_MODEM_B_SET_DAY           B_Set; 
	reQ_METER_SETUP_W             Setup_W;
	reQ_UNUSED_TEST_MODE		 UnusedTestMode;
	reQ_All_ALARM_OFF  			AlarmOff;
	uint16_t		CheckDataU16;
}Q_data_mem;

typedef union P_data_mem
{
#ifdef FEATURE_LONG_DATA_BUFFER_EXTEND_USING_TX_BUFFER	
	uint8_t         		Raw[sizeof(LongDataReceiveType)]; 
#elif defined FEATURE_UART_TX_VIA_DMA_SUPPORT
	uint8_t 				Raw[sizeof(SendStringType)]; 
#else
	uint8_t        		Raw[((sizeof(reP_NORMAL_READ) * SEND_PACKET_NUM_MAX) +7) & 0xFFFE];   //bcc1+bcc2+\r\n + null +guard= 6, +1 & 0xFFFE is for data align
#endif	

	reP_NORMAL_READ               Normal[SEND_PACKET_NUM_MAX];
	reP_MODIFY_SUM                Modify_Sum;
	reP_TIME_SYNC                 SYNC_Time;
	reP_COM_INERVAL_SET           Interval;
	reP_READ_SAVE_INTVAL_SET      ReadSave_Interval;  
	reP_PRESSURE_INTVAL_SET       Pressure_Interval;  
	reP_RETRY_TIME                Retry;
	reP_MODEM_B_SET_DAY           B_Set;
	reP_METER_SETUP_R             Setup_R;
	reP_METER_SETUP_W             Setup_W;
	reP_UNUSED_TEST_MODE		 UnusedTestMode;
	reP_All_ALARM_OFF				AlarmOff;
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
	RadioQualityType 						RadioQuality;
#endif
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	SendStringType						SendString;
#endif
#ifdef FEATURE_LONG_DATA_BUFFER_EXTEND_USING_TX_BUFFER
	LongDataReceiveType		LongData;
#endif
}P_data_mem;

typedef union Rx_Frame
{
	uint8_t         Raw[(sizeof(data_Basic) + sizeof(Q_data_mem)+1) & 0xFFFE];
	struct  
	{
		data_Basic  Basic;
		Q_data_mem  Data; 
	};
} Rx_Frame;

typedef union Tx_Frame{
	uint8_t         Raw[(sizeof(SendCommdHeaderType)+ sizeof(data_Basic)+sizeof(P_data_mem)+1) & 0xFFFE];  //For data align we added +1
	struct  
	{
#ifdef FEATURE_UART_TX_INTERRUPT_SENDING	
		SendCommdHeaderType	SendCommandHeader;
#endif
		data_Basic  Basic;
		P_data_mem  Data; 
	};
} Tx_Frame;

#pragma pack()

#endif

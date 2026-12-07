#ifndef __INFO_MEMORY_HH__
#define __INFO_MEMORY_HH__

/***********************************************************************

INFOA                   				: origin = 0x1980, length = 0x0080 is used for TI, do not use this area
INFOB 									: origin = 0x1900, length = 0x0080		
INFOC 									: origin = 0x1880, length = 0x0080		
INFOD 									: origin = 0x1800, length = 0x0080	 

*************************************************************************/
//INFOD 									: origin = 0x1800, length = 0x0080
#define ESICALINITCOMPLETE_INFO			0X1800
#define ESI_RESEREVED_U8_INFO				0X1801

#define ESISEPERATIONFACTOR_INFO		0X1802

#define ESIOSC_INFO										0X1804

#define ESITSM0_INFO									0X1806
#define ESITSM1_INFO									0X1808
#define ESITSM2_INFO									0X180A
#define ESITSM3_INFO									0X180C
#define ESITSM4_INFO									0X180E
#define ESITSM5_INFO									0X1810
#define ESITSM6_INFO									0X1812
#define ESITSM7_INFO									0X1814
#define ESITSM8_INFO									0X1816
#define ESITSM9_INFO									0X1818
#define ESITSM10_INFO								0X181A
#define ESITSM11_INFO								0X181C
#define ESITSM12_INFO								0X181E
#define ESITSM13_INFO								0X1820
#define ESITSM14_INFO								0X1822
#define ESITSM15_INFO								0X1824
#define ESITSM16_INFO								0X1826
#define ESITSM17_INFO								0X1828
#define ESITSM18_INFO								0X182A
#define ESITSM19_INFO								0X182C
#define ESITSM20_INFO								0X182E
#define ESITSM21_INFO								0X1830
#define ESITSM22_INFO								0x1832
#define ESITSM23_INFO								0X1834

#define NOISELEVEL_INFO							0X1836

#define ESIDAC0_INFO									0X1838
#define ESIDAC1_INFO									0X183A
#define ESIDAC2_INFO									0X183C
#define ESIDAC3_INFO									0x183E

#define AFEBASE0_INFO								0X1840
#define AFEBASE1_INFO								0X1842
		

//INFOC 									: origin = 0x1880, length = 0x0080		
#define COM_INTTERVAL_INFO				0x1882  // 2BYTE
#define READ_INTTERVAL_INFO			0x1884  // 2BYTE
#define PRESS_INTTERVAL_INFO			0x1886  // 2BYTE
#define RETRY_COUNTER_FRAM			0x1888  // 1BYTE
#define METER_JONG_INFO					0x1889  // 1BYTE
#define METER_TYPE_INFO					0x188A  // 3BYTE
#define Reserved_Info_0						0x188D  // 1BYTE
#define Reserved_Info_1						0x188E  // 1BYTE

#define NCCIDD_INFO							0x1890  // 32BYTE
#define CIMI_INFO									0x18B0  // 16YTE
#define Reserved_Info_3						0x18C0  // 1BYTE

//INFOB 									: origin = 0x1900, length = 0x0080		
#define FTM_RESULT_SAVE_INFO		0x1901
#define FTM_SN_SAVE_INFO  				0x1904
#define FTM_SN_LENGTH						6
#define OVERQ3_ALARM_FLOW_SPEED_LITERPERHOUR_INFO		0x1910  // 2Byte 
#define OVERQ3_ALARM_FLOW_ROTATE_CNT_INFO							0x1912	// 2Byte
#define LEAK_ALARM_SPEED_LITERPERHOUR_INFO							0x1914	// 2Byte
#define LEAK_ALARM_ROTATE_CNT_INFO											0x1916 // 2Byte
#define LEAK_ALARM_ACCUMULATED_LITER_INFO							0x1918 // 1Byte
#define LEAK_FLOW_MEASURE_TIMELIMIT_INFO								0x1919	// 1Byte
#define UNUSED_LEAK_REVERT_HOUR_TIME_INFO							0x191A // 1Byte

#endif

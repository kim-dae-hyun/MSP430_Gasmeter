#ifndef __METER_UNIT_H_HH
#define  __METER_UNIT_H_HH

#include "Cust_lgit_target.h"

#ifdef CUSTOMER_DAE_SUNG
#define CAL_GEAR_TABLE_SIZE		56			// 424 / 8 =53
#define GEAR_TYPE_MAX_NUM		17
#elif defined CUSTOMER_DAE_HAN
#define GEAR_TYPE_MAX_NUM		2
#define CAL_GEAR_TABLE_SIZE	(GEAR_TYPE_MAX_NUM + 1) // 3
#elif (defined CUSTOMER_G_TECH)
#ifdef FEATURE_SUPPORT_REED_SWITCH
#define GEAR_TYPE_MAX_NUM		2 //Fixed CC
#define CAL_GEAR_TABLE_SIZE	(GEAR_TYPE_MAX_NUM + 1)//Fixed CC  3   	126			// 1001 / 8 =126
//#define GEAR_TYPE_MAX_NUM		1 
#else
#define GEAR_TYPE_MAX_NUM		1 //Fixed CC
#define CAL_GEAR_TABLE_SIZE	(25 +1)
#endif
#endif


// 1200 = 3l/h   2400 = 1.5l/h  3600 = 1l/h 
#ifdef CUSTOMER_G_TECH
#define INSTANCE_FLOW_SPEED_MAX_TIME_SEC			2400 
#elif (defined CUSTOMER_DAE_SUNG) ||(defined CUSTOMER_DAE_HAN)
#define INSTANCE_FLOW_SPEED_MAX_TIME_SEC			3600
#endif


#define DEFAULT_COM_INTERVAL		360
#define DEFAULT_SAVE_INTERVAL		60
#define DEFAULT_PRESS_INTERVAL		60
#define DEFAULT_RETRY_NUM				1



/*
1. 유량 기준(㎥/h 단위)
모델 Q        min     Q max          1.1배
G1.6        0.016   2.500           2.750   
G2.5        0.025   4.000           4.4
G4.0        0.040   6.000           6.6


MR 1 Pulse = 0.5 L

Q3/SEC = 2750 / 60 /60 = 0.76388888 L  0.76388888 / 0.5 = 1 펄스

초당 약  3펄스 입력 가능...

2500	2750	0.763888889	3.055555556  MAX 4 MIN PULS LENGTH 0.125ms
4000	4400	1.222222222	4.888888889  MAX 5 MIN PULS LENGTH 0.1ms
6000	6600	1.833333333	7.333333333  MAX 8 MIN PULS LENGTH 0.065ms

*/

//#define     PLUSE_COUNT_PER_LITER     2 // Cal Gear에 의해 정의 되므로 삭제 함..

/*
2) 가스누출감지(경고):
30 일(720 시간)이상 Qmax 이하로 연속 유체가 흐르면 가스 누출을 감지하여 LCD 에
“경고+유량+시간” 표시를 하며 긴급데이터를 서버에 올리고 LED 와 부저를 30 초 동안 ON/OFF 로
알린다. 유체 흐름이 정지하면 “누설”표시를 해제한다.

Q3		    Q3/MIN	PULSE		Q3/10SEC	PULSE
2500.0 		41.7 	83.3 		6.9 	    13.9 
2750.0 		45.8 	91.7 		7.6 	    15.3 
						
4000.0 		66.7 	133.3 		11.1 	    22.2 
4400.0 		73.3 	146.7 		12.2 	    24.4 
						
6000.0 		100.0 	200.0 		16.7 	    33.3 
6600.0 		110.0 	220.0 		18.3 	    36.7 


-- 1 분 단위로 유량 감지 Q3/min 의 유량으로 720 * 60 = 43,200 회 이상 지속되면..
   10초 단위 흐름 감지 --> 
*/
#define 	G16_Q3_LETER_PER_HOUR					2500			
#define 	G25_Q3_LETER_PER_HOUR					4000			
#define 	G40_Q3_LETER_PER_HOUR					6000

#ifdef CUSTOMER_G_TECH
#define 	G16_Q1_LETER_PER_HOUR				16
#define 	G25_Q1_LETER_PER_HOUR				20 //25  //1번 항목..
#define 	G40_Q1_LETER_PER_HOUR				40

#define 	G16_Q33_LETER_PER_HOUR			2750  //2750			
#define 	G25_Q33_LETER_PER_HOUR			4500  //4400  4번 항목...
#define 	G40_Q33_LETER_PER_HOUR			6600  //6600

#define 	Q33_ALARM_FLOW_AMOUNT_LETER		2 // 2 Liter
#define 	Q33_ALARM_ROTATION_COUNTER		(Q33_ALARM_FLOW_AMOUNT_LETER * 2) //3	//Fixed

#define 	LEAK_ALARM_FLOW_AMOUNT_LETER	17 // 3번 항목..
#define 	LEAK_ALARM_ROTATION_COUNTER		(LEAK_ALARM_FLOW_AMOUNT_LETER*2)  //34	//(17 *2)	

#define 	LEAK_FLOW_MEASURE_TIME_HOUR		6 // 2번 항목 ...

#define 	UNUSED_LEAK_REVERT_TIME_HOUR		1	// 5번 항목 

#elif (defined CUSTOMER_DAE_SUNG)
#define 	G16_Q1_LETER_PER_HOUR				16//16
#define 	G25_Q1_LETER_PER_HOUR				20//25
#define 	G40_Q1_LETER_PER_HOUR				40//40

#define 	G16_Q33_LETER_PER_HOUR			2750			
#define 	G25_Q33_LETER_PER_HOUR			4400
#define 	G40_Q33_LETER_PER_HOUR			6600

#define 	Q33_ALARM_FLOW_AMOUNT_LETER		18	
#define 	Q33_ALARM_ROTATION_COUNTER		(Q33_ALARM_FLOW_AMOUNT_LETER *3)  //(18 *3)

#define 	LEAK_ALARM_FLOW_AMOUNT_LETER	24
#define 	LEAK_ALARM_ROTATION_COUNTER   (LEAK_ALARM_FLOW_AMOUNT_LETER *3)	//(24 *3, 20*3)	

#define 	LEAK_FLOW_MEASURE_TIME_HOUR		6 // 2번 항목 ...

#define 	UNUSED_LEAK_REVERT_TIME_HOUR		1	// 5번 항목 

#elif (defined CUSTOMER_DAE_HAN)
#define 	G16_Q1_LETER_PER_HOUR				15//16  대한 가스기기에서 너무 자주 발생하므로 규격을 강화 시킴...
#define 	G25_Q1_LETER_PER_HOUR				20
#define 	G40_Q1_LETER_PER_HOUR				40

#define 	G16_Q33_LETER_PER_HOUR			2750			
#define 	G25_Q33_LETER_PER_HOUR			4400			
#define 	G40_Q33_LETER_PER_HOUR			6600

#define 	Q33_ALARM_FLOW_AMOUNT_LETER		18	
#define 	Q33_ALARM_ROTATION_COUNTER		(Q33_ALARM_FLOW_AMOUNT_LETER *2)  //(24 *2, 18*2)

#define 	LEAK_ALARM_FLOW_AMOUNT_LETER	24
#define 	LEAK_ALARM_ROTATION_COUNTER   (LEAK_ALARM_FLOW_AMOUNT_LETER *2)	//(24 *2)	

#define 	LEAK_FLOW_MEASURE_TIME_HOUR		6 // 2번 항목 ...

#define 	UNUSED_LEAK_REVERT_TIME_HOUR		1	// 5번 항목 
#endif

#define 	WAIT_TIME_RETRUN_MORMAL_DISP				20  //fixed  해당 시간 동안 키 입력이 없으면 자동으로 사용 모드로 복귀힌다..

#define		REVERSE_FLOW_ALARM_GUARD_PULSE_CNT			3

#define		LEAK_ALARM_GUARD_PULSE_CNT			6


#define     DEF_720_HOUR_MIN_CNT				43200  	//(60*720) = 43200

#define     DEF_CONVERT_72HOUR_TO_MINUTE          4320		/* 72 * 60  */



#define     PULSE_STABELE_ACLK_CNT      32// 1ms 로 정함..  32768*3(ms)/100 = 98   32768*1(ms)/100 = 32
//From 140ms is real measurement time during flowing Qmax gas to G4
//560000 = 4000*140 = liter*ms


/*
3) 과부하 유량 감지(경고): 사용중 대유량 누출
유속이 Qmax 의 1.1 이상 사용하면 24L 이내로 과부하 유량을 감지하여 LCD 에 “경고+유량”표시를
하며 긴급데이터를 서버에 올리고 LED 와 부저를 30 초 동안 ON/OFF 로 알린다. 유체 흐름이
Qmax 이하로 내려가면 “유량”표시를 해제한다.

        1 min	30초	펄스	20초	펄스	10초	펄스	5초	    펄스
2750 	45.83 	22.92 	45.83 	15.28 	30.56 	7.64 	15.28 	3.82 	7.64 
2500    41.67 	20.83 	41.67 	13.89 	27.78 	6.94 	13.89 	3.47 	6.94 
4400 	73.33 	36.67 	73.33 	24.44 	48.89 	12.22 	24.44 	6.11 	12.22 
4000    66.67 	33.33 	66.67 	22.22 	44.44 	11.11 	22.22 	5.56 	11.11 
6600 	110.00 	55.00 	110.00 	36.67 	73.33 	18.33 	36.67 	9.17 	18.33 
6000    100.00 	50.00 	100.00 	33.33 	66.67 	16.67 	33.33 	8.33 	16.67
*/
/*
4) 미사용 감지(경미):
유체의 흐름이 정지상태에서 3 일(72 시간) 이상 유지되면 LCD 에 “경고” 표시를 하며 상태 Status 에
Flag 를 설정하며 주기데이터 생성시 상태 Status 로 서버에 전송한다. 유체의 흐름이 감지되면 상태
Status Flag 를 해제한다.
*/




/*KGS FU51 PC014-2015 인증 기준

4.(3) 누출확인표시
가스누출시 점검용계량기는 누출확인표시를 하여야 하며 누출 확인표시는 시각과 청각으로 쉽게 확인할 수 있는 알람표시일
것.(누출확인표시는 복귀 조작을 통해서만 해제되고, 통상의 사용상태 표시와는 다른 표시일 것)

5. 미사용 중 수시누출점검시험
점검용계량기는 가스를 사용하지 않는 상태에서 미소가스누출부터 다량가스누출을 즉시 점검할 수 있는 것으로 
0.02 ㎥/h의 유량을 흘렸을 때 90초 이내에 4.(3)항의 누출확인표시를 할 것.
나머지 유량에 대하여서는 누적누출량이 0.037 ㎥를 초과하기 전에 4.(3)항의 누출확인표시를 할 것.

0.0037 m3 = 3.7 L , 3.7 / 0.25 = 14.8 pulse

0.02  m3/h = 200 L , 200 L / 60 / 60 * 90 = 5 L/90 sec,  5 / 0.25 = 20 pulse 

둘중 작은 값을 취한다 즉 20 미만 이므로 20 * 0.8 = 16 puse가 적당 하다.

*/


#ifdef FEATURE_NEW_PASS_WORD
#define     WRITE_PASSWORD                  0x33383333L			/*"3383"*/
#else
#define     WRITE_PASSWORD                  0x12345678L
#endif
#define     GAS_METER_TYPE_G16                         '1'
#define     GAS_METER_TYPE_G25                         '2'
#define     GAS_METER_TYPE_G40                         '3'

#define     GAS_METER_TYPE_GT25                    	 '4'


#ifdef CUSTOMER_G_TECH
#define GAS_METER_DEFAULT_TYPE	GAS_METER_TYPE_GT25
#else
#define GAS_METER_DEFAULT_TYPE	GAS_METER_TYPE_G25
#endif

#define     NUCHUL                         	 0X31		//'1'

#ifdef MULTI_FUNCTION_GAS_METER
#define     DEF_FLOW_SUM_CUT_G16            3800		/*  단위 L    */
#define     DEF_FLOW_SUM_CUT_G25            4970		/*  단위 L    */
#define     DEF_FLOW_SUM_CUT_G40            6680		/* 단위 L    */

// 증가 유량 차단 -- 초기 조건 0.5m3/h 이상.
// 10초 이내에 순간유량 > ( 설정값 > 시작 순간 유량 ) 6회 연속 -- 1분 지속.

#define     DEF_FLOW_INC_CUT_G16            2850		/*  단위 L     */  
#define     DEF_FLOW_INC_CUT_G25            3990		/*   단위 L   */
#define     DEF_FLOW_INC_CUT_G40            5700		/*   단위 L  */

// 연속 사용 시간  차단 -- 초기 조건 순간유량 > 미소 유량
// 경과 시간 >= 설정 시간

#define     DEF_TIME_CON_CUT_G             12		/*   단위 시간    */ 

// 압력 저하  차단 -- ( 압력 < 설정값 ) * 6
// 경과 시간 >= 설정 시간

#define     DEF_LOW_PRESSURE_CUT_G          520		/*   단위 ?? */ 

// 합계 유량 차단. G1.6:3.83  G2.5:4.97 G4.0:6.68
#define     G16_GAS_SUM_CUT_VAL               0X3830
#define     G25_GAS_SUM_CUT_VAL               0X4870
#define     G40_GAS_SUM_CUT_VAL               0X6680
// 증가 유량 차단. G1.6:2.85  G2.5:3.99 G4.0:5.70
#define     G16_GAS_INC_CUT_VAL               0X2850
#define     G25_GAS_INC_CUT_VAL               0X3990
#define     G40_GAS_INC_CUT_VAL               0X5700    
// 압력 증가  차단. G1.6:2.85  G2.5:3.99 G4.0:5.70
#define     G16_GAS_INC_PRESS_CUT_VAL               0X1000
#define     G25_GAS_INC_PRESS_CUT_VAL               0X2000
#define     G40_GAS_INC_PRESS_CUT_VAL               0X3000 
// 압력 저하  차단. G1.6:2.85  G2.5:3.99 G4.0:5.70
#define     G16_GAS_DEC_PRESS_CUT_VAL               0X1000
#define     G25_GAS_DEC_PRESS_CUT_VAL               0X2000
#define     G40_GAS_DEC_PRESS_CUT_VAL               0X3000 
// 미소 누출  차단. G1.6:2.85  G2.5:3.99 G4.0:5.70
#define     G16_GAS_LEAK_CUT_VAL               0X050
#define     G25_GAS_LEAK_CUT_VAL               0X100
#define     G40_GAS_LEAK_CUT_VAL               0X150 

#endif

#endif

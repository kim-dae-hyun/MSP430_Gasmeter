#ifndef __BUZZER__H
#define __BUZZER__H

#define BUZZER_PHASE_DELAY_CNT				4 // 32Khz/8kHz = 4

#define BUZZER_RING_1000MS_TICK			4096
#define BUZZER_RING_500MS_TICK			2048
#define BUZZER_RING_250MS_TICK			1024    //250ms = 4096/4 = 1024
#define BUZZER_RING_125MS_TICK			512    //125ms = 4096/8 = 512

#ifdef FEATURE_KGS_METER_ALARM_BUZZER
#define BUZZER_RING_TICK_TIME	BUZZER_RING_1000MS_TICK
#define BUZZER_RING_TICK_CNT_ONE_SEC 	1

#else
#define BUZZER_RING_TICK_TIME	BUZZER_RING_125MS_TICK
#define BUZZER_RING_TICK_CNT_ONE_SEC 	8
#endif



#define BUZZER_RING_1TIME							(1)
#define BUZZER_RING_2TIMES							(3)
#define BUZZER_RING_3TIMES							(5)
#define BUZZER_RING_4TIMES							(7)

#define BUZZER_TIME_6SCONDS						(6 * BUZZER_RING_TICK_CNT_ONE_SEC)
#define BUZZER_TIME_30SCONDS					(30 * BUZZER_RING_TICK_CNT_ONE_SEC)
#define BUZZER_TIME_60SCONDS					(60 * BUZZER_RING_TICK_CNT_ONE_SEC)
#define BUZZER_TIME_INFINITE						(0xFFFF)



#define BUZZER_RING_PERIOD_TIME				30

#ifdef FEATURE_KGS_METER_ALARM_BUZZER
#define BUZZER_RING_COUNT	BUZZER_RING_1TIME
#define BUZZER_RING_CYCLE_TIME	BUZZER_TIME_6SCONDS
#else
#define BUZZER_RING_COUNT	BUZZER_RING_1TIME
#define BUZZER_RING_CYCLE_TIME	BUZZER_TIME_30SCONDS
#endif

// 0 --> R
// 1 --> M
// 2 --> R
// 3 --> M
// 4 --> R
// 5 --> M
// 6 --> R
// 7 --> M
// :
// :
// :  --> M
//----------------------



void Buzzer_Meter_Alarm(void);
void Buzzer_OneShot(uint16_t Duration);
void Buzzer_Infinite(void);

void Buzzer_Start(uint16_t FirstBeepTime);
void Buzzer_Stop(void);
#endif

#ifndef __TIMER__H
#define __TIMER__H

#define SYS_CLOCK_GUARD		32

#define PRESS_TIME_FOR_LONG_KEY 	(32*2)	// 2초  (32*5)   2초 (32*2)
#define MINUMUM_PRESS_TIME 	(8)	// 0.25초  (16)
#define TIMERA0_32HZ_TIME		(128)		//32 hz (4096/32=128)     32hz 주기..
#define TIMERA0_2HZ_TIME		(2048)		// 2 hz (4096/2=2048)     2hz 주기..


#define PWM_BUZZER_CYCLE_CNT		7
#define PWM_BUZZER_TOGGLE_CNT	3


//8000 l/h --> 2.223l/s  In case of DaeSung(*3.5) =  7.778pulse/s  --> 1 pulse --> 128.57ms
//High State 70%, Low State 10%
// Higt State : 90ms  LowState : 12.9ms

// Timer Clk uinit : 30.5us,   1ms need 32 units.
// High State: 90ms need 2880 units.
// Low State: 12.9ms need  413  units.

#define RS_HIGH_STATE_GUARD_TIME	(2880)
#define RS_LOW_STATE_GUARD_TIME	(413)


void Timer_Init(void);

void InitialForwardStateCnt(void);
uint8_t PulseEventProcessISR(void);
uint8_t PulseEventProcessISR_OneRS(uint8_t PulseState);
void CheckDualModeState_DuringMalFuntionState(void);

void IncreaseMeterValueISR(void);
void DecreaseMeterValueISR(void);
void Clock32HzProcess(void );
void Clock2HzProcess(void);
#endif

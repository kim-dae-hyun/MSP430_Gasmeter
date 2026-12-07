#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Meter_Unit.h"
#include "Buzzer.h"

void Buzzer_Meter_Alarm(void)
{
#ifdef FEATURE_METER_ALARM_BUZZER
    Buzzer_Ring_Cnt = BUZZER_RING_COUNT;
    Buzzer_Cycle_Time = BUZZER_RING_CYCLE_TIME;
	Stflag.bit.Conti_Buzzer = 1;
	Buzzer60MinCnt = 0;						
	Buzzer_Start(BUZZER_RING_TICK_TIME); 
#endif	
}

void Buzzer_OneShot(uint16_t Duration)
{
	Stflag.bit.OneShot_Buzzer = 1;
	Buzzer_Start(Duration); 
	SET_LED;
}

void Buzzer_Infinite(void)
{	
    Buzzer_Ring_Cnt = BUZZER_TIME_INFINITE;
    Buzzer_Cycle_Time = BUZZER_TIME_INFINITE;
	Stflag.bit.Conti_Buzzer = 1;
	Buzzer60MinCnt = 0;
	Buzzer_Start(BUZZER_TIME_INFINITE);
}

void Buzzer_Start(uint16_t FirstBeepTime)
{
	SET_BUZZER_EN;
	TA0CCR1 = TA0R + FirstBeepTime;//BUZZER_RING_TICK_TIME; 
	TA0CCTL1 = CCIE;
	Buzzer_Tick_Cnt = 0;
	BUZZER_RING_START;
}

void Buzzer_Stop(void)
{
	TA0CCTL1 = 0;
	BUZZER_RING_STOP;
	CLR_BUZZER_EN; 
	Stflag.bit.Conti_Buzzer = 0;
	CLR_LED;
}


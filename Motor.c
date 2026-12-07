#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Motor.h"
#include "Timer.h"

#ifdef FEATURE_VALVE_CONTROL_SUPPORT
void Close_Valve(void)
{
	if(ValveStatus == VALVE_CLOSED || ValveStatus == VALVE_CLOSING)
		return;

	MOTOR_REVERSE;
	SET_DRV_OUT;
	if(!FastEvent.all)
	{
		TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
		TA0CCTL2 = CCIE;
	}
	if(ValveStatus == VALVE_OPENED)
		ValveWorkingCnt = VALVE_CLOSING_TIME;
	else //Openning
		ValveWorkingCnt = VALVE_CLOSING_TIME - ValveWorkingCnt + 8;
    FastEvent.bit.MotorMoving = 1;


	ValveStatus = VALVE_CLOSING;
}

void Open_Valve(void)
{
	if(ValveStatus == VALVE_OPENED || ValveStatus == VALVE_OPENING)
		return;

	MOTOR_FORWARD;
    SET_DRV_OUT;
	if(!FastEvent.all)
	{
		TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
		TA0CCTL2 = CCIE;
	}
	if(ValveStatus == VALVE_CLOSED)
		ValveWorkingCnt = VALVE_OPENING_TIME;
	else // Closing
		ValveWorkingCnt = VALVE_OPENING_TIME - ValveWorkingCnt + 8;
    FastEvent.bit.MotorMoving = 1;
	ValveStatus = VALVE_OPENING;

}
#endif



#ifndef __MOTOR_HH___
#define __MOTOR_HH___

#define VALVE_COMPLETE_MASK		0x10

typedef enum
{
	VALVE_OPENED = 0x00,
	VALVE_OPENING = 0x01,
	VALVE_CLOSED = 0x10,
	VALVE_CLOSING = 0x11,
	VALVE_UNKNOWN = 0x20
}ValveStatusType;

#define VALVE_CLOSING_TIME	(4*32 )  //4s

#define VALVE_OPENING_TIME	(3*32 +8)  //3.5s

void Close_Valve(void);
void Open_Valve(void);

#endif

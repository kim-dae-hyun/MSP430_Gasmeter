#ifndef __SW_I2C_Master_Pressure_PS_06D__H
#define __SW_I2C_Master_Pressure_PS_06D__H

typedef enum
{
	PRESSURE_NONE = 0x00,
	PRESSURE_WAIT_STABLE = 0x01,
	PRESSURE_WAIT_MEASURE_COMPLETE = 0x02,
	
	PRESSURE_INIT = 0x10,
	PRESSURE_MEASURE_START = 0x11,
	PRESSURE_MEASURE_COMPLETE = 0x12
}Pressure_Status_Type;


void Pressure_Monitor(void);
void UnderOverPressure(void);

#endif

#ifndef __ADC__H
#define __ADC__H

#define MAX_ADC_MEASURE_TIME		2	//LC의 SetADC가 1초 이므로 이로 인해 ADC가 측정이 되지 않음.. 최대 2초로 가져간다..

typedef enum
{
	BATT_BAR_INIT,	
	BATT_BAR_0,
	BATT_BAR_1,
	BATT_BAR_2,
	BATT_BAR_3,
	BATT_BAR_4	
	
}BatteryBarType;

typedef enum
{
	ADC_NONE = 0x00,
	ADC_WAIT_STABLE = 0x01,
	ADC_WAIT_MEASURE_COMPLETE = 0x02,
	
	ADC_INIT = 0x10,
	ADC_MEASURE_START = 0x11,
	ADC_MEASURE_COMPLETE = 0x12
}ADC_Status_Type;


void Battary_Check_Update_Status(void);
void BatteryRemovalDetectPorcess(void);

void Battery_Monitor(void);
void Adc12_Measure_Init(void);


#endif

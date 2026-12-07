#ifndef __METER_FUNCTION__H
#define __METER_FUNCTION__H

#define WAIT_TIME_DISPLAY_0				10

#define CAL_GEAR_DEFAULT_NUM	0

#define GEAR_ROTATE_INITIAL_NUM 		1

#ifdef CUSTOMER_DAE_SUNG
extern const uint8_t CalGearTblNumerator[];
extern const uint16_t CalGearTblDenominator[];
extern const uint8_t CalGearTblBcd[];
#elif(defined CUSTOMER_DAE_HAN)
extern const uint8_t CalGearTblNumerator[];
extern const uint8_t CalGearTblDenominator[];
extern const uint8_t CalGearTblBcd[];
#elif (defined CUSTOMER_G_TECH)
//extern uint16_t CalGearTblNumerator[];
//extern const uint16_t CalGearTblDenominator[];
extern const uint8_t CalGearTblNumerator[];
extern const uint8_t CalGearTblDenominator[];
extern const uint16_t CalGearTblBcd[];
#endif
extern const char GAS_METER_TYPE_DEFAULT[];


void CalGearAccumTableGenerator(void);

#ifdef FEATURE_INJUSTICE_USE_CHECK
void Injustice_Use_Process(void);
#endif
void UnusedEventFor72H(void);
void ContinueUseAlarmFor720H(void);
void Reverse_Flow_Alram(void);
void Leak_Alarm_DuringUnuse(void);
#ifdef FEATURE_USING_LEAK_DETECT
 void Leak_Alarm_DuringUse(void);
#endif
 void Cal_instant_Q (void);  // 10초당 흐른 펄스를 기준으로 순간 유량 계산
void Q3_1_1_over_alram(void);
 void Judgment_Q3_1_1_over(void );
  void MeterTypeParameterInit(void);

void Meter_Variable_Init(void);
void Pulse_Process(void);

#ifdef MULTI_FUNCTION_GAS_METER 
void Multi_Function_Meter_Init(void);
void Muiti_StopFlow_Warrning(void);
void Muiti_ContinueTimeFlow_Warrning(void);
#endif  
#endif

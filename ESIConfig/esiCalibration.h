#ifndef ESICALIBRATION_H_
#define ESICALIBRATION_H_

#define TSM_INIT_TIME_OUT								12288   // 3s

#define NOISE_LEVEL_STABLE_DECISION			128
#define NOISE_LEVEL_FOUND_TIME_OUT			4096   // 1s
#define NOISE_LEVEL_MAXIMUM							15

#define SET_DAC_RETRY_GUARD_TIME_SEC		1	// 1 ( 0~255)
#define SET_DAC_STABLE_DECISION					128 // As increase DAC value is exact, as decrease DAC decision is fast
#define SET_DAC_TIME_OUT									40960 //10s  //61440 //15s    20480   // 5s

#define RECALIBRATION_RERIOD						1440// 1	// 1min
#define RECALIBRATION_RETRY_RERIOD			1	// 1min
#define RECALIBRACTION_MEASURE_COUNT		16
#define RECALIBRACTION_CIRCLE_COUNT			(RECALIBRACTION_MEASURE_COUNT /4)
#define RECAL_TIME_OUT										65535 //16 s   //20480   // 5s

#define DELTA_LEVEL_MAX 									10

#define INITIAL_AFE2_RECALIBRATION				0
#define PERIODIC_AFE2_RECALIBRATION			1

#define ESI_DAC_REG_MAX									4
#define ESI_TSM_REG_MAX									24

#define DEFAULT_SEPERATION_FACTOR				50


typedef enum
{
	SENSOR_NOT_CONNECTED_STATE = 0,
	TSM_AUTO_CAL_INIT_STATE = 2,
	FIND_DAC_INIT_STATE = 4,
	FIND_DAC_LOOP_STATE = 6,
	
	FIND_NOISE_LEVEL_INIT_STATE = 8,
	FIND_DAC_FAST_RANGE_INIT_STATE = 10,
	FIND_DAC_FAST_RANGE_LOOP_STATE = 12,
	
	SET_DAC_WAIT_STATE = 14,
	SET_DAC_INIT_STATE = 16,
	FIND_DAC_FAST_SUCCESSIVE_INIT_STATE = 18,
	FIND_DAC_FAST_SUCCESSIVE_LOOP_STATE = 20,
	
	ESI_INIT_COMPLETE_STATE = 22,
	ESI_RECAL_PENDING_STATE = 24,
	
	ESI_RECALIBRATION_INIT_STATE = 26,
	AFE2_FIND_DAC_FAST_SUCCESSIVE_INIT_STATE = 28,
	AFE2_FIND_DAC_FAST_SUCCESSIVE_LOOP_STATE = 30

}EsiTsmAutoCalStateEnumType;


#define CYCLE_WIDTH 											8      		// which is equal to (ESICLK / freq of LC) - 2
#define LC_THRESHOLD_TSM_CAL 						1600

#define CH0_INCREASING_SEARCH_DIR						BIT0
#define CH0_DECREASING_SEARCH_DIR						BIT1
#define CH1_INCREASING_SEARCH_DIR						BIT2
#define CH1_DECREASING_SEARCH_DIR						BIT3
#define CH0_COMPLETE													BIT4
#define CH1_COMPLETE													BIT5

#define SEARCH_RANGE  												8

#define ESI_BACKUP_REG_CNT		32

extern const uint16_t ESI_Default_Data[];

void TsmRegBackup(void);
void NoiseLevelBackup(void);
void SaveEsiDacToTxBuffer(void);
void EsiCalDataRestore(void);

void TSM_Auto_cal(void);
void Find_Noise_level(void);
void Set_DAC(void);

void ReCalScanIF(void);
 void EsiCalibrationStateMachine(void);
#endif /* ESICALIBRATION_H_ */

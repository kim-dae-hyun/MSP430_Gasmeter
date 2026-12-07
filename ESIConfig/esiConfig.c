#include <msp430.h>
#include <stdlib.h>
#include "Cust_lgit_target.h"
#include "esiConfig.h"
#include "AppMain.h"
#include "esiCalibration.h"
#include "Valiable.h"
#include "Util.h"
#include "Meter_function.h"
#include "Timer.h"

#ifdef FEATURE_SUPPORT_LC_SENSOR

// return value: actual ESICLKFQ bits
uint8_t getESICLKFQ()
{	
	uint16_t temp;

	temp = ESIOSC;                    					 // get ESICLKFQx bits
	temp = (temp>>8) & 0x3F;
	return temp;
}

// setting: new ESICLKFQ setting is loaded into ESIOSC
void setESICLKFQ(unsigned char setting)
{	
	uint16_t temp;

	temp = ESIOSC;                     					// get actual ESIOSC register content
	temp &= ~(0x3F00);
	temp = ((unsigned int) setting << 8) + temp; 		// and update ESICLKFQ bits
	ESIOSC = temp;
}

//--- ensure that ACLK is stable running before calling this function.
// return parameter is measurement result (ESICNT3 value)
uint8_t EsioscMeasure()
{	
	uint16_t temp;

	ESIOSC &= ~(ESICLKGON);     						// This and next instruction realizes
	                            						//  a clear->set ESICLKGON bit.
	ESIOSC |= ESICLKGON + ESIHFSEL;    					// This starts measurement.
	do
	{
		temp = ESICNT3;         						// get counter value
	} while(temp == 0x01);      						// when measurement has not finished
	                            						//  yet, ESICNT3 value is 0x01
	ESIOSC &= ~(ESICLKGON);     						// Stop ESIOSC oscillator
	return temp;                						// function returns counter value ESICNT3
}
uint8_t MeasureEsiosc_Oversampling()// this function does an averaging of 4 ESIOSC measurement results

{ 
	uint16_t temp;

	temp = (unsigned int) EsioscMeasure();
	temp = temp + (unsigned int) EsioscMeasure();
	temp = temp + (unsigned int) EsioscMeasure();
	temp = temp + (unsigned int) EsioscMeasure();
	temp = temp / 4;
	return (unsigned char)temp;
}

//--- ensure that ACLK is stable running before calling this function.
// target: number of ESIOSC cycles within one ACLK period (e.g. 4.8MHz/ACLK = 4.8MHz/32768Hz = 146.484375 ~ 146)
void EsioscInit(unsigned char target)
{
	int16_t v_Delta;     							// storing the delta between measurement and target
	int16_t v_min;       							// storing minimum delta (v_Delta) within measurement sequence
	uint8_t v_Measure;  							// storing the measurement result
	uint8_t v_Setting;  							// storing actual ESIOSC bit setting
	uint8_t var;
	int8_t v_adder;      							// defines if ESIOSC settings should be incremented or decremented

	// decide if actual ESIOSC frequency is too high or too low
	v_Measure = MeasureEsiosc_Oversampling();
	v_min = v_Measure - target;
	v_Setting = getESICLKFQ();
	if (v_Measure > target)
		v_adder = -1;         							// decrement should be used for following adjustment loop
	else if (v_Measure < target)
		v_adder = 1;          							// increment should be used for following adjustment loop

	if (v_Measure != target) 							// continue only if ESIOSC frequency is not target frequency
	{  // following measurements: adjust ESIOSC frequency till it is closest to target
		do
		{
			var = getESICLKFQ();
			if ((var==0x00) || (var==0x3F))  				// check for under- or overflow
				break;
			
			setESICLKFQ(var+v_adder);
			v_Measure = MeasureEsiosc_Oversampling();
			v_Delta = v_Measure - target;
			if (abs(v_Delta) < abs(v_min))
			{
				v_min = v_Delta;
				v_Setting = getESICLKFQ();
			}
		} while (v_min == v_Delta);
		setESICLKFQ(v_Setting);
	}
}

void EsiRamInitialize(void)
{
#ifdef CUSTOMER_G_TECH
	ESIRAM0 = 0x00;
	ESIRAM1 = 0x43; 
	ESIRAM2 = 0x4C; 
	ESIRAM3 = 0x89; 
	ESIRAM4 = 0x44; 
	ESIRAM5 = 0x01; 
	ESIRAM6 = 0x88; 
	ESIRAM7 = 0x4B; 
	ESIRAM8 = 0x42;
	ESIRAM9 = 0x81; 
	ESIRAM10 = 0x08; 
	ESIRAM11 = 0x4D;
	ESIRAM12 = 0x80; 
	ESIRAM13 = 0x45; 
	ESIRAM14 = 0x4A; 
	ESIRAM15 = 0x09;
#else
	ESIRAM0 = 0x00;
	ESIRAM1 = 0x45; 
	ESIRAM2 = 0x4A; 
	ESIRAM3 = 0x89; 
	ESIRAM4 = 0x42; 
	ESIRAM5 = 0x01; 
	ESIRAM6 = 0x88; 
	ESIRAM7 = 0x4D; 
	ESIRAM8 = 0x44;
	ESIRAM9 = 0x81; 
	ESIRAM10 = 0x08; 
	ESIRAM11 = 0x4B;
	ESIRAM12 = 0x80; 
	ESIRAM13 = 0x43; 
	ESIRAM14 = 0x4C; 
	ESIRAM15 = 0x09;
#endif

}

void esiConfig(void)
{
	// Init the status flag with non-runtime calibration
	// Clear all AFE1 and AFE2 DAC values
	ESICTL = 0;
	
	ESIDAC1R0 = 0;
	ESIDAC1R1 = 0;
	ESIDAC1R2 = 0;
	ESIDAC1R3 = 0;


	ESIDAC2R0 = 0;
	ESIDAC2R1 = 0;
	ESIDAC2R2 = 0;
	ESIDAC2R3 = 0;

	ESIINT2 = 0;                   // clear INT flag of PSM
	ESIINT1 = 0;						// Disable all INT of PSM

	ESITSM = 0;
	ESIPSM = ESIV2SEL;
	ESIAFE = 0;

	ESICNT3 = 0;
	
	ESIOSC = ESICLKFQ5;

	EsioscInit(ESIOSC_DEFAULT);

	// Port pin selection for ESI, all channels for ESI should be selected, even
	// if not all ESICHx channels are used.
	// The un-used pin should be floating, not connected to any other circuit.

	P9SEL1 |= BIT0 + BIT1 + BIT2 + BIT3;
	P9SEL0 |= BIT0 + BIT1 + BIT2 + BIT3;            	// Select mux for ESI function
			
			
	// Disabling input buffer for COMP E can help reduce the leakage current of 
	// I/O.
//	CECTL3 |= (CEPD8|CEPD9|CEPD10|CEPD11|CEPD12|CEPD13|CEPD14|CEPD15);
 // Disable 할 경우 ADC가 동작이 되지 않는다...

	ESIAFE = ESICA1INV + ESIVMIDEN + ESITEN;        // AVCC/2 enable, Excitation enable

	// Initialization of TSM with sampling frequency to ~2340 KHz for initial
	// calibration routines
    ESITSM = ESITSMTRG1 + ESITSMTRG0 + ESI_TSM_START_TRIGGER_DIV_SCAN_MODE;  // 32768 / 14 = 2340

	// Initialization of PSM.
//	ESIPSM = ESICNT2EN +ESICNT1EN +ESICNT0EN + ESIV2SEL +ESICNT2RST +ESICNT1RST + ESICNT0RST;				// ALL counters reset to zero, output TSM clock signal, enable all counters
	ESIPSM = ESICNT2RST +ESICNT1RST + ESICNT0RST + ESICNT2EN +ESICNT1EN +ESICNT0EN;			                // ALL counters reset to zero, output TSM clock signal, enable all counters

	ESICTL = ESIS3SEL2 + ESIS2SEL0 + ESITCH10 + ESICS ;  // OUT1 for PPUS2, OUT0 for PPUS1, no test cycle, ESI not enable yet


	ESITSM0 = 0X0400;    // DAC=off, CA=off,  1xACLK for ACLK sync
	ESITSM1 = 0x202C;	 // DAC=off, CA=off,  5xESICLK, excitation  			    CH.0
	ESITSM2 = 0x0404;	 // DAC=off, CA=off,  1xACLK                				CH.0
	ESITSM3 = 0x0024;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.0
	ESITSM4 = 0x0024;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.0
	ESITSM5 = 0x0024;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.0
	ESITSM6 = 0x0024;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.0
	ESITSM7 = 0x0024;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.0
	ESITSM8 = 0x0024;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.0
	ESITSM9 = 0xF134;	 // DAC=on,  CA=on,   31xESIFCLK, 		          			CH.0
	ESITSM10 = 0x5974;	 // DAC=on,  CA=on,   OUTPUT LATCHES ENABLED,  12xESICLK 	CH.0
	ESITSM11 = 0X0400;   // DAC=off, CA=off,  1xACLCK, Internally damped          	CH.0
	ESITSM12 = 0X0400;   // DAC=off, CA=off,  1xACLCK, Internally damped          	CH.0
	ESITSM13 = 0x20AD;	 // DAC=off, CA=off,  5xESICLK, excitation  			    CH.1
	ESITSM14 = 0x0485;	 // DAC=off, CA=off,  1xACLK                				CH.1
	ESITSM15 = 0x00A5;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.1
	ESITSM16 = 0x00A5;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.1
	ESITSM17 = 0x00A5;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.1
	ESITSM18 = 0x00A5;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.1
	ESITSM19 = 0x00A5;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.1
	ESITSM20 = 0x00A5;	 // DAC=off, CA=off,  1xESIFCLK  , delay tunable  			CH.1
	ESITSM21 = 0xF1B5;	 // DAC=on,  CA=on,   31xESIFCLK			         		CH.1
	ESITSM22 = 0x59F5;	 // DAC=on,  CA=on,   OUTPUT LATCHES ENABLED,  12xESICLK 	CH.1
	ESITSM23 = 0x0200;	 // stop

	EsiRamInitialize();

	ESIINT2 = 0;       // clear INT flag of PSM
	ESIINT1 = 0;		 // disable INT of PSM
}

void LCInitialForwardStateCnt(void)
{
	PrevLCState = ESICNT1;
	PrevLCState -= 4;
	Forward_State_Cnt =3;
}

//*****************************************************************************
//
//! \brief Handles Rotation Detections 
//!
//! This function is automatically generated.
//!
//! \return None
//
//*****************************************************************************
uint8_t handleRotationDetection(void)
{
	uint8_t bExitLpm = 0;
	int16_t diff_V;
	uint16_t CurLCState;

	CurLCState = ESICNT1;
	diff_V = CurLCState - PrevLCState;

	if(diff_V > 0)
	{
		Forward_State_Cnt++;
		if(Forward_State_Cnt >= 4)
		{
			TA3CCTL2 = 0;
			Forward_State_Cnt = 0;
			IncreaseMeterValueISR();
			bExitLpm = 1;
		}
	}
	else if(diff_V < 0)
	{
		PuseStateReverseCnt++;
		Forward_State_Cnt--;
		if(Forward_State_Cnt <=-4)
		{
			Forward_State_Cnt = 0;
			Com3.bit.ReverseFlowInd = 1;
			DecreaseMeterValueISR();
			bExitLpm = 1;
		}
	}
	else // 2단계 점프를 한 경우에는 Count 값을 초기화 한다.. ( 이동중 흔들리는 경우로 판단..)
	{
		PuseStateUnknownCnt++;
		Forward_State_Cnt = 0;
	}
	PrevLCState = CurLCState;
	return bExitLpm;
}


#pragma vector=ESCAN_IF_VECTOR
__interrupt void ISR_ESCAN_IF(void)
{
	uint8_t bExitLpm = 0;
	switch (__even_in_range(ESIIV,ESIIV_ESIIFG2))
	{
		case ESIIV_ESIIFG0:			// ESIIFG0, ESIOUT0 to ESIOUT3 conditions
			ESIINT2 &= ~ESIIFG0;
			break;

		case ESIIV_ESIIFG1:			// ESIIFG1, ESISTOP flag
			ESIINT2 &= ~ESIIFG1;
			LcSensorFlag.EsiStopFlag = 1;
			__low_power_mode_off_on_exit();
			break;

		case ESIIV_ESIIFG2:
			ESIINT2 &= ~ESIIFG2;
			break;	// ESIIFG2, start of TSM sequence

		case ESIIV_ESIIFG3:			// ESIIFG3, ESICNT1 conditions
			ESIINT2 &= ~ESIIFG3;
			break;
			
		case ESIIV_ESIIFG4:			// ESIIFG4, ESICNT2
			ESIINT2 &= ~ESIIFG4;
			break;

		case ESIIV_ESIIFG5:			// ESIIFG5, PSM Q6
			ESIINT2 &= ~ESIIFG5;                						// clear the Q6 flag
			if(EsiCalState >= ESI_INIT_COMPLETE_STATE)
			{
				if(EsiCalState == ESI_RECAL_PENDING_STATE)
				{
					EsiCalState = ESI_RECALIBRATION_INIT_STATE;
					bExitLpm = 1;
				}
				else if(EsiCalState == AFE2_FIND_DAC_FAST_SUCCESSIVE_INIT_STATE) //(!LcSensorFlag.EsiQ6Flag) 로 할 경우 LPM에 진입 전에 Q6 Flag가 먼저 세팅 되는 경우가 있음..
				{
					LcSensorFlag.EsiQ6Flag = 1;
					bExitLpm = 1;
				}
				
				if(handleRotationDetection())
					bExitLpm = 1;
			}
			if(ComBlockEventFlag.bit.Unused_test) // 미사용중 누출 실험 -- 버튼이 눌리면 1로 SETTING
			{
				LcSensorFlag.UnusedTestForLCSensor = 1;
				bExitLpm = 1;
			}
			if(bExitLpm)
				__low_power_mode_off_on_exit();
			break;

		case ESIIV_ESIIFG6:			// ESIIFG6, PSM Q7
			ESIINT2 &= ~ESIIFG6;
			PuseStateUnknownCnt++;
			break;
			
		case ESIIV_ESIIFG7:			// ESIIFG7, ESICNT0
			ESIINT2 &= ~ESIIFG7;
			break;

		case ESIIV_ESIIFG8:			// ESIIFG8, ESIOUT4 to ESIOUT7 conditions 
			ESIINT2 &= ~ESIIFG8;
			break;

		default: 
			break;
	}
}

#endif

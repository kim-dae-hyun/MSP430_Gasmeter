#include <msp430.h>
#include <stdlib.h>
#include <string.h>
#include "Cust_lgit_target.h"
#include "AppMain.h"
#include "esiConfig.h"
#include "esiCalibration.h"
#include "Valiable.h"
#include "Util.h"
#include "Clock.h"
#include "Meter_Function.h"
#include "InfoMemory.h"

#ifdef FEATURE_SUPPORT_LC_SENSOR

#define FEATURE_ONETIME_LOOP

//#define FEATURE_RECALIBRATION_DEBUG
//#define FEATURE_ESI_INIT_DEBUG

#ifdef CUSTOMER_DAE_SUNG
const uint16_t ESI_Default_Data[ESI_BACKUP_REG_CNT]={
	0x1701,0x0400,0x202C,0x0C04,0xA824,0xF824,0xF824,0xF824,
	0x4024,0x0024,0xF134,0x5974,0x0400,0x0400,0x20AD,0x0C85,
	0xD0A5,0xF8A5,0xF8A5,0xF0A5,0x00A5,0x00A5,0xF1B5,0x59F5,
	0x0200,0x0007,0x06B9,0x06C7,0x068A,0x0698,0x06C0,0x0691
};
#elif defined CUSTOMER_DAE_HAN
const uint16_t ESI_Default_Data[ESI_BACKUP_REG_CNT]={
	0x1701,0x0400,0x202C,0x0C04,0xA824,0xF824,0xF824,0xF824,
	0x4024,0x0024,0xF134,0x5974,0x0400,0x0400,0x20AD,0x0C85,
	0xD0A5,0xF8A5,0xF8A5,0xF0A5,0x00A5,0x00A5,0xF1B5,0x59F5,
	0x0200,0x0007,0x06B9,0x06C7,0x068A,0x0698,0x06C0,0x0691
};
#elif defined CUSTOMER_G_TECH
const uint16_t ESI_Default_Data[ESI_BACKUP_REG_CNT]={
	0x2001,0x0400,0x202C,0x0404,0xC824,0xF824,0xF824,0xF824,
	0xF824,0x7824,0xF134,0x5974,0x0400,0x0400,0x20AD,0x0485,
	0xC8A5,0xF8A5,0xF8A5,0x90A5,0x00A5,0x00A5,0xF1B5,0x59F5,
	0x0200,0x0004,0x057E,0x0586,0x04E8,0x04F0,0x0582,0x04EC
};
#endif

#ifdef FEATURE_RECALIBRATION_DEBUG
static char gNewDeltaBuf[20]= "U1:+1234 U2:+1234";
const static char gUnValidCal[]= "NA\n";
#endif

#ifdef FEATURE_ESI_INIT_DEBUG	
static uint16_t EsiCalTxDataLen;
static char* pEsiCalDataBuffer ;
#endif

void TsmRegBackup(void)
{
	uint16_t temp16;
#ifdef  FEATURE_ESI_REGISTER_FULL_BACKUP    
	uint8_t loop;
#ifdef FEATURE_ESI_INIT_DEBUG	
//	uint8_t loopBcd;
//	uint8_t temp;
#endif
#endif
	temp16 = ESIOSC;
	*(uint16_t*)ESIOSC_INFO = temp16;
#ifdef FEATURE_ESI_INIT_DEBUG	
	EsiCalTxDataLen = 0;
	pEsiCalDataBuffer = (char*)T_data.Data.LongData.Buffer;
//	strcpy(pEsiCalDataBuffer+EsiCalTxDataLen, "ESIOSC=0x");
//	EsiCalTxDataLen += 9;
	Uint16Hex2StringChar((uint8_t*)pEsiCalDataBuffer +EsiCalTxDataLen, temp16, 0);
	EsiCalTxDataLen += 4;
	pEsiCalDataBuffer[EsiCalTxDataLen++]=',';
//	pEsiCalDataBuffer[EsiCalTxDataLen++]='\r';
//	pEsiCalDataBuffer[EsiCalTxDataLen++]='\n';
#endif

#ifdef  FEATURE_ESI_REGISTER_FULL_BACKUP
	for(loop = 0; loop < ESI_TSM_REG_MAX; loop++)
	{
		temp16 = *(&ESITSM0 + loop);
		*((uint16_t*)ESITSM0_INFO + loop) = temp16;

#ifdef FEATURE_ESI_INIT_DEBUG	
//		strcpy(pEsiCalDataBuffer + EsiCalTxDataLen, "ESITSM");
//		EsiCalTxDataLen += 6;
//		if(loop > 9)
//		{
//			loopBcd = Hex2Bcd8(loop);
//			temp = (loopBcd >> 4);
//			pEsiCalDataBuffer[EsiCalTxDataLen++]= temp +'0';
//		}
//		else
//			loopBcd = loop;
//		temp = (loopBcd & 0x0F);
//		pEsiCalDataBuffer[EsiCalTxDataLen++]= temp +'0';
//		strcpy(pEsiCalDataBuffer + EsiCalTxDataLen, "=0x");
//		EsiCalTxDataLen += 3;
		Uint16Hex2StringChar((uint8_t*)pEsiCalDataBuffer +EsiCalTxDataLen, temp16, 0);
		EsiCalTxDataLen += 4;
		pEsiCalDataBuffer[EsiCalTxDataLen++]=',';
//		pEsiCalDataBuffer[EsiCalTxDataLen++]='\r';
//		pEsiCalDataBuffer[EsiCalTxDataLen++]='\n';
#endif
	}
#endif    
}

void NoiseLevelBackup(void)
{
	*(uint16_t*)NOISELEVEL_INFO = gNoiseLevel;
#ifdef FEATURE_ESI_INIT_DEBUG	
//	strcpy(pEsiCalDataBuffer+EsiCalTxDataLen, "gNoiseLevel=0x");
//	EsiCalTxDataLen += 14;

	Uint16Hex2StringChar((uint8_t*)pEsiCalDataBuffer +EsiCalTxDataLen, gNoiseLevel, 0);
	EsiCalTxDataLen += 4;
	pEsiCalDataBuffer[EsiCalTxDataLen++]=',';
//	pEsiCalDataBuffer[EsiCalTxDataLen++]='\r';
//	pEsiCalDataBuffer[EsiCalTxDataLen++]='\n';
#endif	
}

void EsiDacBackUp(void)
{
#ifdef  FEATURE_ESI_REGISTER_FULL_BACKUP
	uint16_t temp16;
	uint8_t loop;
#endif    

#ifdef  FEATURE_ESI_REGISTER_FULL_BACKUP
	for(loop = 0; loop < ESI_DAC_REG_MAX; loop++)
	{
		temp16 = *(&ESIDAC1R0 + loop);
		*((uint16_t*)ESIDAC0_INFO + loop) = temp16;

#ifdef FEATURE_ESI_INIT_DEBUG	
//		strcpy(pEsiCalDataBuffer + EsiCalTxDataLen, "ESIDAC1R");
//		EsiCalTxDataLen += 8;
//		pEsiCalDataBuffer[EsiCalTxDataLen++]= loop +'0';
//		strcpy(pEsiCalDataBuffer + EsiCalTxDataLen, "=0x");
//		EsiCalTxDataLen += 3;
		Uint16Hex2StringChar((uint8_t*)pEsiCalDataBuffer +EsiCalTxDataLen, temp16, 0);
		EsiCalTxDataLen += 4;
		pEsiCalDataBuffer[EsiCalTxDataLen++]=',';
//		pEsiCalDataBuffer[EsiCalTxDataLen++]='\r';
//		pEsiCalDataBuffer[EsiCalTxDataLen++]='\n';
#endif		
	}
#endif

	*(uint16_t*)AFEBASE0_INFO = gAFEBase0;
	*(uint16_t*)AFEBASE1_INFO = gAFEBase1;
	*(uint8_t*)ESICALINITCOMPLETE_INFO = 0x01;

#ifdef FEATURE_ESI_INIT_DEBUG	
//	strcpy(pEsiCalDataBuffer + EsiCalTxDataLen, "gAFEBase0=0x");
//	EsiCalTxDataLen += 12;
	Uint16Hex2StringChar((uint8_t*)pEsiCalDataBuffer +EsiCalTxDataLen, gAFEBase0, 0);
	EsiCalTxDataLen += 4;
	pEsiCalDataBuffer[EsiCalTxDataLen++]=',';
//	pEsiCalDataBuffer[EsiCalTxDataLen++]='\r';
//	pEsiCalDataBuffer[EsiCalTxDataLen++]='\n';

//	strcpy(pEsiCalDataBuffer + EsiCalTxDataLen, "gAFEBase1=0x");
//	EsiCalTxDataLen += 12;
	Uint16Hex2StringChar((uint8_t*)pEsiCalDataBuffer +EsiCalTxDataLen, gAFEBase1, 0);
	EsiCalTxDataLen += 4;
	pEsiCalDataBuffer[EsiCalTxDataLen++]='\r';
	pEsiCalDataBuffer[EsiCalTxDataLen++]= '\n';
	pEsiCalDataBuffer[EsiCalTxDataLen++]= 0;
	SendNStringToUart1(pEsiCalDataBuffer, EsiCalTxDataLen);	
#endif	
}


void EsiCalDataRestore(void)
{	
#ifdef  FEATURE_ESI_REGISTER_FULL_BACKUP  
 	uint8_t loop;
#endif
	ESICTL  &= ~ESIEN;
	ESIOSC = *(uint16_t*)ESIOSC_INFO;
	
	P9SEL1 |= BIT0 + BIT1 + BIT2 + BIT3;
	P9SEL0 |= BIT0 + BIT1 + BIT2 + BIT3;            	// Select mux for ESI function
			
	ESIAFE = ESICA1INV + ESIVMIDEN + ESITEN;        // AVCC/2 enable, Excitation enable

	ESIPSM = ESICNT2RST +ESICNT1RST + ESICNT0RST + ESICNT2EN +ESICNT1EN +ESICNT0EN;			                // ALL counters reset to zero, output TSM clock signal, enable all counters

//	ESICTL = ESIS3SEL2 + ESIS2SEL0 + ESITCH10 + ESICS; // OUT1 for PPUS2, OUT0 for PPUS1, no test cycle, ESI not enable yet

#ifdef  FEATURE_ESI_REGISTER_FULL_BACKUP
	for(loop = 0; loop < ESI_TSM_REG_MAX; loop++)
		*(&ESITSM0 + loop) = *((uint16_t*)ESITSM0_INFO + loop);
	for(loop = 0; loop < ESI_DAC_REG_MAX; loop++)
		*(&ESIDAC1R0 + loop) = *((uint16_t*)ESIDAC0_INFO + loop);
#endif

	EsiRamInitialize();

	gNoiseLevel=*(uint16_t*)NOISELEVEL_INFO;

	gAFEBase0 = *(uint16_t*)AFEBASE0_INFO;
	gAFEBase1 = *(uint16_t*)AFEBASE1_INFO;

	ESITSM = ESITSMTRG1 + ESITSMTRG0 + ESI_TSM_START_TRIGGER_DIV_NORMAL_MODE;   // 32738 / 66 = 500Hz 로 북귀..

	ESIPSM = ESICNT2RST +ESICNT1RST + ESICNT0RST + ESIV2SEL +ESICNT2EN +ESICNT1EN +ESICNT0EN; // ALL counters reset to zero, output TSM clock signal, enable all counters

	ESIINT2 = 0;              // clear INT flag of PSM
	ESIINT1 = ESIIE5 |ESIIE6 ;		 // Enable INT of Q6 Q7

	ESICTL = ESIS3SEL2 + ESIS2SEL0 + ESITCH10 + ESICS + ESIEN;      // ESI enable. This will reset all counters of ESI. For actual operation of flowmeter, switch on ESI and will always on till battery drain off
	//ESICTL |= ESIEN;

	EsiCalState= ESI_INIT_COMPLETE_STATE;
	Recalibration_Min_Counter = RECALIBRATION_RERIOD;
	GearRotationNum = GEAR_ROTATE_INITIAL_NUM;
	LCInitialForwardStateCnt();	
	UpdateDisplay();
}

void TSM_Auto_cal_Init(void)
{
	esiConfig();
	EsiChannelStatus = 0;

	MinDACCH0 = 0;
	EsiCh0Counter = 0 ;

	MinDACCH1 = 0;
	EsiCh1Counter = 0 ;

	TA3CCR0 = TA3R + TSM_INIT_TIME_OUT; 
	TA3CCTL0 = CCIE;
	LcSensorFlag.EsiInitTimeOut = 0;

	EsiCalState = FIND_DAC_INIT_STATE;
	UpdateDisplay();
}

void FindDAC_Init(void)
{
	DACBit = 0x0800;
	PrevDACBit = 0x0C00;

	ESIDAC1R0 = DACBit;                 	// set as the middle point
	ESIDAC1R1 = DACBit;                 	// set as the middle point

	ESIDAC1R2 = DACBit;                 	// set as the middle point
	ESIDAC1R3 = DACBit;                 	// set as the middle point
	EsiCalState = FIND_DAC_LOOP_STATE;

	LcSensorFlag.EsiStopFlag = 0;
	ESIINT2 &= ~ESIIFG1;                	// clear the ESISTOP flag
	ESIINT1 |= ESIIE1;						// enable ESISTOP INT
	ESICTL  |= ESIEN;
}

void FindDAC(void)
{
// Start DAC successive approximation routine for selected channels
	// right shift one bit
#ifdef FEATURE_ONETIME_LOOP
	do
	{
#endif	
		LcSensorFlag.EsiStopFlag = 0;

		DACBit >>= 1;

		// Channel 0
		if (!(ESIPPU&ESIOUT0))                  // channel 0;
		{
			ESIDAC1R0 |= DACBit;     		// keep the previous bit and set the next bit
			ESIDAC1R1 |= DACBit;			// keep the previous bit and set the next bit
		}
		else
		{
			// reset the previous bit and set the next bit
			ESIDAC1R0 ^= PrevDACBit;		// reset the previous bit and set the next bit
			ESIDAC1R1 ^= PrevDACBit;		// reset the previous bit and set the next bit
		}
		// Channel 1
		if (!(ESIPPU&ESIOUT1))					// channel 1;
		{
			ESIDAC1R2 |= DACBit;     		// keep the previous bit and set the next bit
			ESIDAC1R3 |= DACBit;			// keep the previous bit and set the next bit
		}
		else
		{
			// reset the previous bit and set the next bit
			ESIDAC1R2 ^= PrevDACBit;		// reset the previous bit and set the next bit
			ESIDAC1R3 ^= PrevDACBit;		// reset the previous bit and set the next bit
		}
		PrevDACBit >>= 1;
#ifdef FEATURE_ONETIME_LOOP		
		while(!LcSensorFlag.EsiStopFlag)
			__low_power_mode_3();  
	}while(DACBit);
#endif

	if(!DACBit)
		TSM_Auto_cal();
	else if(LcSensorFlag.EsiInitTimeOut)
	{
		TA3CCTL0 = 0;
		ESICTL  &= ~ESIEN; 
		EsiCalState = TSM_AUTO_CAL_INIT_STATE;
	}
}


void TSM_Auto_cal(void)
{
	int16_t mathTemp;
	uint16_t i;

	MaxDACCH0 = ESIDAC1R0;
	MaxDACCH1 = ESIDAC1R2;

	// Channel 0 TSM Auto-calibration
	if(!(EsiChannelStatus&CH0_COMPLETE))
	{
		if (MaxDACCH0 > LC_THRESHOLD_TSM_CAL)
		{
			if (MaxDACCH0 > MinDACCH0)
				mathTemp = MaxDACCH0 - MinDACCH0;
			else
				mathTemp = MinDACCH0 - MaxDACCH0;

			EsiCh0Counter++;

			if (mathTemp > 12)
			{
				if (EsiCh0Counter > CYCLE_WIDTH)
				{
					for (i= 0; i< EsiCh0Counter / 2 ; i++)
						ESITSM3 -= 0x0800;	 
					
					EsiChannelStatus |= CH0_COMPLETE;
				}
				else
				{
					EsiCh0Counter = 0;
					MinDACCH0 = MaxDACCH0;
				}
			}
			else
				MinDACCH0 = MaxDACCH0;
		}

		if(!(EsiChannelStatus&CH0_COMPLETE))
		{
			// Determine which high frequency state can increment state
			// duration by 1
			if (!((ESITSM3&0xF800) == 0xF800)) { ESITSM3 += 0x0800 ;}
			else if (!((ESITSM4&0xF800) == 0xF800)) { ESITSM4 += 0x0800 ;}
			else if (!((ESITSM5&0xF800) == 0xF800)) { ESITSM5 += 0x0800 ;}
			else if (!((ESITSM6&0xF800) == 0xF800)) { ESITSM6 += 0x0800 ;}
			else if (!((ESITSM7&0xF800) == 0xF800)) { ESITSM7 += 0x0800 ;}
			else if (!((ESITSM8&0xF800) == 0xF800)) { ESITSM8 += 0x0800 ;}
			else    
			{
				ESITSM2 += 0x0800;
				ESITSM3 &= 0X07FF;
				ESITSM4 &= 0X07FF;
				ESITSM5 &= 0X07FF;
				ESITSM6 &= 0X07FF;
				ESITSM7 &= 0X07FF;
				ESITSM8 &= 0X07FF;
				MinDACCH0 = MaxDACCH0 = 0;
				EsiCh0Counter = 0;
			}
		}
	}		// Channel 1 TSM Auto-calibration
	if(!(EsiChannelStatus & CH1_COMPLETE))
	{
		if (MaxDACCH1 > LC_THRESHOLD_TSM_CAL)
		{
			if (MaxDACCH1 > MinDACCH1)
				mathTemp = MaxDACCH1 - MinDACCH1;
			else
				mathTemp = MinDACCH1 - MaxDACCH1;

			EsiCh1Counter++;

			if (mathTemp > 12)
			{
				if (EsiCh1Counter > CYCLE_WIDTH)
				{
					for (i= 0; i< EsiCh1Counter / 2 ; i++)
						ESITSM15 -= 0x0800;
					
					EsiChannelStatus |= CH1_COMPLETE;
				}
				else
				{
					EsiCh1Counter = 0;
					MinDACCH1 = MaxDACCH1;
				}
			}
			else
				MinDACCH1 = MaxDACCH1;
		}

		if(!(EsiChannelStatus&CH1_COMPLETE))
		{
			// Determine which high frequency state can increment state
			// duration by 1
			if (!((ESITSM15&0xF800) == 0xF800)) { ESITSM15 += 0x0800 ;}
			else if (!((ESITSM16&0xF800) == 0xF800)) { ESITSM16 += 0x0800 ;}
			else if (!((ESITSM17&0xF800) == 0xF800)) { ESITSM17 += 0x0800 ;}
			else if (!((ESITSM18&0xF800) == 0xF800)) { ESITSM18 += 0x0800 ;}
			else if (!((ESITSM19&0xF800) == 0xF800)) { ESITSM19 += 0x0800 ;}
			else if (!((ESITSM20&0xF800) == 0xF800)) { ESITSM20 += 0x0800 ;}
			else    
			{
				ESITSM14 += 0x0800;
				ESITSM15 &= 0X07FF;
				ESITSM16 &= 0X07FF;
				ESITSM17 &= 0X07FF;
				ESITSM18 &= 0X07FF;
				ESITSM19 &= 0X07FF;
				ESITSM20 &= 0X07FF;
				MinDACCH1 = MaxDACCH1 = 0;
				EsiCh1Counter = 0;
			}
		}
	}
	if((EsiChannelStatus==(CH0_COMPLETE | CH1_COMPLETE)))
	{
		ESICTL  &= ~ESIEN;  // ESI를 멈추어야 TSM이 고정된다..
		EsiCalState = FIND_NOISE_LEVEL_INIT_STATE;
		TA3CCTL0 = 0;
		TsmRegBackup();
	}
	else if(LcSensorFlag.EsiInitTimeOut)
	{
		TA3CCTL0 = 0;
		ESICTL  &= ~ESIEN; 
		EsiCalState = TSM_AUTO_CAL_INIT_STATE;
	}
	else	// TSM Loop Continue..
		EsiCalState = FIND_DAC_INIT_STATE;

}

void Find_Noise_level_Init(void)
{

	MinDACCH0 = 0x0FFF;
	MaxDACCH0 = 0x0000;
	MinDACCH1 = 0x0FFF;
	MaxDACCH1 = 0x0000;

	TA3CCR0 = TA3R + NOISE_LEVEL_FOUND_TIME_OUT; 
	TA3CCTL0 = CCIE;
	LcSensorFlag.EsiInitTimeOut = 0;

	EsiCalState = FIND_DAC_FAST_RANGE_INIT_STATE;
	UpdateDisplay();
}

void FindDAC_Fast_Range_Init(void)
{
	FindDacRangeValue= SEARCH_RANGE;
	EsiChannelStatus=0;

	// Set DAC starting point
	ESIDAC1R1 = ESIDAC1R0;            	// set DAC from the starting point
	ESIDAC1R3 = ESIDAC1R2;           	// set DAC from the starting point
	// This is the searching Loop enable bit.
	EsiCalState = FIND_DAC_FAST_RANGE_LOOP_STATE;

	LcSensorFlag.EsiStopFlag = 0;
	ESIINT2 &= ~ESIIFG1;                	   // clear the ESISTOP flag
	ESICTL  |= ESIEN; 
}

void FindDAC_Fast_Range(void)
{
#ifdef FEATURE_ONETIME_LOOP
	do
	{
#endif	
		LcSensorFlag.EsiStopFlag = 0;  	//	 wait for the ESISTOP flag
		
		if(!(EsiChannelStatus&CH0_COMPLETE))
		{
			// channel 0;
			if (ESIPPU&ESIOUT0)                     // channel 0;
			{
				// check if there is a decreasing direction mark of channel 0.
				// if yes, put a completion mark for channel 0
				// if no, put a direction mark pointing to increasing for channel 0.
				if(EsiChannelStatus&CH0_DECREASING_SEARCH_DIR)
					EsiChannelStatus |= CH0_COMPLETE;
				else
					EsiChannelStatus |= CH0_INCREASING_SEARCH_DIR;

				ESIDAC1R0 -= FindDacRangeValue;     		// decrease the DAC by a value of "Range"
				ESIDAC1R1 -= FindDacRangeValue;
			}
			else
			{
				// check if there is a increasing direction mark of channel 0.
				// if yes, put a completion mark for channel 0
				// if no, put a direction mark pointing to decreasing for channel 0.
				if(EsiChannelStatus&CH0_INCREASING_SEARCH_DIR)
					EsiChannelStatus |= CH0_COMPLETE;
				else
					EsiChannelStatus |= CH0_DECREASING_SEARCH_DIR;

				ESIDAC1R0 += FindDacRangeValue;				// increase the DAC by a value of "Range"
				ESIDAC1R1 += FindDacRangeValue;
			}
		}

		if(!(EsiChannelStatus&CH1_COMPLETE))
		{
			// channel 1;
			if (ESIPPU&ESIOUT1)						// channel 1;
			{
				// check if there is a decreasing direction mark of channel 1.
				// if yes, put a completion mark for channel 1
				// if no, put a direction mark pointing to increasing for channel 1.
				if(EsiChannelStatus&CH1_DECREASING_SEARCH_DIR)
					EsiChannelStatus |= CH1_COMPLETE;
				else 
					EsiChannelStatus |= CH1_INCREASING_SEARCH_DIR;
				// decrease the CH1 DAC registers by a value of "FindDacRangeValue"
				ESIDAC1R2 -= FindDacRangeValue;     		// decrease the DAC by a value of "Range"
				ESIDAC1R3 -= FindDacRangeValue;
			} 
			else 
			{
				// check if there is a increasing direction mark of channel 1.
				// if yes, put a completion mark for channel 1
				// if no, put a direction mark pointing to decreasing for channel 1.
				if(EsiChannelStatus&CH1_INCREASING_SEARCH_DIR)
					EsiChannelStatus |= CH1_COMPLETE;
				else
					EsiChannelStatus |= CH1_DECREASING_SEARCH_DIR;
				// increase the CH1 DAC registers by a value of "FindDacRangeValue"
				ESIDAC1R2 += FindDacRangeValue;				// increase the DAC by a value of "Range"
				ESIDAC1R3 += FindDacRangeValue;
			}
		}
		
		if((EsiChannelStatus&CH0_COMPLETE) && (EsiChannelStatus&CH1_COMPLETE))
		{
			if (FindDacRangeValue > 1)
			{
				// clear the flag of completion
				EsiChannelStatus = 0;
				FindDacRangeValue = 1;
			} 
		}
#ifdef FEATURE_ONETIME_LOOP		
		while(!LcSensorFlag.EsiStopFlag)
			__low_power_mode_3();  
	}while(!(EsiChannelStatus&CH0_COMPLETE) || !(EsiChannelStatus&CH1_COMPLETE) ||(FindDacRangeValue > 1));
#endif

	if((EsiChannelStatus&CH0_COMPLETE) && (EsiChannelStatus&CH1_COMPLETE) && (FindDacRangeValue == 1))
		Find_Noise_level();
	else if(LcSensorFlag.EsiInitTimeOut)
	{
		TA3CCTL0 = 0;
		ESICTL  &= ~ESIEN; 
		EsiCalState = TSM_AUTO_CAL_INIT_STATE;
	}
}


void Find_Noise_level(void)
{
	uint16_t ThresholdH0;
	uint16_t ThresholdH1;

	if ( ESIDAC1R1 < MinDACCH0 ) {MinDACCH0 = ESIDAC1R1 ;}
	if ( ESIDAC1R0 > MaxDACCH0 ) {MaxDACCH0 = ESIDAC1R0 ;}
	if ( ESIDAC1R3 < MinDACCH1 ) {MinDACCH1 = ESIDAC1R3 ;}
	if ( ESIDAC1R2 > MaxDACCH1 ) {MaxDACCH1 = ESIDAC1R2 ;}

	ThresholdH0 = MaxDACCH0 - MinDACCH0;
	ThresholdH1 = MaxDACCH1 - MinDACCH1;
	
	if(PreThresholdH0 == ThresholdH0)
		Threshold0StableCnt++;
	else
		Threshold0StableCnt = 0;

	if(PreThresholdH1 == ThresholdH1)
		Threshold1StableCnt++;
	else
		Threshold1StableCnt = 0;
	
	PreThresholdH0 = ThresholdH0;
	PreThresholdH1 = ThresholdH1;
	
	if(Threshold0StableCnt > NOISE_LEVEL_STABLE_DECISION && Threshold1StableCnt > NOISE_LEVEL_STABLE_DECISION)
	{
		TA3CCTL0 = 0;

		if (ThresholdH0 > ThresholdH1)
			gNoiseLevel = ThresholdH0;
		else
			gNoiseLevel = ThresholdH1;

		if(gNoiseLevel < NOISE_LEVEL_MAXIMUM)
		{
			ESICTL  &= ~ESIEN;

			gAFEBase0 = ESIDAC1R0;
			gAFEBase1 = ESIDAC1R2;
			EsiCalState = SET_DAC_INIT_STATE;
			NoiseLevelBackup();
		}
		else
			EsiCalState = TSM_AUTO_CAL_INIT_STATE; //처음 부터 다시..
	}
	else	if(LcSensorFlag.EsiInitTimeOut)
	{
		TA3CCTL0 = 0;
		ESICTL  &= ~ESIEN; 
		EsiCalState = TSM_AUTO_CAL_INIT_STATE;
	}
	else
		EsiCalState = FIND_DAC_FAST_RANGE_INIT_STATE;

}

//******************************************************************************
//
// When the disc is rotating, the Max and Min of signal is found and their
// difference is required to be larger than gStateSeparation.
//
// After reaching the gStateSeparation, it will keep rotating for one more
// second to ensure a complete rotation is calibrated.
//
//******************************************************************************
void Set_DAC_Init(void)
{
	MinDACCH0 = 4096;
	MaxDACCH0 = 0;
	MinDACCH1 = 4096;
	MaxDACCH1 = 0;
	EsiChannelStatus = 0;

	ESIDAC1R0 = gAFEBase0;
	ESIDAC1R2 = gAFEBase1;
	
	PreThresholdH0 = 0;
	PreThresholdH1 = 0 ;
	Threshold0StableCnt = 0;
	Threshold1StableCnt = 0;

	TA3CCR0 = TA3R + SET_DAC_TIME_OUT; 
	TA3CCTL0 = CCIE;
	LcSensorFlag.EsiInitTimeOut = 0;

	EsiCalState= FIND_DAC_FAST_SUCCESSIVE_INIT_STATE;
	UpdateDisplay();
}

void FindDAC_Fast_Successive_Init(void)
{
	ESIDAC1R1 = ESIDAC1R0;    // set as the middle point
	ESIDAC1R3 = ESIDAC1R2;    // set as the middle point

	/*******************************************************************************
	* Sets DACBit to proper FindDacRange based on rangeNum
	******************************************************************************/
	DACBit = 0x0010;  // params->FindDacRange = 5;
	EsiCalState = FIND_DAC_FAST_SUCCESSIVE_LOOP_STATE;

	LcSensorFlag.EsiStopFlag = 0;
	ESIINT2 &= ~ESIIFG1;                	// clear the ESISTOP flag
	ESICTL  |= ESIEN;
}

void FindDAC_Fast_Successive(void)
{
#ifdef FEATURE_ONETIME_LOOP		
	do
	{	
#endif	
		LcSensorFlag.EsiStopFlag = 0;
		if (!(ESIPPU&ESIOUT0))                  // channel 0;
		{
			ESIDAC1R0 += DACBit;
			ESIDAC1R1 += DACBit;
		} 
		else 
		{
			ESIDAC1R0 -= DACBit;
			ESIDAC1R1 -= DACBit;
		}

		if (!(ESIPPU&ESIOUT1))					// channel 1;
		{
			ESIDAC1R2 += DACBit;
			ESIDAC1R3 += DACBit;
		}
		else 
		{
			ESIDAC1R2 -= DACBit;
			ESIDAC1R3 -= DACBit;
		}
		DACBit >>= 1;
#ifdef FEATURE_ONETIME_LOOP		
		while(!LcSensorFlag.EsiStopFlag)
			__low_power_mode_3();  
	}while(DACBit);
#endif

	if(!DACBit)
		Set_DAC();
	else if(LcSensorFlag.EsiInitTimeOut)
	{
		TA3CCTL0 = 0;
		ESICTL  &= ~ESIEN; 
		EsiCalState = SET_DAC_INIT_STATE;
	}
}

void Set_DAC(void)
{
	uint16_t ThresholdH0;
	uint16_t ThresholdH1;

	uint8_t StateSeparation;
	// minimum times 4, maximum 6;
	StateSeparation = gNoiseLevel*(DEFAULT_SEPERATION_FACTOR-1) + (gNoiseLevel >>1);
	
	if ( ESIDAC1R1 < MinDACCH0 ) {MinDACCH0 = ESIDAC1R1 ;}
	if ( ESIDAC1R0 > MaxDACCH0 ) {MaxDACCH0 = ESIDAC1R0 ;}
	if ( ESIDAC1R3 < MinDACCH1 ) {MinDACCH1 = ESIDAC1R3 ;}
	if ( ESIDAC1R2 > MaxDACCH1 ) {MaxDACCH1 = ESIDAC1R2 ;}

	// To detect the a change due to rotation
	// if a separation of gStateSeparation is found, a rotation is
	// detected and keep running for 1 second to find the max and min

	ThresholdH0 = MaxDACCH0 - MinDACCH0;
	ThresholdH1 = MaxDACCH1 - MinDACCH1;


	// check for valid separation

	if (ThresholdH0 > StateSeparation)
		EsiChannelStatus |= CH0_COMPLETE;
	if (ThresholdH1 > StateSeparation)
		EsiChannelStatus |= CH1_COMPLETE;

	if(EsiChannelStatus==(CH0_COMPLETE | CH1_COMPLETE))
	{	
		if(PreThresholdH0 == ThresholdH0)
			Threshold0StableCnt++;
		else
			Threshold0StableCnt = 0;

		if(PreThresholdH1 == ThresholdH1)
			Threshold1StableCnt++;
		else
			Threshold1StableCnt = 0;
		
		PreThresholdH0 = ThresholdH0;
		PreThresholdH1 = ThresholdH1;
	
		if(Threshold0StableCnt > SET_DAC_STABLE_DECISION && Threshold1StableCnt > SET_DAC_STABLE_DECISION)
		{
			TA3CCTL0 = 0;
			ESICTL  &= ~ESIEN;  
			// "+" for INV version, "-" for non-INV version
			gAFEBase0 = (MaxDACCH0 + MinDACCH0);
			gAFEBase0 >>= 1;
			gAFEBase1 = (MaxDACCH1 + MinDACCH1);
			gAFEBase1 >>= 1;

			ESIDAC1R0 = gAFEBase0 - gNoiseLevel;                          // "-" for INV version, "+" for non-INV version
			ESIDAC1R1 = gAFEBase0 + gNoiseLevel;                          // "-" for INV version, "+" for non-INV version
			
			ESIDAC1R2 = gAFEBase1 - gNoiseLevel;							// "-" for INV version, "+" for non-INV version
			ESIDAC1R3 = gAFEBase1 + gNoiseLevel;                          // "-" for INV version, "+" for non-INV version			

			ESITSM = ESITSMTRG1 + ESITSMTRG0 + ESI_TSM_START_TRIGGER_DIV_NORMAL_MODE;   // 32738 / 66 = 500Hz 로 북귀..

			ESIPSM = ESICNT2RST +ESICNT1RST + ESICNT0RST + ESIV2SEL +ESICNT2EN +ESICNT1EN +ESICNT0EN; // ALL counters reset to zero, output TSM clock signal, enable all counters

			ESIINT2 = 0;              // clear INT flag of PSM
			ESIINT1 = ESIIE5 |ESIIE6 ;		 // Enable INT of Q6 Q7

			ESICTL  |= ESIEN;      // ESI enable. This will reset all counters of ESI. For actual operation of flowmeter, switch on ESI and will always on till battery drain off

			EsiCalState= ESI_INIT_COMPLETE_STATE;
			GearRotationNum = GEAR_ROTATE_INITIAL_NUM;
			Recalibration_Min_Counter = RECALIBRATION_RERIOD;
			LCInitialForwardStateCnt();
			UpdateDisplay();
			EsiDacBackUp();
			Clock_Setting_1Mhz();
		}
		else
			EsiCalState= FIND_DAC_FAST_SUCCESSIVE_INIT_STATE;
	}
	else if(LcSensorFlag.EsiInitTimeOut)
	{
		TA3CCTL0 = 0;
		ESICTL  &= ~ESIEN; 
		EsiCalState = SET_DAC_WAIT_STATE;
		EsiSetDacRetryGuardTimeSec = SET_DAC_RETRY_GUARD_TIME_SEC; // wait assigned timer and then retry
	}
	else
		EsiCalState = FIND_DAC_FAST_SUCCESSIVE_INIT_STATE;

}

void ReCalScanIF_Init(void)
{
	Clock_Setting_8Mhz();

	TA3CCR1 = TA3R + RECAL_TIME_OUT; 
	TA3CCTL1 = CCIE;
	LcSensorFlag.EsiReCalTimeOut = 0;

	EsiCh1Counter = 0;
	MinDACCH0 =0;
	MaxDACCH0 =0;
	MinDACCH1 =0;
	MaxDACCH1 =0;

	ESIAFE = ESIDAC2EN + ESICA2EN + ESICA2INV + ESICA1INV + ESIVMIDEN +ESITEN;
	ESITSM = ESITSMTRG1 + ESITSMTRG0 + ESI_TSM_START_TRIGGER_DIV_SCAN_MODE;  // 32768 / 14 = 2340

	EsiCalState = AFE2_FIND_DAC_FAST_SUCCESSIVE_INIT_STATE;
	LcSensorFlag.EsiQ6Flag = 0;
}

void AFE2_FindDAC_Fast_Successive_Init(void)
{
	LcSensorFlag.EsiQ6Flag = 0;
	ESIDAC2R0 = gAFEBase0;
	ESIDAC2R1 = gAFEBase0;

	ESIDAC2R2 = gAFEBase1;
	ESIDAC2R3 = gAFEBase1;

	DACBit   = 0x0010;
	EsiCalState = AFE2_FIND_DAC_FAST_SUCCESSIVE_LOOP_STATE;
	LcSensorFlag.EsiStopFlag = 0;
	ESIINT2 &= ~ESIIFG1;
	ESIINT1 |= ESIIE1;	//ESISTOP INT Enable
}

void AFE2_FindDAC_Fast_Successive(void)
{
#ifdef FEATURE_ONETIME_LOOP		
	do
	{	
#endif	
		LcSensorFlag.EsiStopFlag = 0;
		if (!(ESIPPU&ESIOUT4))                     		// channel 0;
		{
			ESIDAC2R0 += DACBit;
			ESIDAC2R1 += DACBit;
		} 
		else
		{
			ESIDAC2R0 -= DACBit;
			ESIDAC2R1 -= DACBit;
		}

		if (!(ESIPPU&ESIOUT5))							// channel 1;
		{
			ESIDAC2R2 += DACBit;
			ESIDAC2R3 += DACBit;
		} 
		else 
		{
			ESIDAC2R2 -= DACBit;
			ESIDAC2R3 -= DACBit;
		}
		DACBit >>= 1;
#ifdef FEATURE_ONETIME_LOOP		
		while(!LcSensorFlag.EsiStopFlag)
			__low_power_mode_3();  
	}while(DACBit);
#endif
	if(!DACBit)
		ReCalScanIF();
	else if(LcSensorFlag.EsiInitTimeOut)
	{
		ESIINT1 &= ~ESIIE1;//ESISTOP INT Disable
		TA3CCTL1 = 0;
		 ESIAFE = ESICA1INV + ESIVMIDEN + ESITEN;
		 ESITSM = ESITSMTRG1 + ESITSMTRG0 + ESI_TSM_START_TRIGGER_DIV_NORMAL_MODE;
		Recalibration_Min_Counter = RECALIBRATION_RETRY_RERIOD;
		EsiCalState = ESI_INIT_COMPLETE_STATE;		//실패 한 경우.. Retry Priod 시간 후 재 시도 한다..
		Clock_Setting_1Mhz();
#ifdef FEATURE_RECALIBRATION_DEBUG
		SendNStringToUart1(gUnValidCal, 3);
#endif
	}

}

void ReCalScanIF(void)
{
	uint16_t NewLevel;
	uint16_t delta;
	int16_t signed_delta;
	uint8_t sensorState;

#ifdef FEATURE_RECALIBRATION_DEBUG
	uint16_t DeltaBcd;
#endif
	sensorState = (char)(ESIPPU& 0x0003);
	switch(sensorState)  // 0 --> 1-->3 --> 2 // 2단계 이상 stable 한 것을 사용 한다.. 가령 0 --> 1로 갈때는 ch1은 계속 0이므로 Ch1min을 취한다..
	{
		case 0x00:
			MinDACCH0 += ESIDAC2R1;
			break;

		case 0x01:
			MinDACCH1 += ESIDAC2R3;
			break;

		case 0x02:
			MaxDACCH1 += ESIDAC2R2;
			break;

		case 0x03:
			MaxDACCH0 += ESIDAC2R0;
			break;			
		default:
			break;
	}
	EsiCh1Counter++;

	if(EsiCh1Counter >= RECALIBRACTION_MEASURE_COUNT)
	{
		MaxDACCH0 /= RECALIBRACTION_CIRCLE_COUNT;
		MinDACCH0 /= RECALIBRACTION_CIRCLE_COUNT;
		MaxDACCH1 /= RECALIBRACTION_CIRCLE_COUNT;
		MinDACCH1 /= RECALIBRACTION_CIRCLE_COUNT;

		//CH0 ...
		NewLevel  = (MaxDACCH0 + MinDACCH0);
		NewLevel >>= 1;
		signed_delta = NewLevel - gAFEBase0;
		delta = abs(signed_delta);
#ifdef FEATURE_RECALIBRATION_DEBUG
		DeltaBcd = Hex2Bcd16(delta);
		if(signed_delta <0)
			gNewDeltaBuf[3] = '-';
		else
			gNewDeltaBuf[3] = '+';
			
		gNewDeltaBuf[4] = (DeltaBcd >>12) +'0';
		gNewDeltaBuf[5] = ((DeltaBcd >>8) &0x0F) +'0';
		gNewDeltaBuf[6] = ((DeltaBcd >>4) &0x0F) +'0';				
		gNewDeltaBuf[7] = (DeltaBcd &0x0F) +'0';
#endif		

		if (delta < DELTA_LEVEL_MAX && delta != 0)
		{
			ESIDAC1R0 = NewLevel - gNoiseLevel;               // gNoiseLevel, "-" for INV version, "+" for non-INV version
			ESIDAC1R1 = NewLevel + gNoiseLevel;				  // gNoiseLevel, "+" for INV version, "-" for non-INV version
			gAFEBase0  = NewLevel;  //innobase 추가..
			*(uint16_t*)AFEBASE0_INFO = gAFEBase0;
		}
	//CH1 ...	
		NewLevel  = (MaxDACCH1 + MinDACCH1);
		NewLevel >>= 1;
		signed_delta = NewLevel - gAFEBase1;
		delta = abs(signed_delta);
#ifdef FEATURE_RECALIBRATION_DEBUG
		DeltaBcd = Hex2Bcd16(delta);
		if(signed_delta <0)
			gNewDeltaBuf[12] = '-';
		else
			gNewDeltaBuf[12] = '+';

		gNewDeltaBuf[13] = (DeltaBcd >>12) +'0';
		gNewDeltaBuf[14] = ((DeltaBcd >>8) &0x0F) +'0';
		gNewDeltaBuf[15] = ((DeltaBcd >>4) &0x0F) +'0';				
		gNewDeltaBuf[16] = (DeltaBcd &0x0F) +'0';
		gNewDeltaBuf[17] = '\n';
		SendNStringToUart1(gNewDeltaBuf, 18);
#endif		
		if (delta < DELTA_LEVEL_MAX && delta != 0)
		{
			ESIDAC1R2 = NewLevel - gNoiseLevel;               // gNoiseLevel, "-" for INV version, "+" for non-INV version
		   	ESIDAC1R3 = NewLevel + gNoiseLevel;               // gNoiseLevel, "+" for INV version, "-" for non-INV version
		   	gAFEBase1  = NewLevel; //innobase 추가..
		   	*(uint16_t*)AFEBASE1_INFO = gAFEBase1;
		}

		ESIINT1 &= ~ESIIE1;//ESISTOP INT Disable
		TA3CCTL1 = 0;
		ESIAFE = ESICA1INV + ESIVMIDEN + ESITEN;
		ESITSM = ESITSMTRG1 + ESITSMTRG0 + ESI_TSM_START_TRIGGER_DIV_NORMAL_MODE; //32768 / 66 = 496Hz
		Recalibration_Min_Counter = RECALIBRATION_RERIOD;		// Recalibration은 timer가 Expired되어도 Circle이 되어야 시작하므로 여기서 다시 초기화를 해줘야 한다..
		EsiCalState = ESI_INIT_COMPLETE_STATE;
		Clock_Setting_1Mhz();
	}
	else	if(LcSensorFlag.EsiReCalTimeOut)
	{	
		ESIINT1 &= ~ESIIE1;//ESISTOP INT Disable
		TA3CCTL1 = 0;
		 ESIAFE = ESICA1INV + ESIVMIDEN + ESITEN;
		 ESITSM = ESITSMTRG1 + ESITSMTRG0 + ESI_TSM_START_TRIGGER_DIV_NORMAL_MODE; //32768 / 66 = 496Hz
		Recalibration_Min_Counter = RECALIBRATION_RETRY_RERIOD;
		EsiCalState = ESI_INIT_COMPLETE_STATE;		//실패 한 경우.. Retry Priod 시간 후 재 시도 한다..
		Clock_Setting_1Mhz();
#ifdef FEATURE_RECALIBRATION_DEBUG
		SendNStringToUart1(gUnValidCal, 3);
#endif
	}
	else
		EsiCalState = AFE2_FIND_DAC_FAST_SUCCESSIVE_INIT_STATE;
}

void EsiCalibrationStateMachine(void)
{	
	switch(EsiCalState)
	{
		case TSM_AUTO_CAL_INIT_STATE:
			TSM_Auto_cal_Init();
		case FIND_DAC_INIT_STATE:
			FindDAC_Init();
		case FIND_DAC_LOOP_STATE:
			if(LcSensorFlag.EsiStopFlag)
				FindDAC();
			break;
			
		case FIND_NOISE_LEVEL_INIT_STATE:
			Find_Noise_level_Init();
		case FIND_DAC_FAST_RANGE_INIT_STATE:
			FindDAC_Fast_Range_Init();
		case FIND_DAC_FAST_RANGE_LOOP_STATE:
			if(LcSensorFlag.EsiStopFlag)
				FindDAC_Fast_Range();
			break;
			
		case SET_DAC_INIT_STATE:
			Set_DAC_Init();
		case FIND_DAC_FAST_SUCCESSIVE_INIT_STATE:
			FindDAC_Fast_Successive_Init();
		case FIND_DAC_FAST_SUCCESSIVE_LOOP_STATE:
			if(LcSensorFlag.EsiStopFlag)
				FindDAC_Fast_Successive();
			break;
			
		case ESI_RECALIBRATION_INIT_STATE:
			ReCalScanIF_Init();  
		case AFE2_FIND_DAC_FAST_SUCCESSIVE_INIT_STATE:
			if(LcSensorFlag.EsiQ6Flag)
				AFE2_FindDAC_Fast_Successive_Init();
			break;
		case AFE2_FIND_DAC_FAST_SUCCESSIVE_LOOP_STATE:
			if(LcSensorFlag.EsiStopFlag)
				AFE2_FindDAC_Fast_Successive();
			break;
		default:
			break;
	}
}

#endif

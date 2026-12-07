#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Adc.h"
#include "Memory.h"
#include "Timer.h"

// 330k : 100k,  V = 3 * 10 / 33; max 0.0909 V 
const static uint16_t BattaryLevelTable[]={345, 340, 335, 330, 325, 320, 315, 310};
static BatteryBarType BatteryBarCnt= BATT_BAR_INIT;
void Battary_Check_Update_Status(void)
{
//	static uint8_t	LowBatteryCheckRetryCnt= 0;
	Com.bit.BattaryUpdateStatus =0;

	if(Com1.bit.BatteryRemovalState)
		return;

	ICON_BAT_L0_MEM |= ICON_BAT_L0;

	if(BatteryBarCnt == BATT_BAR_INIT)
	{
		ICON_BAT_L1_MEM |= ICON_BAT_L1;
		ICON_BAT_L2_MEM |= ICON_BAT_L2;
		ICON_BAT_L3_MEM |= ICON_BAT_L3;		
		ICON_BAT_L4_MEM |= ICON_BAT_L4; 
		Battery._1mV = 820;
		Battery.Voltage = 367;
		BatteryBarCnt = BATT_BAR_4;
        return;
	}
	
	if( Battery.Voltage > BattaryLevelTable[0])
	{
		ICON_BAT_L1_MEM |= ICON_BAT_L1;
		ICON_BAT_L2_MEM |= ICON_BAT_L2;
		ICON_BAT_L3_MEM |= ICON_BAT_L3;		
		ICON_BAT_L4_MEM |= ICON_BAT_L4; 
		BatteryBarCnt = BATT_BAR_4;
	}
	else if( Battery.Voltage > BattaryLevelTable[1])
	{
		if(BatteryBarCnt < BATT_BAR_4)
		{
			ICON_BAT_L1_MEM |= ICON_BAT_L1;
			ICON_BAT_L2_MEM |= ICON_BAT_L2;
			ICON_BAT_L3_MEM |= ICON_BAT_L3; 	
			ICON_BAT_L4_MEM &= ~ICON_BAT_L4; 
			BatteryBarCnt = BATT_BAR_3;
		}
	}
	else if( Battery.Voltage > BattaryLevelTable[2])
	{
		ICON_BAT_L1_MEM |= ICON_BAT_L1;
		ICON_BAT_L2_MEM |= ICON_BAT_L2;
		ICON_BAT_L3_MEM |= ICON_BAT_L3;		
		ICON_BAT_L4_MEM &= ~ICON_BAT_L4; 
		BatteryBarCnt = BATT_BAR_3;
	}
	else if( Battery.Voltage > BattaryLevelTable[3])
	{
		if(BatteryBarCnt >= BATT_BAR_3)
		{
			ICON_BAT_L1_MEM |= ICON_BAT_L1;
			ICON_BAT_L2_MEM |= ICON_BAT_L2;
			ICON_BAT_L3_MEM |= ICON_BAT_L3;			
			ICON_BAT_L4_MEM &= ~ICON_BAT_L4; 
			BatteryBarCnt = BATT_BAR_3;
		}
		else
		{
			ICON_BAT_L1_MEM |= ICON_BAT_L1;
			ICON_BAT_L2_MEM |= ICON_BAT_L2;
			ICON_BAT_L3_MEM &= ~ICON_BAT_L3;
			ICON_BAT_L4_MEM &= ~ICON_BAT_L4; 
			BatteryBarCnt = BATT_BAR_2;
		}
	}
	else if( Battery.Voltage > BattaryLevelTable[4])
	{
		ICON_BAT_L1_MEM |= ICON_BAT_L1;
		ICON_BAT_L2_MEM |= ICON_BAT_L2;
		ICON_BAT_L3_MEM &= ~ICON_BAT_L3; 
		ICON_BAT_L4_MEM &= ~ICON_BAT_L4;
		BatteryBarCnt = BATT_BAR_2;
	}
	else if( Battery.Voltage > BattaryLevelTable[5])
	{
		if(BatteryBarCnt >= BATT_BAR_2)
		{
			ICON_BAT_L1_MEM |= ICON_BAT_L1;
			ICON_BAT_L2_MEM |= ICON_BAT_L2;
			ICON_BAT_L3_MEM &= ~ICON_BAT_L3; 
			ICON_BAT_L4_MEM &= ~ICON_BAT_L4;
			BatteryBarCnt = BATT_BAR_2;
		}
		else
		{
			ICON_BAT_L1_MEM |= ICON_BAT_L1;
			ICON_BAT_L2_MEM &= ~ICON_BAT_L2; 
			ICON_BAT_L3_MEM &= ~ICON_BAT_L3; 
			ICON_BAT_L4_MEM &= ~ICON_BAT_L4;
			BatteryBarCnt = BATT_BAR_1;
		}
	}
	else 	if( Battery.Voltage > BattaryLevelTable[6])
	{
		ICON_BAT_L1_MEM |= ICON_BAT_L1;
		ICON_BAT_L2_MEM &= ~ICON_BAT_L2; 
		ICON_BAT_L3_MEM &= ~ICON_BAT_L3; 
		ICON_BAT_L4_MEM &= ~ICON_BAT_L4;
		BatteryBarCnt = BATT_BAR_1;
	}
	else 	if( Battery.Voltage > BattaryLevelTable[7])
	{
		 if(BatteryBarCnt >= BATT_BAR_1)
		{
			 ICON_BAT_L1_MEM |= ICON_BAT_L1;
			 ICON_BAT_L2_MEM &= ~ICON_BAT_L2; 
			 ICON_BAT_L3_MEM &= ~ICON_BAT_L3; 
			 ICON_BAT_L4_MEM &= ~ICON_BAT_L4;
			 BatteryBarCnt = BATT_BAR_1;
		}
		else
		{
			ICON_BAT_L1_MEM &= ~ICON_BAT_L1;
			ICON_BAT_L2_MEM &= ~ICON_BAT_L2; 
			ICON_BAT_L3_MEM &= ~ICON_BAT_L3; 
			ICON_BAT_L4_MEM &= ~ICON_BAT_L4;
			BatteryBarCnt = BATT_BAR_0;
		}
	}
	else
	{
		ICON_BAT_L1_MEM &= ~ICON_BAT_L1;
		ICON_BAT_L2_MEM &= ~ICON_BAT_L2; 
		ICON_BAT_L3_MEM &= ~ICON_BAT_L3; 
		ICON_BAT_L4_MEM &= ~ICON_BAT_L4;
		BatteryBarCnt = BATT_BAR_0;
//		LowBatteryCheckRetryCnt++;
		if(!St1.bit.MainBatteryLow)
		{
			St1.bit.MainBatteryLow = 1;
			ComWaitSig.bit.Ready_EMC = 1;
		}
		SlowEvent.bit.BatteryBlink = 1;
	}
///////////////////레벨 표시 끝... 예외 처리 시작 ///////////////////////////////////////
	if( Battery.Voltage > BattaryLevelTable[7]) //Low 배터리 알람 해제......
	{
		//LowBatteryCheckRetryCnt = 0;
		St1.bit.MainBatteryLow = 0;
		SlowEvent.bit.BatteryBlink = 0;
		if(!ComBlockEventFlag.bit.Error_State)  // DS_DH Only
			ICON_S1TOS8_MEM &= ~ICON_WARNING; // DS_DH Only
	}
}

void BatteryRemovalDetectPorcess(void)
{
	Com.bit.BatteryRemovalInd = 0;
	if(!READ_BATT_TAMPER)
	{
		L2H_EDGE_SEL_BATT_TAMPER;
		Save_Config();
		ICON_S1TOS8_MEM |= ICON_WARNING; // DS_DH Only
				
		Cfun0_Cause = CFUN0_POWER_OFF;
		AT_case = _AT_CFUN0_NUM;
		Com1.bit.At_Tx_start = 1;

		ICON_BAT_L1_MEM &= ~ICON_BAT_L1;
		ICON_BAT_L2_MEM &= ~ICON_BAT_L2; 
		ICON_BAT_L3_MEM &= ~ICON_BAT_L3; 
		ICON_BAT_L4_MEM &= ~ICON_BAT_L4;
		BatteryBarCnt = BATT_BAR_0;
		SlowEvent.bit.BatteryBlink = 1;

		Com1.bit.BatteryRemovalState = 1;
		SwithOffGuardCnt = 0;
	}
	else
		PMMCTL0 = PMMPW | PMMSWBOR; 	// This triggers a Software BOR
}

void Battery_Monitor(void)
{
	switch(ADC_Status)
	{
		case ADC_INIT:
			Adc12_Measure_Init();
			//SET_LOW_BATT_1_LOAD
			SET_LOW_BATT_1_EN;
			ADC_Status = ADC_WAIT_STABLE;
			Battery.Counter = 0;
			if(!FastEvent.all)
			{
				TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
				TA0CCTL2 = CCIE;
			}
			FastEvent.bit.ADC_en = 1;
			ADCDoingCnt = MAX_ADC_MEASURE_TIME;
			break;
		case ADC_MEASURE_START:
			ADC_Status = ADC_WAIT_MEASURE_COMPLETE;
			ADC12CTL0 |= ADC12ENC | ADC12SC;		// Start sampling/conversion
			break;
		case ADC_MEASURE_COMPLETE:
			ADC_Status = ADC_NONE;
			CLR_LOW_BATT_1_EN;
			ADC12CTL0 &=~ADC12ENC;
			ADC12CTL0 &=~ADC12ON; 
			REFCTL0 = 0;
			//CLR_LOW_BATT_1_LOAD;

			// V = ADC_count * 1200 / 4095
			// = ADC_count * 1200 / 4095 ~ 12/41
			Battery._1mV = (Battery.Counter * 12 )/41;

			// V = ADC_count * 12 * 43 / 4095 = ADC_coun * 12 * 43 / 4095 = 516/4095 = 129/1024 ~ = 1/8
			Battery.Voltage = ((Battery.Counter + 56)>>3);  // We adjuested Y interecept referrenced to experiment result(56)
			Com.bit.BattaryUpdateStatus =1;
			break;
	}
}
void Adc12_Measure_Init(void)
{
	// By default, REFMSTR=1 => REFCTL is used to configure the internal reference
	while(REFCTL0 & REFGENBUSY);              // If ref generator busy, WAIT
	REFCTL0 |= REFVSEL_0 | REFON;             // Select internal ref = 1.2V

	BATT_ADC_SEL;                        // P9.6/A14/C14
	// Configure ADC12
	ADC12CTL0 = ADC12SHT0_2 | ADC12ON;      // Sampling time, S&H=16, ADC12 on
	ADC12CTL1 = ADC12SHP;                   // Use sampling timer
	ADC12CTL2 |= ADC12RES_2;                // 12-bit conversion results
	ADC12MCTL0 |= ADC12INCH_14 | ADC12VRSEL_1; // A14 ADC input select; Vref=1.2V
	ADC12IER0 |= ADC12IE0;                  // Enable ADC conv complete interrupt
}

#pragma vector = ADC12_VECTOR
__interrupt void ADC12_ISR(void)
{
	//SET_TEST3
	switch(__even_in_range(ADC12IV, ADC12IV_ADC12RDYIFG))
	{
		case ADC12IV_ADC12IFG0:             // Vector 12:  ADC12MEM0 Interrupt
			Battery.Counter = ADC12MEM0;            
			ADC_Status = ADC_MEASURE_COMPLETE; 
			ADC12IER0 = 0;  // disable interrupt
			break;
		default: break;
	}
}

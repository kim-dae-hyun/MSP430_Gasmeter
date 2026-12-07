#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Clock.h"

//#define LOCAL_LOW_FREQUENCY

void Clock_Init(void)
{
	// PJSEL0 |= BIT4 | BIT5; //lF Crystal  	//GPIO.C set already
	// XT1 Setup ACLK = LFXT = 32768Hz, MCLK = SMCLK = default DCO = 1MHz
	CSCTL0_H = CSKEY_H;                    // Unlock CS registers
	CSCTL1 = DCOFSEL_0;                       // Set DCO to 1MHz
//	CSCTL1 = DCOFSEL_6;                       // Set DCO to 8MHz
#ifdef LOCAL_LOW_FREQUENCY
	CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK; // Set ACLK = XT1; MCLK = DCO
	CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;     // Set all dividers
#else
	CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK; // Set ACLK = XT1; MCLK = DCO
	CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;     // Set all dividers

    CSCTL4 = VLOOFF|LFXTDRIVE0|LFXTDRIVE1|HFXTOFF|HFXTBYPASS;
//    CSCTL4 &= ~LFXTOFF;
    
    do
	{
		CSCTL5 &= ~LFXTOFFG;                    // Clear XT1 fault flag
		SFRIFG1 &= ~OFIFG;
	}while (SFRIFG1&OFIFG);                   // Test oscillator fault flag
	CSCTL6 = 0; //~(ACLKREQEN|SMCLKREQEN |MCLKREQEN|MODCLKREQEN);    
//    CSCTL6 &=~SMCLKREQEN;

#endif	

	CSCTL0_H = 0;                             // Lock CS registers    
}

void Clock_Setting_8Mhz(void)
{
	CSCTL0_H = CSKEY_H;                    // Unlock CS registers
	CSCTL1 = DCOFSEL_6;                       // Set DCO to 8MHz
	CSCTL0_H = 0;                             // Lock CS registers    
}

void Clock_Setting_4Mhz(void)
{
	CSCTL0_H = CSKEY_H;                    // Unlock CS registers
	CSCTL1 = DCOFSEL_3;                       // Set DCO to 4MHz
	CSCTL0_H = 0;                             // Lock CS registers    
}

void Clock_Setting_1Mhz(void)
{
	CSCTL0_H = CSKEY_H;                    // Unlock CS registers
	CSCTL1 = DCOFSEL_0;                       // Set DCO to 8MHz
	CSCTL0_H = 0;                             // Lock CS registers    
}


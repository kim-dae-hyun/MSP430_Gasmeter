#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "GPIO.h"
#include "ADC.h"
#include "Meter_Unit.h"
#include "Buzzer.h"
#include "Meter_function.h"
#include "Util.h"
#include "Lcd.h"
#include "Memory.h"
#include "Timer.h"
// Port 1 interrupt service routine

#pragma vector=PORT1_VECTOR
__interrupt void Port_1(void)
{
  //SET_TEST3
	switch(__even_in_range(P1IV,P1IV_P1IFG7))
	{
		case PRO_BUTTON_IFG:
#ifdef FEATURE_PRO_DIG_LONG_KEY	
			if(!FastEvent.all)
			{
				TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
				TA0CCTL2 = CCIE;
			}
	        FastEvent.bit.ProgKeyPressInd= 1;
			KeyPressedTimerCnt = 0;
#endif
			Key.bit.ProKeyPressConfirmed = 1;
			break;
			
		case DIG_BUTTON_IFG:
#ifdef FEATURE_PRO_DIG_LONG_KEY		
			if(!FastEvent.all)
			{
				TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
				TA0CCTL2 = CCIE;
			}
	        FastEvent.bit.DigKeyPressInd= 1;
			KeyPressedTimerCnt = 0;
#endif
			Key.bit.DigKeyPressConfirmed = 1;
			break;

		case INC_BUTTON_IFG:
			if(!FastEvent.all)
			{
				TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
				TA0CCTL2 = CCIE;
			}
	        FastEvent.bit.IncKeyPressInd= 1;
			KeyPressedTimerCnt = 0;
			Key.bit.IncKeyPressConfirmed = 1;
			break;
	
		case RETURN_IFG:
			if(DispState == NORMAL_DISP_S)
			{	
				if(!FastEvent.all)
				{
					TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
					TA0CCTL2 = CCIE;
				}
		        FastEvent.bit.ReturnButton = 1;
		        RetrunKeyPressCounter = 0;
	        }
			else if(DispState == FLOW_ACCUMULATED_LITER_DISP_S || DispState == SAVE_COM_PERIOD_DISP_S) //DS_DH
				Key.bit.DigiShiftKeyConfirmed = 1;
			break;
		default:
			break;
	}
	if(Key.all)
		__low_power_mode_off_on_exit();
}

// Port 2 interrupt service routine
#pragma vector=PORT2_VECTOR
__interrupt void Port_2(void)
{
	switch(__even_in_range(P2IV,P2IV_P2IFG7))
	{
		case BATT_TAMPER_IFG:
			Com.bit.BatteryRemovalInd = 1;
			__low_power_mode_off_on_exit();
			break;

		default:
			break;
	}
}    

#ifdef FEATURE_DPLC_SUPPORT
// Port 3 interrupt service routine
#pragma vector=PORT3_VECTOR
__interrupt void Port_3(void)
{
	switch(__even_in_range(P3IV,P3IV_P3IFG7))
	{
#if 0	
		case P_TEST_IFG:
			RetrunKeyPressCounter = 0;
			Com.bit.PTestButton = 1;
			break;
#endif
		case D_CHK_IFG:
			if(READ_D_CHK)
				H2L_EDGE_SEL_D_CHK;
			else
				L2H_EDGE_SEL_D_CHK;
			Com.bit.D_Check = 1;
			break;

		default:
			break;
	}
	__low_power_mode_off_on_exit();
}    
#endif		

#ifdef FEATURE_INJUSTICE_USE_CHECK
#pragma vector=PORT4_VECTOR
__interrupt void Port_4(void)
{
	switch(__even_in_range(P4IV,P4IV_P4IFG7))
	{
		case MAGNET_CHK_IFG:
			Com.bit.InJusticeInd = 1;
			if(READ_MAGNET_CHK) //High AI¸e..
				H2L_EDGE_SEL_MEGNET_CHK;
			else
				L2H_EDGE_SEL_MEGNET_CHK;
		default:
			break;
	}
	__low_power_mode_off_on_exit();
}
#endif	

void TI_pre_setting(void)
{
	// Disable the GPIO power-on default high-impedance mode to activate
	// previously configured port settings
	PM5CTL0 &= ~LOCKLPM5;
  ///1. PJSEL
	PJDIR = 0xFF;
	PJOUT = 0x00;
	PJREN = 0x00;
	PJSEL0 = 0x00;
	PJSEL1 = 0x00;

	P1DIR = 0xFF;
	P1OUT = 0x00;
	P1REN = 0x00;
	P1SEL0 = 0x00;
	P1SEL1 = 0x00;
	P1IES = 0x00;
	P1IE = 0x00;
	P1IFG = 0x00;

	P2DIR = 0xFF;
	P2OUT = 0x00;
	P2REN = 0x00;
	P2SEL0 = 0x00;
	P2SEL1 = 0x00;
	P2IES = 0x00;
	P2IE = 0x00;
	P2IFG = 0x00;

	P3DIR = 0xFF;
	P3OUT = 0x00;
	P3REN = 0x00;
	P3SEL0 = 0x00;
	P3SEL1 = 0x00;
	P3IES = 0x00;
	P3IE = 0x00;
	P3IFG = 0x00;


	P4DIR = 0xFF;
	P4OUT = 0x00;
	P4REN = 0x00;
	P4SEL0 = 0x00;
	P4SEL1 = 0x00;
	P4IES = 0x00;
	P4IE = 0x00;
	P4IFG = 0x00;

	P5DIR = 0xFF;
	P5OUT = 0x00;
	P5REN = 0x00;
	P5SEL0 = 0x00;
	P5SEL1 = 0x00;
	
	P6DIR = 0xFF;
	P6OUT = 0x00;
	P6REN = 0x00;
	P6SEL0 = 0x00;
	P6SEL1 = 0x00;

	P7DIR = 0xFF;
	P7OUT = 0x00;
	P7REN = 0x00;
	P7SEL0 = 0x00;
	P7SEL1 = 0x00;

	P8DIR = 0xFF;
	P8OUT = 0x00;
	P8REN = 0x00;
	P8SEL0 = 0x00;
	P8SEL1 = 0x00;

	P9DIR = 0xFF;
	P9OUT = 0x00;
	P9REN = 0x00;
	P9SEL0 = 0x00;
	P9SEL1 = 0x00;

	P10DIR = 0xFF;
	P10OUT = 0x00;
	P10REN = 0x00;
	P10SEL0 = 0x00;
	P10SEL1 = 0x00;

}

void GPIO_Setting(void)
{
	LFT_XTAL_SEL; //lF Crystal

	IN_DIR_BATT_TAMPER; // 16
	H2L_EDGE_SEL_BATT_TAMPER;
	FLAG_CLR_BATT_TAMPER;
	EINT_PORT_BATT_TAMPER;

	IN_DIR_RETURN;
	H2L_EDGE_SEL_RETURN;
	FLGA_CLR_RETURN;
	EINT_PORT_RETURN;   


#ifdef FEATURE_INJUSTICE_USE_CHECK
	IN_DIR_MAGNET_CHK;
	H2L_EDGE_SEL_MEGNET_CHK;
	FLAG_CLR_MEGNET_CHK;
	EINT_MEGNET_CHK;
#endif	

#ifdef FEATURE_SUPPORT_REED_SWITCH
	IN_DIR_PULSE_IN;
	PULSE_IN_TB0CCI2A_SEL;
	
	IN_DIR_PULSE2_IN;
	PULSE2_IN_TB0CCI4B_SEL;
#endif

#ifdef FEATURE_PRO_DIG_INC_KEY_SUPPORT		
	IN_DIR_INC_BUTTON;
	H2L_EDGE_SEL_INC_BUTTON;
	FLGA_CLR_INC_BUTTON;
	EINT_PORT_INC_BUTTON;

	IN_DIR_DIG_BUTTON;
	H2L_EDGE_SEL_DIG_BUTTON;
	FLGA_CLR_DIG_BUTTON;
	EINT_PORT_DIG_BUTTON; 

	IN_DIR_PRO_BUTTON;
	H2L_EDGE_SEL_PRO_BUTTON;
	FLGA_CLR_PRO_BUTTON;
	EINT_PORT_PRO_BUTTON; 
#endif

#ifdef FEATURE_DPLC_SUPPORT    
	IN_DIR_D_CHK;
	L2H_EDGE_SEL_D_CHK;
	FLAG_CLR_D_CHK;
	EINT_PORT_D_CHK;
#endif

#ifdef FEATURE_SUPPORT_LC_SENSOR  // LC 센서 연결 상태를 확인 후 ESI를 구동한다...
	SET_LC_SENSOR0;		// ESICH0은 High로 하고..
	IN_DIR_LC_SENSOR1;	// ESICH1은 입력으로 해서 HIgh로 인식 되면 LC가 연결된 것으로 간주한다..
#endif

#ifdef MULTI_FUNCTION_GAS_METER 
	IN_DIR_P_TEST;
	H2L_EDGE_SEL_P_TEST;
	FLAG_CLR_P_TEST;
	EINT_PORT_P_TEST;
	//  IN_DIR_INT0EARTH;
	//  IN_DIR_INT1EARTH;
	//  IN_DIR_CO2_SENSOR;
	//  IN_DIR_GAS_SENSOR;
	//  IN_DIR_INITIAL_SETTING;
	
#endif

}

void TI_After_setting(void)
{
	FRCTL0 = FRCTLPW;
	GCCTL0 = FRPWR; //clear FRLPMPWR while keeping FRPWR set
	FRCTL0_H = 0; //re-lock FRCTL
}


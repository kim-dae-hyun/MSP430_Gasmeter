#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Pressure_PS_06D.h"
#include "Timer.h"

#ifdef FEATURE_PRESSURE_SENSOR	

//      4	P1.6/UCB0SIMO/UCB0SDA/TA0.1/S1	        SDA_PRESSURE
//      5	P1.7/UCB0SOMI/UCB0SCL/TA0.2/S0	        SCL_PRESSURE  
 // Configure USCI_B0 for I2C mode


#pragma vector = USCI_B0_VECTOR
__interrupt void USCI_B0_ISR(void)
{
  switch(__even_in_range(UCB0IV, USCI_I2C_UCBIT9IFG))
  {
    case USCI_NONE:          break;         // Vector 0: No interrupts
    case USCI_I2C_UCALIFG:   break;         // Vector 2: ALIFG
    case USCI_I2C_UCNACKIFG:                // Vector 4: NACKIFG
		while (UCB0CTL1 & UCTXSTP); 			
		UCB0CTL1 |= UCTXSTT;                  // I2C start condition
		break;
    case USCI_I2C_UCSTTIFG:  break;         // Vector 6: STTIFG
    case USCI_I2C_UCSTPIFG:  break;         // Vector 8: STPIFG
    case USCI_I2C_UCRXIFG3:  break;         // Vector 10: RXIFG3
    case USCI_I2C_UCTXIFG3:  break;         // Vector 12: TXIFG3
    case USCI_I2C_UCRXIFG2:  break;         // Vector 14: RXIFG2
    case USCI_I2C_UCTXIFG2:  break;         // Vector 16: TXIFG2
    case USCI_I2C_UCRXIFG1:  break;         // Vector 18: RXIFG1
    case USCI_I2C_UCTXIFG1:  break;         // Vector 20: TXIFG1
    case USCI_I2C_UCRXIFG0:                 // Vector 22: RXIFG0
		Pressure.Mem[Pressure.Counter++] = UCB0RXBUF;  // Get RX data
		if(Pressure.Counter == 2)
		{
			Pressure_Status = PRESSURE_MEASURE_COMPLETE; 
			UCB0IE = 0;
			__low_power_mode_off_on_exit();
		}
		break;
	case USCI_I2C_UCTXIFG0:  break;         // Vector 24: TXIFG0
	case USCI_I2C_UCBCNTIFG: break;       // Vector 26: BCNTIFG
	case USCI_I2C_UCCLTOIFG: break;         // Vector 28: clock low timeout
	case USCI_I2C_UCBIT9IFG: break;         // Vector 30: 9th bit
	default: break;
  }
}


void Pressure_Monitor(void)
{
	uint32_t temp32;
	switch(Pressure_Status)
	{
		case PRESSURE_INIT:
			Pressure_Status = PRESSURE_WAIT_STABLE;
			SET_PRESSURE_EN;
			I2C_PRESSURE_GPIO_OUT_HIGH;
			if(!FastEvent.all)
			{
				TA0CCR2 = TA0R + SYS_CLOCK_GUARD;
				TA0CCTL2 = CCIE;
			}
			Pressure.Counter = 16;  //Td > 400ms 400ms /32 = 12.5 ~= 13   500ms/32 = 15.~ = 16
			FastEvent.bit.PressureSensorInitGuard = 1;
			PressureDoingCnt = 5;
			break;

		case PRESSURE_MEASURE_START:
			Pressure_Status = PRESSURE_WAIT_MEASURE_COMPLETE;
			I2C_PRESSURE_SEL;

			UCB0CTLW0 = UCSWRST;				 // I2C mode, Master mode, sync
			UCB0CTLW0 |= (UCMODE_3|UCMST|UCSSEL__ACLK |UCSYNC); 				// I2C mode, Master mode, sync
			UCB0CTLW1 |= UCASTP_2;										// Automatic stop generated
																								// after UCB0TBCNT is reached
			UCB0BRW = 0x0002; 											// baudrate = ACLK/8
			UCB0TBCNT = 0x0002; 											// TX 2 bytes of data
			UCB0I2CSA = 0x004C; 											// Slave address
			UCB0CTL1 &= ~UCSWRST;
			
			UCB0IFG = 0;
			UCB0IE = UCRXIE | UCNACKIE;
			while (UCB0CTL1 & UCTXSTP); 			
			UCB0CTL1 |=  UCTXSTT;
			break;

		case PRESSURE_MEASURE_COMPLETE:
			Pressure_Status = PRESSURE_NONE;
			CLR_PRESSURE_EN;				 // off LDO
			I2C_PRESSURE_GPIO_OUT_LOW;
			temp32 = Pressure.Mem[0];
			temp32 <<=8;
			temp32 |= Pressure.Mem[1]; 
			
			// Pressure (kPa) = Output Value x 0.002942 ~= Output Value x1471 /500
			temp32 *= 1471;
			Pressure.Counter = temp32 / 500;
			break;
	}
}

void UnderOverPressure(void)
{
#if 0
	if( Pressure.Value < 0xFFFF) 
	{
		Pressure.H_Counter = 0;
 		if(Pressure.L_Counter ++ > 10 )
		{
			Pressure.L_Counter = 200; 
			if(!ComBlockEventFlag.bit.Error_State)
			{
				ICON_LCD_MEM |= ICON_LEAK + ICON_M3;//“5” + 차단 + 압력
			}
			ComBlockEventFlag.bit.Error_State = 1;      // 외부 경고 상태 이다. 
			Buzzer_Meter_Alarm(); 
			if(( Valve.bit.Old_Status == VALVE_OPEN)||( Valve.bit.Current_Status != VALVE_MOVING))
				Close_Valve();
 		}      
	}
	else if( Pressure.Value > IncPressCutVal_hex )
	{
		Pressure.L_Counter = 0;
 		if(Pressure.H_Counter ++ > 10 )
		{
			Pressure.H_Counter = 200; 
			if(!ComBlockEventFlag.bit.Error_State)
			{
				DI1_MEM = ( DI1_MEM & ICON_S9 ) | CHAR1_4;
				S1TO8_MEM |= ICON_LEAK + ICON_ERR; //“4” + 차단 + 압력
			}
			ComBlockEventFlag.bit.Error_State = 1;      // 외부 경고 상태 이다.      
			Buzzer_Meter_Alarm(); 
			if(( Valve.bit.Old_Status == VALVE_OPEN)||( Valve.bit.Current_Status != VALVE_MOVING))
				Close_Valve();
 		}      
	}
#endif	
}
#endif


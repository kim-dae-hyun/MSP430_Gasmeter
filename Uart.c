#include "Cust_lgit_target.h"
#include <msp430.h>
#include "MSP_PIN_Con.h"
#include "Valiable.h"
#include "Uart.h"
#include "Util.h"
#include "Memory.h"

void Uart_Init(void)
{
	//	34	P3.4/UCA1SIMO/UCA1TXD/TB0.0/S21	        TX_DPLC	uart
	//	35	P3.5/UCA1SOMI/UCA1RXD/TB0.1/S20	        RX_DPLC	uart
	UART1_DEACTIVE;
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	DMACTL0 = DMA0TSEL__UCA0TXIFG|DMA1TSEL__UCA1TXIFG;
	DMA0CTL = DMADT_0|DMASRCINCR_3|DMADSTBYTE|DMASRCBYTE;
	DMA0DA = (void*)&UCA0TXBUF;

	DMA1CTL = DMADT_0|DMASRCINCR_3|DMADSTBYTE|DMASRCBYTE;
	DMA1DA = (void*)&UCA1TXBUF;
#endif
  
	//	40	P2.1/UCA0RXD/TB0.5/S15	RX_MODEM
	//	41	P2.0/UCA0TXD/TB0.6/S14	TX_MODEM
	// DPLC_GPIO_SEL
	UART0_MODEM_SEL;
	// Configure USCI_A0 for UART mode
	UCA0CTLW0 = (UCSWRST |UCSSEL__ACLK);
	UCA0BRW = 3;
	UCA0MCTLW = ACLK_9600_UCBRS;
	UCA0CTLW0 &= ~UCSWRST;                     // Initialize eUSCI
	UCA0IE |= UCRXIE;                         // Enable USCI_A0 RX interrupt  
	UCA0IFG = 0;

#ifndef FEATURE_DPLC_SUPPORT
	Uart1StatusCheck();
#endif

}

// --------------------- RF Modem InterFace UART------------------------------
#pragma vector=USCI_A0_VECTOR
__interrupt void USCI_A0_ISR(void)
{
	 uint8_t temp_uart;
	switch(__even_in_range(UCA0IV,USCI_UART_UCTXCPTIFG))
	{
		case USCI_UART_UCRXIFG:
			temp_uart = UCA0RXBUF;
#ifdef FEATURE_LONG_DATA_BUFFER_EXTEND_USING_TX_BUFFER
			if(AT_case == _AT_DEVICE_FOTA_DATA_RECEIVE || AT_case == _AT_RF_POWER)
			{
				T_data.Data.LongData.Buffer[LongData_RxLen++] = temp_uart;
				if(LongData_RxLen >= TX_DATA_RXBUFF_MAX)
					LongData_RxLen = 0;
			}
			else
#endif
			{	
				if(!Com1.bit.Uart0RxBufferIndex)
				{	
					Uart0_Rx0_Buffer[Uart0_RX0_Len++] = temp_uart;
					if(Uart0_RX0_Len >= UART0_RXBUFF_MAX)
						Uart0_RX0_Len = 0;
				}
				else
				{
					Uart0_Rx1_Buffer[Uart0_RX1_Len++] = temp_uart;
					if(Uart0_RX1_Len >= UART0_RXBUFF_MAX)
						Uart0_RX1_Len = 0;
				}
			}
			if((Com1.bit.Bypass2Modem ||Com1.bit.Uart1LogOn) && !Com1.bit.Uart1_Response && !Com1.bit.Uart1_Rx_ing)
			{
#ifdef FEATURE_DPLC_SUPPORT
				UCA1IE &= ~UCRXIE;		
				TA2CCR1 = TA2R + DPLC_TXRX_GUARD_4096CLK;	
				TA2CCTL1 = CCIE;
#endif
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
				if(Com2.bit.Uart1_Tx_ing)
				{
					Com2.bit.Uart1_Tx_ing = 0;
					DMA1CTL &= ~DMAEN;
				}
#endif
				UCA1TXBUF = temp_uart;
			}

			TA3CCR3 = TA3R + UART0_RX_COMPLETE_WAITING_4096CLK;	
			TA3CCTL3 = CCIE;
			break;
#ifdef FEATURE_UART_TX_INTERRUPT_SENDING
		case USCI_UART_UCTXIFG:   // tx 
			if(!*pUart0_TxData && !MLWDataLength)  //둘다 0 일 때만..
			{
				if( AT_case == _AT_NRB_NUM)
					Wait_OK_Response_Cnt = NRB_RETRY_WAITING_TIME; 
				else if(AT_case == _AT_NCCID_NUM || AT_case == _AT_NUM)
					Wait_OK_Response_Cnt = RETRY_WAITING_TIME_1SEC;
				else if(AT_case == _AT_CFUN0_NUM)
					Wait_OK_Response_Cnt = RETRY_WAITING_TIME_5SEC;
				else
					Wait_OK_Response_Cnt = RETRY_WAITING_TIME_3SEC;
				Com.bit.Wait_OK_Rsponse = 1;
				UCA0IE &= ~UCTXIE;  
			}   
			else
			{ 
				if( Uart0_Tx_Count > 0 )
				{
#ifdef FEATURE_UART0_LOG_SEND_ON_UART1
					if((Com1.bit.Bypass2Modem ||Com1.bit.Uart1LogOn) && !Com1.bit.Uart1_Response && !Com1.bit.Uart1_Rx_ing)
					{
#ifdef FEATURE_DPLC_SUPPORT
						UCA1IE &= ~UCRXIE;		
						TA2CCR1 = TA2R + DPLC_TXRX_GUARD_4096CLK;	
						TA2CCTL1 = CCIE;
#endif						
						UCA1TXBUF = *pUart0_TxData;
					}
#endif		
					UCA0TXBUF = *pUart0_TxData++;
					Uart0_Tx_Count --;
				}
				else
				{
					if(MLWDataLength > 2 ) ///r/n/
					{
						if(HexStringHigh)
						{
							temp_uart = (*pUart0_TxData&0xF0)>>4;
							temp_uart += ((temp_uart> 9) ? 0x37 : '0'); //'A'(0x41)-0x0A =0x37
							HexStringHigh =0;
						}
						else
						{  
							HexStringHigh = 1;    
							temp_uart = (*pUart0_TxData&0x0F);
							temp_uart += (temp_uart> 9) ? 0x37 : '0'; //'A'(0x41)-0x0A =0x37
							pUart0_TxData++;
							MLWDataLength--;
						}
					}
					else // \r\n 보내는 부분...
					{
						MLWDataLength--;
						temp_uart = *pUart0_TxData++;
					}
					UCA0TXBUF = temp_uart;
#ifdef FEATURE_UART0_LOG_SEND_ON_UART1
					if((Com1.bit.Bypass2Modem ||Com1.bit.Uart1LogOn) && !Com1.bit.Uart1_Response && !Com1.bit.Uart1_Rx_ing)
					{
#ifdef FEATURE_DPLC_SUPPORT
						UCA1IE &= ~UCRXIE;		
						TA2CCR1 = TA2R + DPLC_TXRX_GUARD_4096CLK;
						TA2CCTL1 = CCIE;
#endif						
						UCA1TXBUF = temp_uart;
					}
#endif		
				}       
			}
			break;     
#endif		
		default: break;
	}
}

#pragma vector=USCI_A1_VECTOR
__interrupt void USCI_A1_ISR(void)
{
	uint8_t temp_uart;
	switch(__even_in_range(UCA1IV,USCI_UART_UCTXCPTIFG))
	{
		case USCI_UART_UCRXIFG:
			temp_uart = UCA1RXBUF;
#ifdef FEATURE_FOTA_LOCAL_TEST
			if(AT_case == _AT_DEVICE_FOTA_DATA_RECEIVE || AT_case == _AT_RF_POWER)
			{
				T_data.Data.LongData.Buffer[LongData_RxLen++] = temp_uart;
				if(LongData_RxLen >= TX_DATA_RXBUFF_MAX)
					LongData_RxLen = 0;
			}
			else
#endif
			if(Com3.bit.Uart1BufExtend)
			{
				T_data.Data.LongData.Buffer[LongData_RxLen++] = temp_uart;
				if(LongData_RxLen >= TX_DATA_RXBUFF_MAX)
					LongData_RxLen = 0;
			}
			else
			{
				Uart1_Rx_Buffer[Uart1_RX_Len++] = temp_uart;
				if(Uart1_RX_Len >= UART1_RXBUFF_MAX)
					Uart1_RX_Len = 0;
			}
			TA3CCR4 = TA3R + UART1_RX_COMPLETE_WAITING_4096CLK;	
			TA3CCTL4 = CCIE;
			if(Com1.bit.Bypass2Modem)
				UCA0TXBUF= temp_uart;
			else
				Com1.bit.Uart1_Rx_ing = 1;
			break;
#ifdef FEATURE_UART_TX_INTERRUPT_SENDING	
		case USCI_UART_UCTXIFG:
			if( Uart1_TxDataCount > 0 )
			{
				Uart1_TxDataCount--;
				UCA1TXBUF = *pUart1_TxData++;;
			}
			else if(Uart1_TxDataAddCount)
			{
				pUart1_TxData = pUart1_TxDataAdd;
				Uart1_TxDataCount =Uart1_TxDataAddCount - 1;
				Uart1_TxDataAddCount =0;
				UCA1TXBUF = *pUart1_TxData++;;
			}
			else
			{
				UCA1IE &= ~UCTXIE;  
#ifdef FEATURE_DPLC_SUPPORT
				TA2CCR1 = TA2R + DPLC_TXRX_GUARD_4096CLK;	
				TA2CCTL1 = CCIE;
#else
				Com1.bit.Uart1_Response = 0;
				UartComLock.bit.Uart1_Com_Lock = 0;  
#endif						
			}
			break;
#endif
		default: break;
	}
}

#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
#pragma vector=DMA_VECTOR
__interrupt void DMA_ISR (void)
{
	switch(__even_in_range(DMAIV,DMAIV_DMA2IFG))
	{
		case  DMAIV_DMA0IFG:
			if( AT_case == _AT_NRB_NUM || AT_case == _AT_CFUN0_NUM )
				Wait_OK_Response_Cnt = NRB_RETRY_WAITING_TIME; 
			else if(AT_case == _AT_NCCID_NUM || AT_case == _AT_NUM)
				Wait_OK_Response_Cnt = RETRY_WAITING_TIME_1SEC;
			else
				Wait_OK_Response_Cnt = RETRY_WAITING_TIME_3SEC;
			Com.bit.Wait_OK_Rsponse = 1;
			break; 
		case  DMAIV_DMA1IFG:
			if(Uart1_TxDataAddCount)
			{
				DMA1SA = (void*)(pUart1_TxDataAdd);
				DMA1SZ = Uart1_TxDataAddCount; 		// count of bytes to transfer
				DMA1CTL |= (DMAEN|DMAIE); 					// enable DMAC
				Uart1_TxDataAddCount = 0;
			}
			else
			{	
				TA2CCR1 = TA2R + DMA_COMPLETE_GUARD_4096CLK;	
				TA2CCTL1 = CCIE;
			}
			break;
		default: break;
	}
}
#endif


void Uart1_Active_On(void)
{
	UART1_ACTIVE;
	UCA1CTLW0 = (UCSWRST |UCSSEL__ACLK);
#ifdef FEATURE_UART1_SPEED_4800_BPS
	UCA1BRW = ACLK_4800_BRW;
	UCA1MCTLW = ACLK_4800_UCBRS;
#else
	UCA1BRW = ACLK_9600_BRW;
	UCA1MCTLW = ACLK_9600_UCBRS;
#endif
 
	UCA1CTLW0 &= ~UCSWRST;
	UCA1IFG = 0;
	UCA1IE |= UCRXIE;
}


#ifdef FEATURE_DPLC_SUPPORT
void DPLC_Check_Process(void)
{
	Com.bit.D_Check = 0;
	if(READ_D_CHK) 
	{
		Com3.bit.Uart1_On = 1;
		Uart1_Active_On();
		UpdateDisplay();
	}  
	else
	{
		UART1_DEACTIVE;
		UCA1IFG = 0;
		UCA1IE = 0;
		Com3.bit.Uart1_On = 0;
		Com1.bit.Uart1_Response = 0;
		UartComLock.bit.Uart1_Com_Lock = 0;
		UpdateDisplay();
	}
}
#else
void Uart1StatusCheck(void)
{
	//	34	P3.4/UCA1SIMO/UCA1TXD/TB0.0/S21	        TX_DPLC	uart
	//	35	P3.5/UCA1SOMI/UCA1RXD/TB0.1/S20	        RX_DPLC	uart 
	static uint8_t  Uart1ChangeStatusCnt = 0;

	if(Com3.bit.Uart1_On)
	{
		if(!READ_RX_DPLC)	// L
		{
			Uart1ChangeStatusCnt++;
			if(Uart1ChangeStatusCnt >= 3)
			{
				Uart1ChangeStatusCnt = 0;
				UART1_DEACTIVE;
				UCA1IFG = 0;
				UCA1IE = 0;
				Com3.bit.Uart1_On = 0;
				Com1.bit.Uart1_Response = 0;
				UartComLock.bit.Uart1_Com_Lock = 0;
				if(!ComBlockEventFlag.bit.FTM_mode_flag)				
					UpdateDisplay();
			}
		}
		else if(Uart1ChangeStatusCnt)
			Uart1ChangeStatusCnt = 0;
	}
	else
	{
		if(READ_RX_DPLC)	// H 
		{
			Uart1ChangeStatusCnt++;
			if(Uart1ChangeStatusCnt >= 2)
			{
				Uart1ChangeStatusCnt = 0;
				Com3.bit.Uart1_On = 1;
				Uart1_Active_On();
				if(!ComBlockEventFlag.bit.FTM_mode_flag)
					UpdateDisplay();
			}
		}
		else if(Uart1ChangeStatusCnt)
			Uart1ChangeStatusCnt = 0;
	}	
}
#endif

void SendStringToUart0(const char* st)
{
	uint16_t len;
	len = my_strlen(st);
	SendNStringToUart0(st, len, 0);
}

void SendNStringToUart0(const char *pAtData, uint16_t at_data_len, uint16_t mlw_data_len)
{
	uint16_t len;
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	DMA0SA = (void*)(pAtData+1);
	DMA0SZ = at_data_len-1;                 // count of bytes to transfer
	DMA0CTL |= (DMAEN|DMAIE);           // enable DMAC

	UCA0IFG = 0;
	UCA0TXBUF = pAtData[0];           // transmit first byte of packet

#ifdef FEATURE_UART0_LOG_SEND_ON_UART1
	if(Com1.bit.Uart1LogOn && !Com1.bit.Uart1_Response)
	{
		DMA1SA = (void*)(pAtData+1);
		DMA1SZ = at_data_len-1;                 // count of bytes to transfer
		DMA1CTL |= DMAEN;           // enable DMAC

#ifdef FEATURE_DPLC_SUPPORT
		UCA1IE &= ~UCRXIE;
#endif
		UCA1IFG = 0;
		UCA1TXBUF = pAtData[0];           // transmit first byte of packet
	}
#endif	

#ifdef FEATURE_LOG_SAVE
	if(!mlw_data_len)
	{	
		len = ( at_data_len > LOG_DATA_UNIT_LEN + 2) ? LOG_DATA_UNIT_LEN : at_data_len -2;  //\r\n 는 저장할 필요가 없음..
		Log_Save((uint8_t*)pAtData, len, UPLINK); 
	}
#endif

#else //FEATURE_UART_TX_VIA_DMA_SUPPORT
	pUart0_TxData = (uint8_t *)pAtData;
	Uart0_Tx_Count = at_data_len -1;
	MLWDataLength = mlw_data_len;
	if(mlw_data_len)
		HexStringHigh =1;
#ifdef FEATURE_LOG_SAVE
	else
	{
		len = ( at_data_len > LOG_DATA_UNIT_LEN + 2) ? LOG_DATA_UNIT_LEN : at_data_len -2;  //\r\n 는 저장할 필요가 없음..
		Log_Save(pUart0_TxData, len, UPLINK); 
	}
#endif
#ifdef FEATURE_UART0_LOG_SEND_ON_UART1
	if(Com1.bit.Uart1LogOn && !Com1.bit.Uart1_Response)
	{
#ifdef FEATURE_DPLC_SUPPORT
		UCA1IE &= ~UCRXIE;
#endif
		UCA1TXBUF = *pUart0_TxData;
	}
#endif		

	UCA0TXBUF = *pUart0_TxData++;
	UCA0IE |= UCTXIE;  
#endif	
}


void SendStringToUart1(const char* st)
{
	uint16_t len;
	len = my_strlen(st);
	SendNStringToUart1(st, len);
}

void SendNStringToUart1(const char* st, uint16_t len)
{
	uint8_t loopcnt = 30;
	if(!Com3.bit.Uart1_On)
		return;

#ifdef FEATURE_DPLC_SUPPORT
	if(Com1.bit.Uart1_Rx_ing)
		return;
#endif	
#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
	if(Com2.bit.Uart1_Tx_ing)
	{
		while(Uart1_TxDataAddCount)
		{	
			__delay_cycles(3000);
			if(--loopcnt == 0)
				break;
		}
		pUart1_TxDataAdd = (uint8_t*)st;
		Uart1_TxDataAddCount = len;
		return;
	}
	Com2.bit.Uart1_Tx_ing = 1;
#ifdef FEATURE_DPLC_SUPPORT
	UCA1IE &= ~UCRXIE;
#endif	

	DMA1SA = (void*)(st+1);
	DMA1SZ = len-1;                 // count of bytes to transfer
	DMA1CTL |= (DMAEN|DMAIE);           // enable DMAC

	UCA1IFG = 0;
	UCA1TXBUF = st[0];           // transmit first byte of packet
	UartComLock.bit.Uart1_Com_Lock = 1;
	
#else //FEATURE_UART_TX_VIA_DMA_SUPPORT
	while(Uart1_TxDataCount && Uart1_TxDataAddCount)
	{
		__delay_cycles(3000);
		if(--loopcnt == 0)
			break;
	}
	if(Uart1_TxDataCount == 0)
	{	
		pUart1_TxData = (uint8_t*)st;
		Uart1_TxDataCount = len - 1; 

		UCA1IFG = 0;
#ifdef FEATURE_DPLC_SUPPORT
		UCA1IE = UCTXIE;
#else
		UCA1IE |= UCTXIE;
#endif	
		UCA1TXBUF = *pUart1_TxData++;
		UartComLock.bit.Uart1_Com_Lock = 1;
	}
	else
	{
		pUart1_TxDataAdd = (uint8_t*)st;
		Uart1_TxDataAddCount = len;
	}
#endif
}


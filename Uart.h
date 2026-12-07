#ifndef __UART__H
#define __UART__H

#include "Cust_lgit_target.h"




#define ACLK_9600_BRW			3
#define ACLK_9600_UCBRS		0x4A00

#define ACLK_4800_BRW			6
#define ACLK_4800_UCBRS		0xEE00

#if ((defined FEATURE_DPLC_SUPPORT) || (defined FEATURE_UART1_SPEED_4800_BPS))
#define DPLC_TXRX_GUARD_4096CLK		20		// GapTime(ms) *4096 / 1000  ; 5(ms)*4096/1000 = 20.48(cnt)
#else
#define DPLC_TXRX_GUARD_4096CLK		12		// GapTime(ms) *4096 / 1000  ; 3(ms)*4096/1000 = 12.28(cnt)
#endif

#define UART1_RX_COMPLETE_WAITING_4096CLK		DPLC_TXRX_GUARD_4096CLK
#define UART0_RX_COMPLETE_WAITING_4096CLK		12		// GapTime(ms) *4096 / 1000  ; 3(ms)*4096/1000 = 8.192(cnt)

#define DMA_COMPLETE_GUARD_4096CLK		DPLC_TXRX_GUARD_4096CLK		// GapTime(ms) *4096 / 1000  ; 5(ms)*4096/1000 = 20.48(cnt)

void Uart_Init(void);

void Uart1_Active_On(void);
#ifdef FEATURE_DPLC_SUPPORT
void DPLC_Check_Process(void);
#else
void Uart1StatusCheck(void);
#endif

void SendStringToUart0(const char* st);
void SendNStringToUart0(const char *pAtData, uint16_t at_data_len, uint16_t mlw_data_len);
void SendStringToUart1(const char* st);
void SendNStringToUart1(const char* st, uint16_t len);
#endif

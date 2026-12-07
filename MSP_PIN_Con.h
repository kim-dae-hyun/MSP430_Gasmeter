#ifndef _MSP_PIN_CON_H__
#define _MSP_PIN_CON_H__

#include "Cust_lgit_target.h"

/*

	MSP430FR6977IPNR	Rev2	                비고
PIN NO	PIN NAME	                Net name	
1	P4.3/UCA0RXD	                INT0EARTH	용도 설명 필요
2	P1.4/UCB0CLK/UCA0STE/TA1.0/S3	SEGMENT2	
3	P1.5/UCB0STE/UCA0CLK/TA0.0/S2	SEGMENT1	
4	P1.6/UCB0SIMO/UCB0SDA/TA0.1/S1	SDA_PRESSURE	PART No. Data sheet
5	P1.7/UCB0SOMI/UCB0SCL/TA0.2/S0	SCL_PRESSURE	PART No. Data sheet
6	R33/LCDCAP	                    lCD_LEVEL_OUT	
7	P6.0/R23	                    LCD_LEVEL2	
8	P6.1/R13/LCDREF	                LCD_LEVEL3	
9	P6.2/COUT/R03	                LCD_LEVEL4	
10	P6.3/COM0	                    COM0	
11	P6.4/TB0.0/COM1/S36	            COM1	
12	P6.5/TB0.1/COM2/S35	            COM2	
13	P6.6/TB0.2/COM3/S34	            COM3	
14	P2.4/TB0.3/COM4/S33	            SEGMENT3	
15	P2.5/TB0.4/COM5/S32	            SEGMENT0	
16	P2.6/TB0.5/COM6/S31	            BATT_TAMPER	용도 설명 필요
17	P2.7/TB0.6/COM7/S30	            INT1EARTH	PART No. Data sheet
18	P3.0/UCB1CLK/S29	            P_TEST	        용도 설명 필요
19	P3.1/UCB1SIMO/UCB1SDA/S28	    SDA_EARTH	PART No. Data sheet
20	P3.2/UCB1SOMI/UCB1SCL/S27	    SCL_EARTH	PART No. Data sheet
21	DVSS1	                        GND	
22	DVCC1	                        VCC_3V	
23	MAGNET_CHK/SBWTCK	            SBWTCK	
24	RST/NMI/SBWTDIO	                SBWTDIO	
25	PJ.0/TDO/TB0OUTH/SMCLK/SRSCG1	BUZZER	        최적 주파수 대역 필요.
26	PJ.1/TDI/TCLK/MCLK/SRSCG0	      TP7 
27	PJ.2/TMS/ACLK/SROSCOFF	        TP8
28	PJ.3/TCK/COUT/SRCPUOFF	        TP9
29	P6.7/TA0CLK/S26	                SEGMENT10	
30	P7.5/TA0.2/S25	                SEGMENT16	
31	P7.6/TA0.1/S24	                SEGMENT15	
32	P7.7/TA1.2/TB0OUTH/S23	        LED	        용도 설명 필요 
33	P3.3/TA1.1/TB0CLK/S22	        D_CHK	        용도 설명 필요
34	P3.4/UCA1SIMO/UCA1TXD/TB0.0/S21	TX_DPLC	        프로토콜 필요
35	P3.5/UCA1SOMI/UCA1RXD/TB0.1/S20	RX_DPLC	        프로토콜 필요
36	P3.6/UCA1CLK/TB0.2/S19	        PULSE_IN	1 Pules 250cc
37	P3.7/UCA1STE/TB0.3/S18	        CO2_SENSOR	
38	P2.3/UCA0STE/TB0OUTH/S17	GAS_SENSOR	
39	P2.2/UCA0CLK/TB0.4/RTCCLK/S16	SV_OUT	        용도 설명 필요
40	P2.1/UCA0RXD/TB0.5/S15	        RX_MCU	프로토콜 수정 필요( Battery 응답 부분)
41	P2.0/UCA0TXD/TB0.6/S14	        TX_MCU	프로토콜 수정 필요( Battery 응답 부분)
42	P7.0/TA0CLK/S13	                SEGMENT14	
43	P7.1/TA0.0/S12	                SEGMENT13	
44	P7.2/TA0.1/ICON_ANT	                SEGMENT12	
45	P7.3/TA0.2/ICON_RAD	                SEGMENT11	
46	DVSS2	                        GND	
47	DVCC2	                        VCC_3V	
48	P1.3/TA1.2/A3/C3	            RETURN	
49	P1.2/TA1.1/TA0CLK/COUT/A2/C2	INC_BUTTON	
50	P1.1/TA0.2/TA1CLK/COUT/A1/	    DIG_BUTTON	
51	P1.0/TA0.1/DMAE0/RTCCLK/	    PRO_BUTTON	
52	P9.0/A8/C8	                    CW	        Valve 종단 판단 기준 필요
53	P9.1/A9/C9	                    CCW	        Valve 종단 판단 기준 필요
54	P9.2/A10/C10	                DRV_OUT	
55	P9.3/A11/C11	                NC	        MAGNET_CHK PIN 처리 요청
56	P9.4/A12/C12	                INITIAL_SETTING	용도 설명 필요
57	P9.5/A13/C13	                PULSE_OUT	1 Pules Unit 필요
58	P9.6/A14/C14	                LOW_BATT_1_ADC	Low V 판단 전압 필요
59	P9.7/A15/C15	                LOW_BATT_1_EN	 Low Battery 검출 주기 필요.
60	DVCC4	                        VCC_3V	
61	DVSS4	                        GND	
62	NC	NC	
63	NC	NC	
64	AVCC1	                        AVCC1	
65	AVSS3	                        GND	
66	PJ.7/HFXOUT	                    MODEM_RESET	용도 설명 필요
67	PJ.6/HFXIN	                    LOW_BATT_1_LOAD	Low Battery 검출 주기 필요.
68	AVSS1	GND	
69	PJ.4/LFXIN	                    32.768	
70	PJ.5/LFXOUT	                    32.768	
71	AVSS2	                        GND	
72	P4.4/UCB1STE/TA1CLK/S9	        SEGMENT9	
73	P4.5/UCB1CLK/TA1.0/S8	        SEGMENT8	
74	P4.6/UCB1SIMO/UCB1SDA/TA1.1/S7	SEGMENT7	
75	P4.7/UCB1SOMI/UCB1SCL/TA1.2/S6	SEGMENT6	
76	P4.0/UCB1SIMO/UCB1SDA/MCLK/S5	SEGMENT5	
77	P4.1/UCB1SOMI/UCB1SCL/ACLK/S4	SEGMENT4	
78	DVSS3	                        GND	
79	DVCC3	                        VCC_3V	
80	P4.2/UCA0TXD	                MAGNET_CHK	용도 설명 필요

*/
//      1	P4.3/UCA0RXD	                        INT0EARTH
#define INT0EARTH                       BIT3 
#define OUT_DIR_INT0EARTH               P4DIR |=INT0EARTH
#define IN_DIR_INT0EARTH                P4DIR &=~INT0EARTH
#define SET_INT0EARTH                   P4OUT |=INT0EARTH
#define CLR_INT0EARTH                   P4OUT &=~INT0EARTH
#define XOR_INT0EARTH                   P4OUT ^=INT0EARTH
#define READ_INT0EARTH                  (P4IN & INT0EARTH)

//      2	P1.4/UCB0CLK/UCA0STE/TA1.0/S3	        SEGMENT2
#define SEL_SEGMENT2                    LCDCPCTL0 |= LCDS3

//      3	P1.5/UCB0STE/UCA0CLK/TA0.0/S2	        SEGMENT1
#define SEL_SEGMENT1                    LCDCPCTL0 |= LCDS2

//      4	P1.6/UCB0SIMO/UCB0SDA/TA0.1/S1	        SDA_PRESSURE
//      5	P1.7/UCB0SOMI/UCB0SCL/TA0.2/S0	        SCL_PRESSURE
#define SDA_PRESSURE    BIT6 //  
#define SCL_PRESSURE    BIT7 // 
#define I2C_PRESSURE_SEL     P1SEL0 |= (SDA_PRESSURE|SCL_PRESSURE)
#define I2C_PRESSURE_GPIO_OUT_LOW  P1SEL0 &= ~(SCL_PRESSURE|SDA_PRESSURE); P1DIR |=(SCL_PRESSURE|SDA_PRESSURE); P1OUT &= ~(SCL_PRESSURE|SDA_PRESSURE)
#define I2C_PRESSURE_GPIO_OUT_HIGH P1SEL0 &= ~(SCL_PRESSURE|SDA_PRESSURE); P1DIR |=(SCL_PRESSURE|SDA_PRESSURE); P1OUT |= (SCL_PRESSURE|SDA_PRESSURE)


//      6	R33/LCDCAP	                        LCD_LEVEL_OUT	resis


//      7	P6.0/R23	                        LCD_LEVEL2	resis
#define R23_PIN         BIT0 // 6.0 - 7   P6SEL1 |= R23_PIN P6SEL0 |= R23_PIN
//      8	P6.1/R13/LCDREF	                        LCD_LEVEL3	resis
#define R13_PIN         BIT1 // 6.1 - 8   P6SEL1 |= R13_PIN P6SEL0 |= R13_PIN
//      9	P6.2/COUT/R03	                        LCD_LEVEL4	resis
#define R03_PIN         BIT2 // 6.2 - 9   P6SEL1 |= R03_PIN P6SEL0 |= R03_PIN
#define LCD_RX3_PIN_SEL   P6SEL1 |= (R03_PIN|R13_PIN|R23_PIN); P6SEL0 |=(R03_PIN|R13_PIN|R23_PIN)

//      10	P6.3/COM0	                        COM0	
#define COM0_PIN        BIT3 // 6.3 - 10  P6SEL1 &=~COM0_PIN P6SEL0 |= COM0_PIN OR 
//      11	P6.4/TB0.0/COM1/S36                     COM1	
#define COM1_PIN        BIT4 // 6.4 - 11  P6SEL1 &=~COM1_PIN P6SEL0 |= COM1_PIN
//      12	P6.5/TB0.1/COM2/S35             	COM2	
#define COM2_PIN        BIT5 // 6.5 - 12  P6SEL1 &=~COM2_PIN P6SEL0 |= COM2_PIN
//      13	P6.6/TB0.2/COM3/S34             	COM3	
#define COM3_PIN        BIT6 // 6.6 - 13  P6SEL1 &=~COM3_PIN P6SEL0 |= COM3_PIN
#define LCD_COMx_PIN_SEL  P6SEL1 |= (COM0_PIN |COM1_PIN |COM2_PIN | COM3_PIN); P6SEL0 |= (COM0_PIN |COM1_PIN |COM2_PIN | COM3_PIN)
                             
//      14	P2.4/TB0.3/COM4/S33             	SEGMENT3
#define SEL_SEGMENT3                    LCDCPCTL2 |= LCDS33 
                             
//      15	P2.5/TB0.4/COM5/S32             	SEGMENT0	seg
#define SEL_SEGMENT0                    LCDCPCTL2 |= LCDS32 
                             
//	16	P2.6/TB0.5/COM6/S31	                BATT_TAMPER
#define BATT_TAMPER                     BIT6 
#define OUT_DIR_BATT_TAMPER             P2DIR |=BATT_TAMPER
#define IN_DIR_BATT_TAMPER              P2DIR &=~BATT_TAMPER
#define SET_BATT_TAMPER                 P2OUT |=BATT_TAMPER
#define CLR_BATT_TAMPER                 P2OUT &=~BATT_TAMPER
#define XOR_BATT_TAMPER                 P2OUT ^=BATT_TAMPER
#define READ_BATT_TAMPER                (P2IN & BATT_TAMPER)
#define IS_BATT_TAMPER_IFG				(P2IFG & BATT_TAMPER)
#define BATT_TAMPER_IFG					P2IV_P2IFG6
#define H2L_EDGE_SEL_BATT_TAMPER        P2IES |= BATT_TAMPER                              // P1.1 Hi/Lo edge
#define L2H_EDGE_SEL_BATT_TAMPER        P2IES &=~ BATT_TAMPER                             // P1.1 Lo/Hi edge                          
#define EINT_PORT_BATT_TAMPER           P2IE |= BATT_TAMPER                              // P1.1 EINT_EN
#define DINT_PORT_BATT_TAMPER           P2IE &= ~BATT_TAMPER                              // P1.1 EINT_EN

#define FLAG_CLR_BATT_TAMPER            P2IFG &=~ BATT_TAMPER                              

//	17	P2.7/TB0.6/COM7/S30	                INT1EARTH
#define INT1EARTH                       BIT7 
#define OUT_DIR_INT1EARTH               P2DIR |=INT1EARTH
#define IN_DIR_INT1EARTH                P2DIR &=~INT1EARTH
#define SET_INT1EARTH                   P2OUT |=INT1EARTH
#define CLR_INT1EARTH                   P2OUT &=~INT1EARTH
#define XOR_INT1EARTH                   P2OUT ^=INT1EARTH
#define READ_INT1EARTH                  (P2IN & INT1EARTH)

#ifdef FEATURE_PWM_BUZZER_SUPPORT
#define PWM_BUZZER				BIT7 
#define PWM_BUZZER_OUT	P2DIR |= PWM_BUZZER
#define SET_BUZZER				P2OUT |= PWM_BUZZER
#define CLR_BUZZER				P2OUT &= PWM_BUZZER
#define BUZZER_RING_START 		P2SEL1 &= ~PWM_BUZZER; P2SEL0 |= PWM_BUZZER
#define BUZZER_RING_STOP 		  P2SEL1 &= ~PWM_BUZZER; P2SEL0 &= ~PWM_BUZZER; CLR_BUZZER
#endif

//	18	P3.0/UCB1CLK/S29	                P_TEST
#define P_TEST                          BIT0
#define OUT_DIR_P_TEST                  P3DIR |=P_TEST
#define IN_DIR_P_TEST                   P3DIR &=~P_TEST
#define SET_P_TEST                      P3OUT |=P_TEST
#define CLR_P_TEST                      P3OUT &=~P_TEST
#define XOR_P_TEST                      P3OUT ^=P_TEST
#define READ_P_TEST                     (P3IN & P_TEST)
#define IS_P_TEST_IFG					(P3IFG & P_TEST)
#define P_TEST_IFG						P3IV_P3IFG0
#define H2L_EDGE_SEL_P_TEST             P3IES |= P_TEST                              // P1.1 Hi/Lo edge
#define L2H_EDGE_SEL_P_TEST             P3IES &=~ P_TEST                             // P1.1 Lo/Hi edge                          
#define EINT_PORT_P_TEST                P3IE |= P_TEST                              // P1.1 EINT_EN
#define FLAG_CLR_P_TEST                 P3IFG &=~ P_TEST 
                             
//	19	P3.1/UCB1SIMO/UCB1SDA/S28	        SDA_EARTH
//	20	P3.2/UCB1SOMI/UCB1SCL/S27	        SCL_EARTH
#define SDA_EARTH    BIT1 //  
#define SCL_EARTH    BIT2 // 
#define I2C_SCL_EARTH_SEL     P3SEL1 &=~SDA_EARTH; P3SEL0 |= SDA_EARTH;\
                              P3SEL1 &=~SCL_EARTH; P3SEL0 |= SCL_EARTH
//	21	DVSS1	                                GND
//	22	DVCC1	                                VCC_3V
//	23	MAGNET_CHK/SBWTCK	                SBWTCK
//	24	RST/NMI/SBWTDIO	                        SBWTDIO
                              
//	25	PJ.0/TDO/TB0OUTH/SMCLK/SRSCG1	        BUZZER
#ifndef FEATURE_PWM_BUZZER_SUPPORT
#define BUZZER                          BIT0 
#define OUT_DIR_BUZZER                  PJDIR |=BUZZER
#define IN_DIR_BUZZER                   PJDIR &=~BUZZER
#define SET_BUZZER                      PJOUT |=BUZZER
#define CLR_BUZZER                      PJOUT &=~BUZZER
#define XOR_BUZZER                      PJOUT ^=BUZZER
#define READ_BUZZER                     (PJIN & BUZZER) 

#define BUZZER_RING_START				TA1CCR0 = TA1R + BUZZER_PHASE_DELAY_CNT; 	TA1CCTL0 = CCIE
#define BUZZER_RING_STOP				TA1CCTL0 = 0; CLR_BUZZER
#endif

//	26	PJ.1/TDI/TCLK/MCLK/SRSCG0			DRV_OUT
#define DRV_OUT                         BIT1 
#define OUT_DIR_DRV_OUT                 PJDIR |=DRV_OUT
#define IN_DIR_DRV_OUT                  PJDIR &=~DRV_OUT
#define SET_DRV_OUT                     PJOUT |=DRV_OUT
#define CLR_DRV_OUT                     PJOUT &=~DRV_OUT
#define XOR_DRV_OUT                     PJOUT ^=DRV_OUT
#define READ_DRV_OUT                    (PJIN & DRV_OUT) 


//	27	PJ.2/TMS/ACLK/SROSCOFF   CCW
#define CCW                             BIT2 
#define OUT_DIR_CCW                     PJDIR |=CCW
#define IN_DIR_CCW                      PJDIR &=~CCW
#define SET_CCW                         PJOUT |=CCW
#define CLR_CCW                         PJOUT &=~CCW
#define XOR_CCW                         PJOUT ^=CCW
#define READ_CCW                        (PJIN & CCW)

//	28	PJ.3/TCK/COUT/SRCPUOFF CW
#define CW                              BIT3 
#define OUT_DIR_CW                  PJDIR |=CW
#define IN_DIR_CW                     PJDIR &=~CW
#define SET_CW                          PJOUT |=CW
#define CLR_CW                          PJOUT &=~CW
#define XOR_CW                          PJOUT ^=CW
#define READ_CW                         (PJIN & CW)    

//Table 1. DRV8837 Device Logic
//nSLEEP IN1 IN2 FUNCTION (DC MOTOR)
// 0          X    X        Coast
// 1          0    0        Coast
// 1          0    1        Reverse
// 1          1    0        Forward
// 1          1    1        Brake
#define MOTOR_COAST				CLR_CW; CLR_CCW
#define MOTOR_BREAK				SET_CW; SET_CCW
#define MOTOR_FORWARD		SET_CW; CLR_CCW
#define MOTOR_REVERSE			CLR_CW; SET_CCW

//	29	P6.7/TA0CLK/S26	SEGMENT10
#define SEL_SEGMENT10                    LCDCPCTL1 |= LCDS26   //  0316                            
//	30	P7.5/TA0.2/S25	SEGMENT16
#define SEL_SEGMENT16                    LCDCPCTL1 |= LCDS25    //  0316                           
//	31	P7.6/TA0.1/S24	SEGMENT15
#define SEL_SEGMENT15                    LCDCPCTL1 |= LCDS24    //  0316
                              
//	32	P7.7/TA1.2/TB0OUTH/S23	                LED	
#define LED                                 BIT7 
#define OUT_DIR_LED                         P7DIR |=LED
#define IN_DIR_LED                          P7DIR &=~LED
#ifdef FEATURE_LED_ON_SUPPORT
#define SET_LED                             P7OUT |=LED
#else
#define SET_LED
#endif
#define CLR_LED                             P7OUT &=~LED
#define XOR_LED                             P7OUT ^=LED
#define READ_LED                            (P7IN & LED) 

//	33	P3.3/TA1.1/TB0CLK/S22	                D_CHK                              
#define D_CHK                                   BIT3
#define OUT_DIR_D_CHK                           P3DIR |=D_CHK
#define IN_DIR_D_CHK                            P3DIR &=~D_CHK
#define SET_D_CHK                               P3OUT |=D_CHK
#define CLR_D_CHK                               P3OUT &=~D_CHK
#define XOR_D_CHK                               P3OUT ^=D_CHK
#define READ_D_CHK                              (P3IN & D_CHK)  
#define IS_D_CHK_IFG							(P3IFG & D_CHK)
#define D_CHK_IFG								P3IV_P3IFG3
#define H2L_EDGE_SEL_D_CHK                        P3IES |= D_CHK                              // P1.1 Hi/Lo edge
#define L2H_EDGE_SEL_D_CHK                        P3IES &=~ D_CHK                             // P1.1 Lo/Hi edge                          
#define EINT_PORT_D_CHK                          P3IE |= D_CHK                              // P1.1 EINT_EN
#define DINT_PORT_D_CHK                          P3IE &= ~D_CHK                              // P1.1 EINT_EN
#define FLAG_CLR_D_CHK                            P3IFG &=~ D_CHK                             // Clear all P1 interrupt flags


//	34	P3.4/UCA1SIMO/UCA1TXD/TB0.0/S21	        TX_DPLC	uart
//	35	P3.5/UCA1SOMI/UCA1RXD/TB0.1/S20	        RX_DPLC	uart
#define TX_DPLC        BIT4 
#define RX_DPLC        BIT5 

#define READ_RX_DPLC                     (P3IN & RX_DPLC)  
#define RX_GPIO_IN_PULL_DOWN       	P3SEL1 &=~RX_DPLC;  P3SEL0 &=~RX_DPLC;  P3DIR &=~ RX_DPLC;  P3OUT &=~RX_DPLC;  P3REN |= RX_DPLC
#define RX_GPIO_IN_PULL_UP       			P3SEL1 &=~RX_DPLC;  P3SEL0 &=~RX_DPLC;  P3DIR &=~ RX_DPLC;  P3OUT &=~RX_DPLC;  P3REN &= ~RX_DPLC
#define RX_GPIO_OUT_PULL_DOWN       	P3SEL1 &=~RX_DPLC;  P3SEL0 &=~RX_DPLC;  P3DIR |= RX_DPLC;  P3OUT &=~RX_DPLC;



#define TX_GPIO_OUT_LOW				       	P3SEL1 &=~TX_DPLC;  P3SEL0 &=~TX_DPLC;  P3DIR |= TX_DPLC;  P3OUT &=~TX_DPLC
#define TX_GPIO_OUT_HIGH				       	P3SEL1 &=~TX_DPLC;  P3SEL0 &=~TX_DPLC;  P3DIR |= TX_DPLC;  P3OUT |= TX_DPLC
#define RX_GPIO_OUT_HIGH       				P3SEL1 &=~RX_DPLC;  P3SEL0 &=~RX_DPLC;  P3DIR |= RX_DPLC;  P3OUT |= RX_DPLC;
#define RX_GPIO_OUT_LOW       				P3SEL1 &=~RX_DPLC;  P3SEL0 &=~RX_DPLC;  P3DIR |= RX_DPLC;  P3OUT &= ~ RX_DPLC;


#ifdef FEATURE_DPLC_SUPPORT
#define UART1_DEACTIVE       TX_GPIO_OUT_HIGH; RX_GPIO_OUT_HIGH
#else
#define UART1_DEACTIVE       RX_GPIO_IN_PULL_DOWN; TX_GPIO_OUT_LOW
#endif
#define UART1_ACTIVE      P3SEL1 &=~(TX_DPLC |RX_DPLC); P3SEL0 |= (TX_DPLC |RX_DPLC)


//	36	P3.6/UCA1CLK/TB0.2/S19	                PULSE_IN
#define PULSE_IN                        BIT6
#define OUT_DIR_PULSE_IN                P3DIR |=PULSE_IN
#define IN_DIR_PULSE_IN                 P3DIR &=~PULSE_IN
#define SET_PULSE_IN                    P3OUT |=PULSE_IN
#define CLR_PULSE_IN                    P3OUT &=~PULSE_IN
#define XOR_PULSE_IN                    P3OUT ^=PULSE_IN
#define READ_PULSE_IN                   (P3IN & PULSE_IN) 
#define PULSE_IN_TB0CCI2A_SEL           P3SEL1 |= PULSE_IN; P3SEL0 &=~PULSE_IN 

//	37	P3.7/UCA1STE/TB0.3/S18	                CO2_SENSOR
#define CO2_SENSOR                      BIT7
#define OUT_DIR_CO2_SENSOR              P3DIR |=CO2_SENSOR
#define IN_DIR_CO2_SENSOR               P3DIR &=~CO2_SENSOR
#define SET_CO2_SENSOR                  P3OUT |=CO2_SENSOR
#define CLR_CO2_SENSOR                  P3OUT &=~CO2_SENSOR
#define XOR_CO2_SENSOR                  P3OUT ^=CO2_SENSOR
#define READ_CO2_SENSOR                 (P3IN & CO2_SENSOR)

//	38	P2.3/UCA0STE/TB0OUTH/S17	        GAS_SENSOR
#define GAS_SENSOR                      BIT3 // 2.3 - 30
#define OUT_DIR_GAS_SENSOR              P2DIR |=GAS_SENSOR
#define IN_DIR_GAS_SENSOR               P2DIR &=~GAS_SENSOR
#define SET_GAS_SENSOR                  P2OUT |=GAS_SENSOR
#define CLR_GAS_SENSOR                  P2OUT &=~GAS_SENSOR
#define XOR_GAS_SENSOR                  P2OUT ^=GAS_SENSOR
#define READ_GAS_SENSOR                 (P2IN & GAS_SENSOR) 

//	39	P2.2/UCA0CLK/TB0.4/RTCCLK/S16	        TB0.4, FLOW SENSOR2 PULSE2_IN
#define PULSE2_IN                        BIT2
#define OUT_DIR_PULSE2_IN                P2DIR |=PULSE2_IN
#define IN_DIR_PULSE2_IN                 P2DIR &=~PULSE2_IN
#define SET_PULSE2_IN                    P2OUT |=PULSE2_IN
#define CLR_PULSE2_IN                    P2OUT &=~PULSE2_IN
#define XOR_PULSE2_IN                    P2OUT ^=PULSE2_IN
#define READ_PULSE2_IN                   (P2IN & PULSE2_IN) 
#define PULSE2_IN_TB0CCI4B_SEL           P2SEL1 |= PULSE2_IN; P2SEL0 &=~PULSE2_IN


//	40	P2.1/UCA0RXD/TB0.5/S15	RX_MODEM
//	41	P2.0/UCA0TXD/TB0.6/S14	TX_MODEM
#define RX_MODEM        BIT1 
#define TX_MODEM        BIT0 
#define UART0_MODEM_SEL   P2SEL1 &=~(RX_MODEM|TX_MODEM); P2SEL0 |= (RX_MODEM |TX_MODEM)
                             
//	42	P7.0/TA0CLK/S13	                        SEGMENT14
#define SEL_SEGMENT14                    LCDCPCTL0 |= LCDS13                             
//	43	P7.1/TA0.0/S12	                        SEGMENT13
#define SEL_SEGMENT13                    LCDCPCTL0 |= LCDS12                             
//	44	P7.2/TA0.1/S11	                        SEGMENT12
#define SEL_SEGMENT12                    LCDCPCTL0 |= LCDS11                               
//	45	P7.3/TA0.2/S10	                        SEGMENT11
#define SEL_SEGMENT11                    LCDCPCTL0 |= LCDS10 

//	46	DVSS2	                                GND
//	47	DVCC2	                                VCC_3V

//	48	P1.3/TA1.2/A3/C3	                RETURN
#define RETURN                          BIT3 
#define OUT_DIR_RETURN                  P1DIR |=RETURN
#define IN_DIR_RETURN                   P1DIR &=~RETURN
#define SET_RETURN                      P1OUT |=RETURN
#define CLR_RETURN                      P1OUT &=~RETURN
#define XOR_RETURN                      P1OUT ^=RETURN
#define READ_RETURN                     (P1IN & RETURN) 
#define IS_RETURN_IFG					(P1IFG & RETURN)
#define RETURN_IFG						P1IV_P1IFG3

#define H2L_EDGE_SEL_RETURN             P1IES |= RETURN                              // P1.1 Hi/Lo edge
#define L2H_EDGE_SEL_RETURN             P1IES &=~ RETURN                             // P1.1 Lo/Hi edge                          
#define EINT_PORT_RETURN                P1IE |= RETURN                              // P1.1 EINT_EN
#define FLGA_CLR_RETURN                 P1IFG &=~ RETURN

//	49	P1.2/TA1.1/TA0CLK/COUT/A2/C2	        INC_BUTTON
#define INC_BUTTON                      BIT2
#define OUT_DIR_INC_BUTTON              P1DIR |=INC_BUTTON
#define IN_DIR_INC_BUTTON               P1DIR &=~INC_BUTTON
#define SET_INC_BUTTON                  P1OUT |=INC_BUTTON
#define CLR_INC_BUTTON                  P1OUT &=~INC_BUTTON
#define XOR_INC_BUTTON                  P1OUT ^=INC_BUTTON
#define READ_INC_BUTTON                 (P1IN & INC_BUTTON) 
#define IS_INC_BUTTON_IFG				(P1IFG & INC_BUTTON)
#define INC_BUTTON_IFG						P1IV_P1IFG2
#define H2L_EDGE_SEL_INC_BUTTON         P1IES |= INC_BUTTON                              // P1.1 Hi/Lo edge
#define L2H_EDGE_SEL_INC_BUTTON         P1IES &=~ INC_BUTTON                             // P1.1 Lo/Hi edge                          
#define EINT_PORT_INC_BUTTON            P1IE |= INC_BUTTON                              // P1.1 EINT_EN
#define FLGA_CLR_INC_BUTTON             P1IFG &=~ INC_BUTTON

//	50	P1.1/TA0.2/TA1CLK/COUT/A1/C1/V(E)REF+	DIG_BUTTON
#define DIG_BUTTON                      BIT1 
#define OUT_DIR_DIG_BUTTON              P1DIR |=DIG_BUTTON
#define IN_DIR_DIG_BUTTON               P1DIR &=~DIG_BUTTON
#define SET_DIG_BUTTON                  P1OUT |=DIG_BUTTON
#define CLR_DIG_BUTTON                  P1OUT &=~DIG_BUTTON
#define XOR_DIG_BUTTON                  P1OUT ^=DIG_BUTTON
#define READ_DIG_BUTTON                 (P1IN & DIG_BUTTON)
#define IS_DIG_BUTTON_IFG                 (P1IFG & DIG_BUTTON)
#define DIG_BUTTON_IFG                	 P1IV_P1IFG1
#define H2L_EDGE_SEL_DIG_BUTTON         P1IES |= DIG_BUTTON                              // P1.1 Hi/Lo edge
#define L2H_EDGE_SEL_DIG_BUTTON         P1IES &=~ DIG_BUTTON                             // P1.1 Lo/Hi edge                          
#define EINT_PORT_DIG_BUTTON            P1IE |= DIG_BUTTON                              // P1.1 EINT_EN
#define FLGA_CLR_DIG_BUTTON             P1IFG &=~ DIG_BUTTON

//	51	P1.0/TA0.1/DMAE0/RTCCLK/A0/C0/V(E)REF-	PRO_BUTTON
#define PRO_BUTTON                      BIT0 
#define OUT_DIR_PRO_BUTTON              P1DIR |=PRO_BUTTON
#define IN_DIR_PRO_BUTTON               P1DIR &=~PRO_BUTTON
#define SET_PRO_BUTTON                  P1OUT |=PRO_BUTTON
#define CLR_PRO_BUTTON                  P1OUT &=~PRO_BUTTON
#define XOR_PRO_BUTTON                  P1OUT ^=PRO_BUTTON
#define READ_PRO_BUTTON                 (P1IN & PRO_BUTTON)
#define IS_PRO_BUTTON_IFG								(P1IFG & PRO_BUTTON)
#define PRO_BUTTON_IFG								P1IV_P1IFG0
#define H2L_EDGE_SEL_PRO_BUTTON         P1IES |= PRO_BUTTON                              // P1.1 Hi/Lo edge
#define L2H_EDGE_SEL_PRO_BUTTON         P1IES &=~ PRO_BUTTON                             // P1.1 Lo/Hi edge                          
#define EINT_PORT_PRO_BUTTON            P1IE |= PRO_BUTTON                              // P1.1 EINT_EN
#define FLGA_CLR_PRO_BUTTON             P1IFG &=~ PRO_BUTTON

//	52	P9.0/A8/C8	                        ESI0
#define LC_SENSOR0                        BIT0
#define OUT_DIR_LC_SENSOR0                P9DIR |=LC_SENSOR0
#define IN_DIR_LC_SENSOR0                 P9DIR &=~LC_SENSOR0
#define SET_LC_SENSOR0                    P9OUT |=LC_SENSOR0
#define CLR_LC_SENSOR0                    P9OUT &=~LC_SENSOR0
#define XOR_LC_SENSOR0                    P9OUT ^=LC_SENSOR0
#define READ_LC_SENSOR0                   (P9IN & LC_SENSOR0) 
#define ESICH0_SEL        			  P9SEL1 |= LC_SENSOR0; P9SEL0 |=LC_SENSOR0

//	53	P9.1/A9/C9	                        ESI1
#define LC_SENSOR1                        BIT1
#define OUT_DIR_LC_SENSOR1                P9DIR |=LC_SENSOR1
#define IN_DIR_LC_SENSOR1                 P9DIR &=~LC_SENSOR1
#define SET_LC_SENSOR1                    P9OUT |=LC_SENSOR1
#define CLR_LC_SENSOR1                    P9OUT &=~LC_SENSOR1
#define XOR_LC_SENSOR1                    P9OUT ^=LC_SENSOR1
#define READ_LC_SENSOR1                   (P9IN & LC_SENSOR1) 
#define ESICH1_SEL        			  P9SEL1 |= LC_SENSOR1; P9SEL0 |=LC_SENSOR1

//	54	P9.2/A10/C10	                        ESI2
#define LC_SENSOR2                        BIT2
#define OUT_DIR_LC_SENSOR2                P9DIR |=LC_SENSOR2
#define IN_DIR_LC_SENSOR2                 P9DIR &=~LC_SENSOR2
#define SET_LC_SENSOR2                    P9OUT |=LC_SENSOR2
#define CLR_LC_SENSOR2                    P9OUT &=~LC_SENSOR2
#define XOR_LC_SENSOR2                    P9OUT ^=LC_SENSOR2
#define READ_LC_SENSOR2                   (P9IN & LC_SENSOR2) 
#define ESICH2_SEL        			  P9SEL1 |= LC_SENSOR2; P9SEL0 |=LC_SENSOR2

#define TP50						BIT3
#define OUT_DIR_TP50                  P9DIR |=TP50
#define IN_DIR_TP50                   P9DIR &=~TP50
#define SET_TP50                      P9OUT |=TP50
#define CLR_TP50                      P9OUT &=~TP50
#define XOR_TP50                      P9OUT ^=TP50
#define READ_TP50                     (P9IN & TP50) 

#define ESICH_ALL_SEL				P9SEL0 |= BIT0 + BIT1 + BIT2 + BIT3;P9SEL1 |= BIT0 + BIT1 + BIT2 + BIT3

//	55	P9.3/A11/C11	                        BUZZER_EN
#define BUZZER_EN						BIT3
#define OUT_DIR_BUZZER_EN                  P9DIR |=BUZZER_EN
#define IN_DIR_BUZZER_EN                   P9DIR &=~BUZZER_EN
#ifdef FEATURE_DC_BUSTER_BUZZER_SUPPORT
#define SET_BUZZER_EN                      P9OUT |=BUZZER_EN
#define CLR_BUZZER_EN                      P9OUT &=~BUZZER_EN
#else
#define SET_BUZZER_EN						
#define CLR_BUZZER_EN						CLR_BUZZER
#endif
#define XOR_BUZZER_EN                      P9OUT ^=BUZZER_EN
#define READ_BUZZER_EN                     (P9IN & BUZZER_EN) 

#define TP10						BIT3
#define OUT_DIR_TP10                  P9DIR |=TP10
#define IN_DIR_TP10                   P9DIR &=~TP10
#define SET_TP10                      P9OUT |=TP10
#define CLR_TP10                      P9OUT &=~TP10
#define XOR_TP10                      P9OUT ^=TP10
#define READ_TP10                     (P9IN & TP10) 


//	56	P9.4/A12/C12	                        INITIAL_SETTING
#define INITIAL_SETTING                 BIT4 
#define OUT_DIR_INITIAL_SETTING         P9DIR |=INITIAL_SETTING
#define IN_DIR_INITIAL_SETTING          P9DIR &=~INITIAL_SETTING
#define SET_INITIAL_SETTING             P9OUT |=INITIAL_SETTING
#define CLR_INITIAL_SETTING             P9OUT &=~INITIAL_SETTING
#define XOR_INITIAL_SETTING             P9OUT ^=INITIAL_SETTING
#define READ_INITIAL_SETTING            (P9IN & INITIAL_SETTING)

//	57	P9.5/A13/C13	                        PULSE_OUT
#define PULSE_OUT                       BIT5
#define OUT_DIR_PULSE_OUT               P9DIR |=PULSE_OUT
#define IN_DIR_PULSE_OUT                P9DIR &=~PULSE_OUT
#define SET_PULSE_OUT                   P9OUT |=PULSE_OUT
#define CLR_PULSE_OUT                   P9OUT &=~PULSE_OUT
#define XOR_PULSE_OUT                   P9OUT ^=PULSE_OUT
#define READ_PULSE_OUT                  (P9IN & PULSE_OUT)

//	58	P9.6/A14/C14	                        LOW_BATT_1_ADC
#define LOW_BATT_1_ADC                  BIT6
#define BATT_ADC_SEL                		P9SEL1 |= LOW_BATT_1_ADC; P9SEL0 |= LOW_BATT_1_ADC
#define BATT_ADC_GPIO_OUT_LOW  		P9SEL1 &= ~LOW_BATT_1_ADC; P9SEL0 &= ~LOW_BATT_1_ADC; P9DIR |=LOW_BATT_1_EN; P9OUT &= ~LOW_BATT_1_EN


//	59	P9.7/A15/C15	                        LOW_BATT_1_EN
#define LOW_BATT_1_EN                   BIT7 
#define OUT_DIR_LOW_BATT_1_EN           P9DIR |=LOW_BATT_1_EN
#define IN_DIR_LOW_BATT_1_EN            P9DIR &=~LOW_BATT_1_EN
#define SET_LOW_BATT_1_EN               P9OUT |=LOW_BATT_1_EN
#define CLR_LOW_BATT_1_EN               P9OUT &=~LOW_BATT_1_EN
#define XOR_LOW_BATT_1_EN               P9OUT ^=LOW_BATT_1_EN
#define READ_LOW_BATT_1_EN              (P9IN & LOW_BATT_1_EN)

//	60	DVCC4	                                VCC_3V
//	61	DVSS4	                                GND
//	62	NC	                                NC
//	63	NC	                                NC
//	64	AVCC1	                                AVCC1
//	65	AVSS3	                                GND

//	66	PJ.7/HFXOUT	                        MODEM_RESET
#define MODEM_RESET                     BIT7 
#define OUT_DIR_MODEM_RESET             PJDIR |=MODEM_RESET
#define IN_DIR_MODEM_RESET              PJDIR &=~MODEM_RESET
#define SET_MODEM_RESET                 PJOUT |=MODEM_RESET
#define CLR_MODEM_RESET                 PJOUT &=~MODEM_RESET
#define XOR_MODEM_RESET                 PJOUT ^=MODEM_RESET
#define READ_MODEM_RESET                (PJIN & MODEM_RESET)

//	67	PJ.6/HFXIN	                        LOW_BATT_1_LOAD
#define LOW_BATT_1_LOAD                 BIT6 
#define OUT_DIR_LOW_BATT_1_LOAD         PJDIR |=LOW_BATT_1_LOAD
#define IN_DIR_LOW_BATT_1_LOAD          PJDIR &=~LOW_BATT_1_LOAD
#define SET_LOW_BATT_1_LOAD             PJOUT |=LOW_BATT_1_LOAD
#define CLR_LOW_BATT_1_LOAD             PJOUT &=~LOW_BATT_1_LOAD
#define XOR_LOW_BATT_1_LOAD             PJOUT ^=LOW_BATT_1_LOAD
#define READ_LOW_BATT_1_LOAD            (PJIN & LOW_BATT_1_LOAD)

//	68	AVSS1	GND
                             
//	69	PJ.4/LFXIN	                        32.768
//	70	PJ.5/LFXOUT	                        32.768
#define LFT_XTAL_SEL                    PJSEL0 |= BIT4 | BIT5 //lF Crystal
                             
//	71	AVSS2	GND

//	72	P4.4/UCB1STE/TA1CLK/ICON_SET	                SEGMENT9
#define SEL_SEGMENT9                    LCDCPCTL0 |= LCDS9                               

//	73	P4.5/UCB1CLK/TA1.0/ICON_TIME	                SEGMENT8
#define SEL_SEGMENT8                    LCDCPCTL0 |= LCDS8                              

//	74	P4.6/UCB1SIMO/UCB1SDA/TA1.1/S7	        SEGMENT7
#define SEL_SEGMENT7                    LCDCPCTL0 |= LCDS7                               

//	75	P4.7/UCB1SOMI/UCB1SCL/TA1.2/S6	        SEGMENT6
#define SEL_SEGMENT6                    LCDCPCTL0 |= LCDS6                               

//	76	P4.0/UCB1SIMO/UCB1SDA/MCLK/S5	        SEGMENT5
#define SEL_SEGMENT5                    LCDCPCTL0 |= LCDS5                              

//	77	P4.1/UCB1SOMI/UCB1SCL/ACLK/S4	        SEGMENT4
#define SEL_SEGMENT4                    LCDCPCTL0 |= LCDS4                              

//	78	DVSS3	GND
//	79	DVCC3	VCC_3V

//	80	P4.2/UCA0TXD	               PRESSURE EN
#define PRESSURE_EN                          BIT2
#define OUT_DIR_PRESSURE_EN      P4DIR |=PRESSURE_EN
#define IN_DIR_PRESSURE_EN                   P4DIR &=~PRESSURE_EN
#define SET_PRESSURE_EN                      P4OUT |=PRESSURE_EN
#define CLR_PRESSURE_EN                      P4OUT &=~PRESSURE_EN
#define XOR_PRESSURE_EN                      P4OUT ^=PRESSURE_EN
#define READ_PRESSURE_EN                     (P4IN & PRESSURE_EN)     

#endif

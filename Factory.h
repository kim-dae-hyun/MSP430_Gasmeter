#ifndef __FACOTRY__H
#define __FACOTRY__H


#define WAIT_BAUDRATE_CHANGE		0xFFFF


#define FACTORY_TEST_INIT_VALUE		0xFF
#define FACTORY_TEST_NEED_BIPS_DISABLE	'0'
#define FACTORY_TEST_PASSED		'1'
#define FACTORY_TEST_NOT_PASSED		'2'




void Factory_Test(void);
void FTM_Uart_BaudRate_Change(uint8_t* pRxDataPtr);
void FTM_Display(void);
void FTM_Resut_Display(void);
void FTM_KeyEvent_Response(void);
void Factory_Test_Mode(void);
void FTM_OnOff_Response(uint8_t onoff);


extern const char _OK_ENTER[];
#endif

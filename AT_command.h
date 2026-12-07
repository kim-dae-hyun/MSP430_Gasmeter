#ifndef __AT_COMMAND__H
#define __AT_COMMAND__H

void WaitBipStatusResponse(void);
void NconfigBipDisable(void);
void NbIot_MeterID_Update(void);
void NbIot_Module_Init(void);
void NbIot_Module_Init_For_Fast_Boot(void);
void RF_Power_Data_Porcess(uint8_t bLogSave);

void NBiot_Module_Tx(void);
void NBiot_Module_Rx(void);
void NBiot_Module_Tx_while(void);
void NBiot_Module_Rx_while(void);
void NB_tx_AT_NCDP(void);
void Nb_tx_AT_MLWEPNS(void);
void Nb_tx_AT_MLWMBSPS(void);
void Nb_tx_AT_MLWULDATA(void);
void Nb_Tx_UdpData(void);
void Nb_Tx_Socket_Close(void);
#ifdef FEATURE_DEVICE_FOTA_UPDATE
void Nb_Tx_Device_Fota_Report(void);
#endif
void Nb_Tx_NearfcnFix(void);
void Rx_String_Parser(void);
void Uart0_Fota_Data_Process(char* pData);
void UartCollisionCheck(void);
void Uart0_Rx_Process(void);
void Uart1_Rx_Process(void);
#ifdef CUSTOMER_G_TECH
uint16_t Uart1Bcc_Calcualtor(uint8_t* pData, uint8_t Len);
void Uart1_GTECH_RxData_Process(void);
#endif
void Rx_Data_Process(void);
void Make_TX_Frame(uint16_t len, uint8_t command);
uint16_t Make_Periodic_Data(void );
void Make_Instance_Data(void);
void ComWaitSigProcess(void);

#ifdef FEATURE_ENCRYPTION_SUPPORT
void Select_Command_Send(void);
void Symmetrric_Authenticate_Command_Send(char* pSRandom, char* pSCrypto);
void Put_Key_Command_Send(char* pEncDevMasterKey, char* pMac);
void GCM_Encryption_Command_Send(char* pPlaindata, uint16_t PlaindataLen);
#endif




extern  const char 		_OK[];
extern  const char 		_ERROR[];
#ifdef FEATURE_GETHERING_NETWORK_PARAMETER
extern  const char 			_AT_RFPOWER_STR[];
#else
extern  const char 			_AT_RFPOWER_STR[];
#endif
extern  const char 			_AT_NBAND_STR[];
extern  const char 	 		_AT_STR[];

extern  const char 	 		_AT_CFUN0_STR[];                      //Protocol Stack Reset

extern  const char 			_AT_NBR_STR[];                          //SW Reset    // 
extern  const char 	 		_AT_CIMI_STR[];                         

extern  const char 	 		_AT_NCCID_STR[];                    

extern  const char	 			_NCCID_RSP_STR[];


extern  const char 			_AT_SET_CEREG_STR[];
extern  const char 	 		_AT_Q_CEREG_STR[]; 
extern  const char 	 		_AT_GET_CCLK_STR[]; 

extern  const char 	 		_AT_MLWEPNS_STR[];                        
extern  const char 	 		_AT_MBOOTSTRAPMODE_STR[];              
extern  const char 	 		_AT_CELL_RESELECTION_MODE_STR[];              

extern  const char 	 		_AT_MLWGOBOOTSTRAP_STR[];
extern  const char 	 		_AT_MLWSREGIND_STR[];
extern  const char 	 		_AT_MLWUPDATE_REQ_STR[];
extern  const char 	 		_AT_FOTA_MODE_SET_STR[];
extern  const char 	 		_AT_MODULE_FOTA_DONWLOAD_RSP_STR[];
extern  const char 	 		_AT_MODULE_FOTA_UPDATE_RSP_STR[];
extern  const char 	 		_AT_MLWULDATA_STR[];

extern  const char			  _DEFAUTL_NCDP_ADDRESS[];

extern  const char			 _AT_NUESTATS_STR[];
extern  const char			  _AT_UDP_SOCAT_CREATE_STR[];
extern  const char			  _AT_UDP_SEND_DATA_STR[];
extern  const char			  _DEFAUTL_UDP_ADDRESS[];

#ifdef FEATURE_NCSEARFCN_RECOVER_SUPPORT
extern const char _AT_NCSEARFCN_STR[];
#endif
extern const char _AT_CFUN0_STR[];
extern const char _AT_CFUN1_STR[];

#endif

#ifndef __UTILITY__H
#define __UTILITY__H

#define CRC32_POLY	    0x04C11DB7
#define CRC32_INIT_REM      0xFFFFFFFF
#define CRC32_FINAL_XOR   0xFFFFFFFF
#define CRC16_INIT_REM      0xFFFF
#define CRC16_FINAL_XOR   0xFFFF



#ifdef FEATURE_CRC32_SW_IMPLEMENT
uint8_t reverseBitsUint8(uint8_t num);
uint32_t  reverseBitsUint32(uint32_t num);
uint32_t reverseBitsUint32_TableMethod(uint32_t num);

uint32_t crc32MakeBitwise(uint8_t *pmsg,uint16_t msg_size);
uint32_t crc32MakeBitwise2(uint8_t *pmsg,uint16_t msg_size);
uint32_t crc32MakeTableMethodFota(uint16_t length);
uint32_t crc32MakeTableMethod(uint8_t *pbuffer, uint16_t length);
#endif
uint32_t crc32HW(uint8_t *pbuffer, uint16_t length);
uint32_t crc32HW_Input16(uint16_t *pWordBuff, uint16_t halfLen);
uint16_t crc16HW(uint8_t *pbuffer, uint16_t length);
uint16_t crc16HW_Input16(uint16_t *pWordBuff, uint16_t halfLen);


uint16_t Hex2Bcd8(uint8_t Value);
uint32_t Hex2Bcd32(uint32_t Value);
uint16_t Hex2Bcd16Out24(uint16_t InputValue, uint8_t *pHighOutput);
uint16_t Hex2Bcd16(uint16_t Value);

uint16_t my_strlen(const char* pointer);

uint8_t cus_strcmp(char *ptr1, const char *ptr2);
uint8_t cus_strncmp(char *ptr1, const char *ptr2, uint16_t len);
uint8_t Char2Hex(uint8_t Onechar);
uint8_t Hex2Char(uint8_t Onehex);
uint16_t DecimalString2Hex(uint8_t* pInputStr);
uint16_t String2Hex(char* pInputStr);


void Uint16Hex2StringChar(uint8_t* pOutput, uint16_t input, uint8_t bBcdConvert);
void Uint32Hex2StringChar(uint8_t* pOutput, uint32_t input, uint8_t bBcdConvert);



char *my_strstr(const char *s1, const char *s2);

uint16_t Bcd2Hex( uint16_t bcd );

uint16_t ConvertRTC2Minute(void);
void ComSaveAutoTimingSync(void);
void ConvertData2HexStringReverse(uint8_t* wPtr, uint8_t* rPtr, uint16_t len);



#endif


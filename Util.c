#include "Cust_lgit_target.h"
#include <msp430.h>
#include <string.h>
#include "Valiable.h"
#include "Util.h"
#include "Memory.h"

#ifdef FEATURE_CRC32_SW_IMPLEMENT
const static uint32_t ccitt_32Table[] = {
	0x00000000, 0x04C11DB7, 0x09823B6E, 0x0D4326D9,0x130476DC, 0x17C56B6B, 0x1A864DB2, 0x1E475005,
	0x2608EDB8, 0x22C9F00F, 0x2F8AD6D6, 0x2B4BCB61,0x350C9B64, 0x31CD86D3, 0x3C8EA00A, 0x384FBDBD,
	0x4C11DB70, 0x48D0C6C7, 0x4593E01E, 0x4152FDA9,0x5F15ADAC, 0x5BD4B01B, 0x569796C2, 0x52568B75,
	0x6A1936C8, 0x6ED82B7F, 0x639B0DA6, 0x675A1011,0x791D4014, 0x7DDC5DA3, 0x709F7B7A, 0x745E66CD,
	0x9823B6E0, 0x9CE2AB57, 0x91A18D8E, 0x95609039,0x8B27C03C, 0x8FE6DD8B, 0x82A5FB52, 0x8664E6E5,
	0xBE2B5B58, 0xBAEA46EF, 0xB7A96036, 0xB3687D81,0xAD2F2D84, 0xA9EE3033, 0xA4AD16EA, 0xA06C0B5D,
	0xD4326D90, 0xD0F37027, 0xDDB056FE, 0xD9714B49,0xC7361B4C, 0xC3F706FB, 0xCEB42022, 0xCA753D95,
	0xF23A8028, 0xF6FB9D9F, 0xFBB8BB46, 0xFF79A6F1,0xE13EF6F4, 0xE5FFEB43, 0xE8BCCD9A, 0xEC7DD02D,
	0x34867077, 0x30476DC0, 0x3D044B19, 0x39C556AE,0x278206AB, 0x23431B1C, 0x2E003DC5, 0x2AC12072,
	0x128E9DCF, 0x164F8078, 0x1B0CA6A1, 0x1FCDBB16,0x018AEB13, 0x054BF6A4, 0x0808D07D, 0x0CC9CDCA,
	0x7897AB07, 0x7C56B6B0, 0x71159069, 0x75D48DDE,0x6B93DDDB, 0x6F52C06C, 0x6211E6B5, 0x66D0FB02,
	0x5E9F46BF, 0x5A5E5B08, 0x571D7DD1, 0x53DC6066,0x4D9B3063, 0x495A2DD4, 0x44190B0D, 0x40D816BA,
	0xACA5C697, 0xA864DB20, 0xA527FDF9, 0xA1E6E04E,0xBFA1B04B, 0xBB60ADFC, 0xB6238B25, 0xB2E29692,
	0x8AAD2B2F, 0x8E6C3698, 0x832F1041, 0x87EE0DF6,0x99A95DF3, 0x9D684044, 0x902B669D, 0x94EA7B2A,
	0xE0B41DE7, 0xE4750050, 0xE9362689, 0xEDF73B3E,0xF3B06B3B, 0xF771768C, 0xFA325055, 0xFEF34DE2,
	0xC6BCF05F, 0xC27DEDE8, 0xCF3ECB31, 0xCBFFD686,0xD5B88683, 0xD1799B34, 0xDC3ABDED, 0xD8FBA05A,
	0x690CE0EE, 0x6DCDFD59, 0x608EDB80, 0x644FC637,0x7A089632, 0x7EC98B85, 0x738AAD5C, 0x774BB0EB,
	0x4F040D56, 0x4BC510E1, 0x46863638, 0x42472B8F,0x5C007B8A, 0x58C1663D, 0x558240E4, 0x51435D53,
	0x251D3B9E, 0x21DC2629, 0x2C9F00F0, 0x285E1D47,0x36194D42, 0x32D850F5, 0x3F9B762C, 0x3B5A6B9B,
	0x0315D626, 0x07D4CB91, 0x0A97ED48, 0x0E56F0FF,0x1011A0FA, 0x14D0BD4D, 0x19939B94, 0x1D528623,
	0xF12F560E, 0xF5EE4BB9, 0xF8AD6D60, 0xFC6C70D7,0xE22B20D2, 0xE6EA3D65, 0xEBA91BBC, 0xEF68060B,
	0xD727BBB6, 0xD3E6A601, 0xDEA580D8, 0xDA649D6F,0xC423CD6A, 0xC0E2D0DD, 0xCDA1F604, 0xC960EBB3,
	0xBD3E8D7E, 0xB9FF90C9, 0xB4BCB610, 0xB07DABA7,0xAE3AFBA2, 0xAAFBE615, 0xA7B8C0CC, 0xA379DD7B,
	0x9B3660C6, 0x9FF77D71, 0x92B45BA8, 0x9675461F,0x8832161A, 0x8CF30BAD, 0x81B02D74, 0x857130C3,
	0x5D8A9099, 0x594B8D2E, 0x5408ABF7, 0x50C9B640,0x4E8EE645, 0x4A4FFBF2, 0x470CDD2B, 0x43CDC09C,
	0x7B827D21, 0x7F436096, 0x7200464F, 0x76C15BF8,0x68860BFD, 0x6C47164A, 0x61043093, 0x65C52D24,
	0x119B4BE9, 0x155A565E, 0x18197087, 0x1CD86D30,0x029F3D35, 0x065E2082, 0x0B1D065B, 0x0FDC1BEC,
	0x3793A651, 0x3352BBE6, 0x3E119D3F, 0x3AD08088,0x2497D08D, 0x2056CD3A, 0x2D15EBE3, 0x29D4F654,
	0xC5A92679, 0xC1683BCE, 0xCC2B1D17, 0xC8EA00A0,0xD6AD50A5, 0xD26C4D12, 0xDF2F6BCB, 0xDBEE767C,
	0xE3A1CBC1, 0xE760D676, 0xEA23F0AF, 0xEEE2ED18,0xF0A5BD1D, 0xF464A0AA, 0xF9278673, 0xFDE69BC4,
	0x89B8FD09, 0x8D79E0BE, 0x803AC667, 0x84FBDBD0,0x9ABC8BD5, 0x9E7D9662, 0x933EB0BB, 0x97FFAD0C,
	0xAFB010B1, 0xAB710D06, 0xA6322BDF, 0xA2F33668,0xBCB4666D, 0xB8757BDA, 0xB5365D03, 0xB1F740B4
};

#define R2(n)     n, n + 2*64, n + 1*64, n + 3*64
#define R4(n) R2(n), R2(n + 2*16), R2(n + 1*16), R2(n + 3*16)
#define R6(n) R4(n), R4(n + 2*4 ), R4(n + 1*4 ), R4(n + 3*4)
 
// Lookup table that store the reverse of each table
const static uint8_t ReverseBitOrderTbl[256] = {R6(0), R6(2), R6(1), R6(3)};

uint8_t reverseBitsUint8(uint8_t num)
{
	uint8_t count = 7;
	uint8_t reverse_num = num;

	num >>= 1;
	while (num)
	{
		reverse_num <<= 1;
		reverse_num |= num & 1;
		num >>= 1;
		count--;
	}
	reverse_num <<= count;
	return reverse_num;
}

 uint32_t  reverseBitsUint32(uint32_t num)
{
	unsigned char count = 31;
	 uint32_t reverse_num = num;

	num >>= 1;
	while (num)
	{
		reverse_num <<= 1;
		reverse_num |= num & 1;
		num >>= 1;
		count--;
	}
	reverse_num <<= count;
	return reverse_num;
}

  uint32_t reverseBitsUint32_TableMethod(uint32_t num)
 {
	uint32_t reverse_num = 0;
	// Reverse and then rearrange 

	// first chunk of 8 bits from right
	reverse_num = ReverseBitOrderTbl[num & 0xFF];
	reverse_num <<= 8;
	reverse_num |= ReverseBitOrderTbl[(num >> 8) & 0xFF];
	reverse_num <<= 8;
	reverse_num |= ReverseBitOrderTbl[(num >> 16) & 0xFF];
	reverse_num <<= 8;
	reverse_num |= ReverseBitOrderTbl[(num >> 24) & 0xFF];
	return reverse_num;
 }

// this is an equivalent C implementation to the assembly implementation
uint32_t crc32MakeBitwise(uint8_t *pmsg,uint16_t msg_size)
{
	uint32_t temp, carry;
    uint16_t i, j;
    uint8_t msg;
    uint32_t crc = CRC32_INIT_REM;

	temp = (unsigned long)(*pmsg++) << 24;
	temp |= (unsigned long)(*pmsg++) << 16;
	temp |= (unsigned long)(*pmsg++) << 8;
	temp |= (unsigned long)(*pmsg++);
	crc ^= temp;

    for(i = 0 ; i < msg_size-4 ; i ++)
    {
        msg = *pmsg++;

		for(j = 0 ; j < 8 ; j++)
        {
			carry = crc >> 31;
			crc = (crc << 1) | (msg >> 7);
			if(carry) crc ^= CRC32_POLY;
			msg <<= 1;
        }
    }
    
    for(i = 0 ; i < 4 ; i ++)
    {   
		for(j = 0 ; j < 8 ; j++)
        {
			carry = crc >> 31;
			crc <<= 1;
			if(carry) crc ^= CRC32_POLY;
        }	
    }
	
    return(crc ^ CRC32_FINAL_XOR);
}

// this is a C-optimized implementation
uint32_t crc32MakeBitwise2(uint8_t *pmsg,uint16_t msg_size)
{
    uint16_t i, j;
    uint32_t msg;
    uint32_t crc = CRC32_INIT_REM; 
    for(i = 0 ; i < msg_size ; i++)
    {
        msg = *pmsg++;
        msg <<= 24;
        
        for(j = 0 ; j < 8 ; j++)
        {
            if((msg ^ crc) >> 31) crc = (crc << 1) ^ CRC32_POLY;
			else crc <<= 1;
			msg <<= 1;
        }
    }
    
    return(crc ^ CRC32_FINAL_XOR);
}

uint32_t crc32MakeTableMethodFota(uint16_t length)
{
	uint32_t crc = CRC32_INIT_REM;
	uint8_t Data;
	uint16_t index = 0;
    while(length--) 
	{
		Data = __data20_read_char(DOWNLOAD_PACKAGE_START_ADDRESS + index);
		index++;
		Data = ReverseBitOrderTbl[Data];
        crc = ccitt_32Table[((crc >> 24) ^ Data)] ^ (crc << 8);	// normal
	}
	crc = reverseBitsUint32_TableMethod(crc);
    return(crc ^ CRC32_FINAL_XOR);
}

uint32_t crc32MakeTableMethod(uint8_t *pbuffer, uint16_t length)
{
	uint32_t crc = CRC32_INIT_REM;
	uint8_t ReverseIn;
    while(length--) 
	{
		ReverseIn = ReverseBitOrderTbl[*pbuffer++];
//		ReverseIn = reverseBitsUint8(*pbuffer++);
        crc = ccitt_32Table[((crc >> 24) ^ ReverseIn)] ^ (crc << 8);	// normal
	}
		
	crc = reverseBitsUint32_TableMethod(crc);
    return(crc ^ CRC32_FINAL_XOR);
}
#endif


uint32_t crc32HW(uint8_t *pbuffer, uint16_t length)
{
	uint32_t crc;
   
	CRC32INIRESW0 = CRC16_INIT_REM;
	CRC32INIRESW1 = CRC16_INIT_REM;

	while(length--)
	{
		CRC32DIB0 =*pbuffer++;
	} 
	
    crc = (CRC32RESRW0 ^ CRC16_FINAL_XOR);
	crc <<= 16;
	crc |= (CRC32RESRW1 ^ CRC16_FINAL_XOR);
	return crc;
}

//Causion 
//pWordBuff address must be even number!!!//
//Length must be half of original lengh
uint32_t crc32HW_Input16(uint16_t *pWordBuff, uint16_t halfLen)
{
	uint32_t crc;
   
	CRC32INIRESW0 = CRC16_INIT_REM;
	CRC32INIRESW1 = CRC16_INIT_REM;

	while(halfLen--)
	{
        CRC32DIW0 = *pWordBuff++;
	} 
	
    crc = (CRC32RESRW0 ^ CRC16_FINAL_XOR);
	crc <<= 16;
	crc |= (CRC32RESRW1 ^ CRC16_FINAL_XOR);
	return crc;
}


uint16_t crc16HW(uint8_t *pbuffer, uint16_t length)
{
	CRC16INIRESW0 = CRC16_INIT_REM;
    while(length--) 
	{
		CRC16DIRBB0 = *pbuffer++;
	}
	return (CRC16INIRESW0);
}

//Causion 
//pWordBuff address must be even number!!!//
//Length must be half of original lengh
uint16_t crc16HW_Input16(uint16_t *pWordBuff, uint16_t halfLen)
{
	CRCINIRES = CRC16_INIT_REM;
    while(halfLen--) 
	{
		CRCDIRB = *pWordBuff++;
	}
	return(CRCINIRES);
}


uint32_t Hex2Bcd32(uint32_t Value)
{
	uint32_t Output = 0;
	uint8_t i = 32;
	while (i--) // BCD Conversion, 16-Bit
	{
		Output = __bcd_add_long(Output, Output);
		if (Value & 0x80000000)
			Output = __bcd_add_long(Output, 1);
		Value <<= 1;
	}
	return Output;
}

uint16_t Hex2Bcd16Out24(uint16_t InputValue, uint8_t *pHighOutput)
{
	uint16_t HighOutput = 0;
	uint8_t HighValue = 0;
	uint8_t i;

	if(InputValue > 9999 )
	{
		HighValue = InputValue / 10000;
		InputValue -= (HighValue * 10000);

		i = 8;
		while (i--) // BCD Conversion, 16-Bit
		{
			HighOutput = __bcd_add_short(HighOutput, HighOutput);
			if (HighValue & 0x80)
				HighOutput = __bcd_add_short(HighOutput, 1);
			HighValue <<= 1;
		}
		*pHighOutput = HighOutput;
	}
	else
		*pHighOutput = 0;

	return Hex2Bcd16(InputValue);
}

uint16_t Hex2Bcd16(uint16_t Value)
{
	uint16_t Output = 0;
	uint8_t i = 16;
	while (i--) // BCD Conversion, 16-Bit
	{
		Output = __bcd_add_short(Output, Output);
		if (Value & 0x8000)
			Output = __bcd_add_short(Output, 1);
		Value <<= 1;
	}
	return Output;
}

#if 1
uint16_t Hex2Bcd8(uint8_t Value)
{
	uint16_t Output = 0;
	uint8_t i = 8;
	while (i--) // BCD Conversion, 8-Bit
	{
		Output = __bcd_add_short(Output, Output);
		if (Value & 0x80)
			Output = __bcd_add_short(Output, 1);
		Value <<= 1;
	}
	return Output;
}
#else
uint16_t Hex2Bcd16(uint16_t v)
{
	uint16_t ret_v = 0;
	uint16_t resultbase = 1;
	while(v > 0 ){
	    ret_v += resultbase * (v % 10);
	    resultbase <<= 4;
	    v /= 10;
	}
	return ret_v;
}
#endif

uint16_t my_strlen(const char* pointer)
{
  uint16_t j=0;
  while(pointer[j++]);
  return j-1;
}

uint8_t Char2Hex(uint8_t Onechar)
{
	uint8_t Nibble;
	if( Onechar >='0' && Onechar <='9')
		Nibble = Onechar -'0';
	else if( Onechar >='A' && Onechar <='F')
		Nibble = Onechar -0x37;//-'A' + 10;
	else if( Onechar >='a' && Onechar <='f')
		Nibble = Onechar - 0x57;//-'a' + 10;
	else 
		return 0;
	return Nibble;
}

uint8_t Hex2Char(uint8_t Onehex)
{
	uint8_t output = 0;
	if(Onehex <=9)
		output = Onehex + '0';
	else if( Onehex >=0x0A && Onehex <=0x0F)
		output = Onehex + 0x37;//-'A' + 10;
	return output;
}

uint16_t DecimalString2Hex(uint8_t* pInputStr)
{
	uint16_t Output = 0;
	while(*pInputStr >= '0' && *pInputStr<= '9')
	{
		Output *= 10;
		Output += *pInputStr  - '0';
		pInputStr++;
	}
	return Output;
}

uint16_t String2Hex(char* pInputStr)
{
	uint16_t Output = 0;
	while(*pInputStr)
	{
		Output<<=4;
		Output |= Char2Hex(*pInputStr);;
		pInputStr++;
	}
	return Output;
}

void Uint16Hex2StringChar(uint8_t* pOutput, uint16_t input, uint8_t bBcdConvert)
{
	uint8_t index;
	if(bBcdConvert)
		input = Hex2Bcd16(input);

	index = (input >>12);
	pOutput[0] = (index >9) ? index + 0x37 : index +'0';
	index = (input >>8) & 0x0F;
	pOutput[1] = (index >9) ? index + 0x37 : index +'0';
	index = (input >>4) & 0x0F;
	pOutput[2] = (index >9) ? index + 0x37 : index +'0';
	index = (input & 0x0F);
	pOutput[3] =	(index >9) ? index + 0x37 : index +'0';
}

void Uint32Hex2StringChar(uint8_t* pOutput, uint32_t input, uint8_t bBcdConvert)
{
	uint8_t index;
	if(bBcdConvert)
		input = Hex2Bcd32(input);

	index = (input >>28);
	pOutput[0] = (index >9) ? index + 0x37 : index +'0';
	index = (input >>24) & 0x0F;
	pOutput[1] = (index >9) ? index + 0x37 : index +'0';
	index = (input >>20) & 0x0F;
	pOutput[2] = (index >9) ? index + 0x37 : index +'0';
	index = (input >>16) & 0x0F;
	pOutput[3] = (index >9) ? index + 0x37 : index +'0';
	index = (input >>12) & 0x0F;
	pOutput[4] = (index >9) ? index + 0x37 : index +'0';
	index = (input >>8) & 0x0F;
	pOutput[5] = (index >9) ? index + 0x37 : index +'0';
	index = (input >>4) & 0x0F;
	pOutput[6] = (index >9) ? index + 0x37 : index +'0';
	index = (input & 0x0F);
	pOutput[7] =	(index >9) ? index + 0x37 : index +'0';
}



//문자열을 검색하는 함수
//s1: 검색대상이 되는 문자열		s2:검색어가 되는 문자열
char *my_strstr(const char *s1, const char *s2){
	uint16_t i; //s1과 s2를 비교할 때 서로 같은 문자열의 개수를 저장할 변수

	if(*s2==(char)NULL)//그냥 리턴이 입력되면..
		return (char *)s1;//소스가 되는 s1을 그대로 리턴
	else
	{
		for(;*s1;s1++)
		{//검색대상의 끝까지..
			if(*s1==*s2)//검색어의 첫글자와 검색대상의 문자가 서로 같으면
			{
				for(i=1;*(s1+i)==*(s2+i);i++);  //검색대상과 검색어가 일치하는 길이 만큼 i증가
				
				if(i==my_strlen(s2))//i와 검색어의 길이가 같으면
					return (char *)s1;//현재의 s1주소값을 리턴
			}
		}
		return NULL;//일치하는 것이 없으면 NULL 반환
	}
}

uint8_t cus_strcmp(char *ptr1, const char  *ptr2)
{
	uint8_t i, len, len2;
	len = my_strlen((char*)ptr1);
	len2 = my_strlen((char*)ptr2);
	if(len != len2)
		return 0;	
	for(i=0; i <len; i++)
	{
		if(ptr1[i]!=ptr2[i])
			return 0;
	}
	return 1;
}

uint8_t cus_strncmp(char *ptr1, const char *ptr2, uint16_t len)
{
	uint8_t i;
	for(i=0; i< len; i++)
	{
		if(ptr1[i]!=ptr2[i])
			return 0;
	}
	return 1;
}
uint16_t Bcd2Hex( uint16_t bcd )
{
	uint8_t index;
	uint16_t pow10 = 1;
	uint16_t Hex_temp;

	Hex_temp = (bcd & 0x0F);
	for(index = 0; index<3; index++)
	{
		pow10 *= 10;
		bcd >>=4;
		Hex_temp += (bcd & 0x0F) * pow10;
	}
	return Hex_temp;  // max 65535
}

uint16_t ConvertRTC2Minute(void)
{
	uint8_t   u8_temp;
	uint16_t u16_temp;

	while(!(RTCCTL13 & RTCRDY)); //Real-time clock ready
	u8_temp = RTCHOUR;
	u16_temp = ((u8_temp>>4)*10)+(u8_temp&0x0F);
	u16_temp *= 60;
	u8_temp = RTCMIN;
	u8_temp = ((u8_temp>>4)*10)+(u8_temp&0x0F);
	u16_temp += u8_temp;
	return u16_temp;
}

void ComSaveAutoTimingSync(void)
{
	uint16_t u16_temp;
	u16_temp = ConvertRTC2Minute();

#ifdef FEATURE_ABSOLUTE_TIME_SAVE_DATA
	Save_Interval_MIN_Counter = (u16_temp) % Save_Interval_MIN;
#else
	if(SaveMinCntOffset_Fram == 0xFFFF)
		SaveMinCntOffset_Fram = (u16_temp -Save_Interval_MIN_Counter) % Save_Interval_MIN;
	else
		Save_Interval_MIN_Counter = (u16_temp- SaveMinCntOffset_Fram) % Save_Interval_MIN;
#endif
#ifdef FEATURE_PERSISTANT_COMM_TIMING_SYNC
	u16_temp += ONE_DAY_MINUETE;
	if(ComMinCntOffset_Fram == 0xFFFF)
		ComMinCntOffset_Fram = (u16_temp - Com_inertval_MIN_Counter) % Com_inertval_MIN;
	else
		Com_inertval_MIN_Counter = (u16_temp - ComMinCntOffset_Fram) % Com_inertval_MIN;
#endif
}

#ifdef FEATURE_UART_TX_VIA_DMA_SUPPORT
void ConvertData2HexStringReverse(uint8_t* wPtr, uint8_t* rPtr, uint16_t len)
{
    int16_t loop;
    uint8_t temp;

	for(loop =len-1; loop >=0; loop--) 
	{
		temp = (*(rPtr + loop)&0x0F);
		temp += (temp> 9) ? 0x37 : '0'; //'A'(0x41)-0x0A =0x37
		*(wPtr+(2*loop) +1) = temp;

		temp = (*(rPtr + loop)&0xF0)>>4;
		temp += (temp> 9) ? 0x37 : '0'; //'A'(0x41)-0x0A =0x37
		*(wPtr+(2*loop)) = temp;
	}
}
#endif

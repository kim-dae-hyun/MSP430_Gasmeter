/*
 * Simple MD5 implementation
 *
 * Compile with: gcc -o md5 -O3 -lm md5.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
 
// leftrotate function definition
#define LEFTROTATE(x, c) (((x) << (c)) | ((x) >> (32 - (c))))
 
// These vars will contain the hash

char convert_binary_to_ascii(char bin)
{
    bin &= 0x0F;
    if(bin<=9)
        bin +='0';
    else
        bin +=0x57;//0x41-0x0A=0x37 or 0x61-0A=0x57
    return bin;
}
 
void simple_uuid_create_md5_from_name(char *output, uint8_t *msg, size_t initial_len) {

    uint8_t r[] = {7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
                    5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20,
                    4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
                    6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};

    uint32_t k[] = {
        0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
        0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
        0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
        0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
        0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
        0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
        0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
        0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
        0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
        0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
        0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
        0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
        0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
        0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
        0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
        0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391};
 
    uint32_t h0 = 0x67452301;
    uint32_t h1 = 0xefcdab89;
    uint32_t h2 = 0x98badcfe;
    uint32_t h3 = 0x10325476;
 
    // Pre-processing: adding a single 1 bit
    //append "1" bit to message    
    /* Notice: the input bytes are considered as bits strings,
       where the first bit is the most significant bit of the byte.[37] */
 
    // Pre-processing: padding with zeros
    //append "0" bit until message length in bit ¡Õ 448 (mod 512)
    //append length mod (2 pow 64) to message

	uint16_t new_len;
#if 1
	new_len = ((initial_len & 0xF000) + 448) >> 3;
#else
    for(new_len = (initial_len>>3) + 1; (new_len&0x01FF)!=448; new_len++);
    new_len>>=3;
#endif
 
    msg[initial_len] = 128; // write the "1" bit
 
    uint16_t bits_len = initial_len<<3; // note, we append the len
    msg[new_len] = bits_len & 0xFF;
    msg[new_len+1] = bits_len >>8;

    // Process the message in successive 512-bit chunks:
    //for each 512-bit chunk of message:
    uint8_t offset;
    for(offset=0; offset<new_len; offset += 64) {
 
        // break chunk into sixteen 32-bit words w[j], 0 ¡Â j ¡Â 15
       uint8_t *pW8 = (uint8_t *) (msg + offset);
       uint32_t wv32;
 
        // Initialize hash value for this chunk:
        uint32_t a = h0;
        uint32_t b = h1;
        uint32_t c = h2;
        uint32_t d = h3;
 
        // Main loop:
        uint16_t i;
        for(i = 0; i<64; i++) {
 
            uint32_t f;
			uint16_t g;
 
             if (i < 16) {
                f = (b & c) | ((~b) & d);
                g = i;
            } else if (i < 32) {
                f = (d & b) | ((~d) & c);
                g = (5*i + 1) & 0x000F;
            } else if (i < 48) {
                f = b ^ c ^ d;
                g = (3*i + 5) & 0x000F;          
            } else {
                f = c ^ (b | (~d));
                g = (7*i) & 0x000F;
            }
            
            uint32_t temp = d;
            d = c;
            c = b;
			wv32 = pW8[4*g+3];
			wv32 <<= 8;
			wv32 |= pW8[4*g+2];
			wv32 <<= 8;
			wv32 |= pW8[4*g+1];
			wv32 <<= 8;
			wv32 |= pW8[4*g];
            b = b + LEFTROTATE((a + f + k[i] + wv32), r[i]);
            a = temp;

        }
 
        // Add this chunk's hash to result so far:
 
        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
 
    }
 
    strcpy(&output[0],"ASN_CSE-D-");
    output[10] = convert_binary_to_ascii(h0>>4);
    output[11] = convert_binary_to_ascii(h0);
    output[12] = convert_binary_to_ascii(h0>>12);
    output[13] = convert_binary_to_ascii(h0>>8);
    output[14] = convert_binary_to_ascii(h0>>20);
    output[15] = convert_binary_to_ascii(h3>>8);
    output[16] = convert_binary_to_ascii(h3>>20);
    output[17] = convert_binary_to_ascii(h3>>16);
    output[18] = convert_binary_to_ascii(h3>>28);
    output[19] = convert_binary_to_ascii(h3>>24);
    strcpy(&output[20],"-GAMR\r\n");
}
 /*
int main(int argc, char **argv) {

    if (argc < 2) {
        printf("usage: %s 'string'\n", argv[0]);
        return 1;
    }

    char *msg = argv[1];
    size_t len = strlen(msg);

    // benchmark
    // int i;
    // for (i = 0; i < 1000000; i++) {
        md5(msg, len);
    // }

    //var char digest[16] := h0 append h1 append h2 append h3 //(Output is in little-endian)
    uint8_t *p;

    // display result

    p=(uint8_t *)&h0;
    printf("%2.2x%2.2x%2.2x%2.2x", p[0], p[1], p[2], p[3], h0);

    p=(uint8_t *)&h1;
    printf("%2.2x%2.2x%2.2x%2.2x", p[0], p[1], p[2], p[3], h1);

    p=(uint8_t *)&h2;
    printf("%2.2x%2.2x%2.2x%2.2x", p[0], p[1], p[2], p[3], h2);

    p=(uint8_t *)&h3;
    printf("%2.2x%2.2x%2.2x%2.2x", p[0], p[1], p[2], p[3], h3);
    puts("");

    return 0;
}
*/


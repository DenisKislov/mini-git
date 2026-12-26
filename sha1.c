#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h> //для создания файлов (mkdir)
#include <stdint.h>
#include <string.h>

uint32_t bit_shift(uint32_t a, uint32_t x)
{
    uint32_t left_shift = a << x;
    uint32_t right_shift = a >> (32 - x);
    uint32_t result = left_shift | right_shift;
    return result;
}



void SHA1(char *text, char *hash_out)
{
    uint32_t h0 = 0x67452301;
    uint32_t h1 = 0xEFCDAB89;
    uint32_t h2 = 0x98BADCFE;
    uint32_t h3 = 0x10325476;
    uint32_t h4 = 0xC3D2E1F0;

    uint32_t size_text = strlen(text);
    uint32_t new_size_text = ((size_text + 8)/64 + 1)* 64;

    uint8_t *m = (uint8_t*)calloc(new_size_text, 1);
    if (m == NULL)
    {
        printf("Ошибка выделения памяти");
        return;
    }

    memcpy(m, text, size_text);
    m[size_text] = 0x80;

    uint64_t len_bits = (uint64_t)size_text * 8;

    m[new_size_text - 1] = (uint8_t)len_bits;
    m[new_size_text - 2] = (uint8_t)(len_bits >> 8);
    m[new_size_text - 3] = (uint8_t)(len_bits >> 16);
    m[new_size_text - 4] = (uint8_t)(len_bits >> 24);
    m[new_size_text - 5] = (uint8_t)(len_bits >> 32);
    m[new_size_text - 6] = (uint8_t)(len_bits >> 40);
    m[new_size_text - 7] = (uint8_t)(len_bits >> 48);
    m[new_size_text - 8] = (uint8_t)(len_bits >> 56);
   
    for(uint64_t i = 0; i < new_size_text; i = i + 64)
    {
        uint32_t w[80];
        for (uint32_t j = 0; j<16; j++)
        {
        w[j] = (m[i + j*4]<<24) | (m[i + j*4+1]<<16) | (m[i + j*4+2]<<8) | (m[i + j*4+3]);
        }

        for (uint32_t j = 16; j<80; j++)
        {
            w[j] = bit_shift(w[j-3]^w[j-8]^w[j-14]^w[j-16], 1);
        }

        uint32_t a = h0;
        uint32_t b = h1;
        uint32_t c = h2;
        uint32_t d = h3;
        uint32_t e = h4;

        for(uint32_t j = 0; j < 80; j++)
        {
            uint32_t f = 0, k = 0;
            
            if (j < 20)
            {
                k = 0x5A827999;
                f = (b & c) | ((~b) & d);
            }

            else if (j >= 20 && j < 40)
            {
                k = 0x6ED9EBA1;
                f = b ^ c ^ d;
            }

            else if (j >= 40 && j < 60)
            {
                k = 0x8F1BBCDC;
                f = (b & c) | (b & d) | (c & d);
            }

            else if (j >= 60 && j < 80)
            {
                k = 0xCA62C1D6;
                f = b ^ c ^ d;
            }

            uint32_t buf = bit_shift(a, 5) + f + e + k + w[j];
            e = d; 
            d = c;
            c = bit_shift(b, 30);
            b = a;
            a = buf;
        }

        h0 = h0 + a;
        h1 = h1 + b;
        h2 = h2 + c;
        h3 = h3 + d;
        h4 = h4 + e;

    }

    sprintf(hash_out, "%08x%08x%08x%08x%08x", h0, h1, h2, h3, h4);
 
    free(m);
}
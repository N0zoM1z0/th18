#include "Lzss.hpp"
#include <stdlib.h>

namespace th18 {

unsigned char* __fastcall DecompressLzss(const unsigned char* in, int in_size, unsigned char* dest, int out_size)
{
    int i;
    int c;
    int match_length;
    int match_position;
    int bits;
    unsigned int m;
    unsigned char mask = 0x80;
    unsigned int rack = 0;

    if (dest == NULL)
    {
        dest = (unsigned char *)malloc(out_size);
        if (dest == NULL)
        {
            return NULL;
        }
    }
    const unsigned char* p = in;
    unsigned char *out = dest;
    int current_position = 1;
    for (;;)
    {
        // Past the end of the input, the reader sees zeros.
        if (mask == 0x80)
        {
            rack = *p;
            if (p - in >= in_size)
            {
                rack = 0;
            }
            else
            {
                p++;
            }
        }
        bits = rack & mask;
        mask >>= 1;
        if (mask == 0)
        {
            mask = 0x80;
        }
        if (bits)
        {
            m = 0x80;
            bits = 0;
            while (m != 0)
            {
                if (mask == 0x80)
                {
                    rack = *p;
                    if (p - in >= in_size)
                    {
                        rack = 0;
                    }
                    else
                    {
                        p++;
                    }
                }
                if (rack & mask)
                {
                    bits |= m;
                }
                mask >>= 1;
                if (mask == 0)
                {
                    mask = 0x80;
                }
                m >>= 1;
            }
            g_LzssWindow[current_position] = bits;
            *out++ = bits;
            current_position = WrapLzssPosition(current_position + 1);
        }
        else
        {
            m = 0x1000;
            bits = 0;
            while (m != 0)
            {
                if (mask == 0x80)
                {
                    rack = *p;
                    if (p - in >= in_size)
                    {
                        rack = 0;
                    }
                    else
                    {
                        p++;
                    }
                }
                if (rack & mask)
                {
                    bits |= m;
                }
                mask >>= 1;
                if (mask == 0)
                {
                    mask = 0x80;
                }
                m >>= 1;
            }
            match_position = bits;
            if (match_position == 0)
            {
                break;
            }
            m = 8;
            bits = 0;
            while (m != 0)
            {
                if (mask == 0x80)
                {
                    rack = *p;
                    if (p - in >= in_size)
                    {
                        rack = 0;
                    }
                    else
                    {
                        p++;
                    }
                }
                if (rack & mask)
                {
                    bits |= m;
                }
                mask >>= 1;
                if (mask == 0)
                {
                    mask = 0x80;
                }
                m >>= 1;
            }
            match_length = bits + 2;
            for (i = 0; i <= match_length; i++)
            {
                c = g_LzssWindow[WrapLzssPosition(match_position + i)];
                g_LzssWindow[current_position] = c;
                *out++ = c;
                current_position = WrapLzssPosition(current_position + 1);
            }
        }
    }
    while (mask != 0x80)
    {
        mask >>= 1;
        if (mask == 0)
        {
            mask = 0x80;
        }
    }
    return dest;
}

} // namespace th18

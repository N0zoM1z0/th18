#include "Lzss.hpp"
#include <stdlib.h>

namespace th18 {

struct BitReader {
    const unsigned char* begin;
    const unsigned char* next;
    int size;
    unsigned int rack;
    unsigned char mask;

    unsigned int Read(unsigned int bit)
    {
        unsigned int value = 0;
        do {
            if (mask == 0x80) {
                rack = *next;
                if (next - begin < size) {
                    ++next;
                } else {
                    rack = 0;
                }
            }
            if (rack & mask) {
                value |= bit;
            }
            mask >>= 1;
            if (mask == 0) {
                mask = 0x80;
            }
            bit >>= 1;
        } while (bit != 0);
        return value;
    }
};

// 0x0046F840. The original archive decoder trusts the supplied stream.
unsigned char* __fastcall DecompressLzss(const unsigned char* input, int inputSize,
                                        unsigned char* output, int outputSize)
{
    unsigned char mask = 0x80;
    if (output == NULL) {
        output = static_cast<unsigned char*>(malloc(outputSize));
        if (output == NULL) {
            return NULL;
        }
    }
    BitReader reader = {input, input, inputSize, 0, mask};
    unsigned char* out = output;
    int position = 1;
    for (;;) {
        if (reader.Read(1) != 0) {
            unsigned int value = reader.Read(0x80);
            g_LzssWindow[position] = (unsigned char)value;
            *out++ = (unsigned char)value;
            position = WrapLzssPosition(position + 1);
        } else {
            unsigned int matchPosition = reader.Read(0x1000);
            if (matchPosition == 0) {
                return output;
            }
            int matchLength = reader.Read(8) + 2;
            for (int i = 0; i <= matchLength; ++i) {
                unsigned char value = g_LzssWindow[WrapLzssPosition(matchPosition + i)];
                g_LzssWindow[position] = value;
                *out++ = value;
                position = WrapLzssPosition(position + 1);
            }
        }
    }
}

} // namespace th18

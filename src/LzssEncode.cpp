#include "Lzss.hpp"
#include <stdlib.h>

namespace th18 {

static inline void ClearDictionary()
{
    for (int i = 0; i < kLzssWindowSize; ++i) {
        g_LzssWindow[i] = 0;
    }
    for (LzssNode* node = g_LzssTree; node < g_LzssTree + kLzssRoot + 1; ++node) {
        node->parent = 0;
        node->smaller = 0;
        node->larger = 0;
    }
}

// 0x0046F5B0. Encodes the game's original LZSS resource stream.
unsigned char* __fastcall CompressLzss(const unsigned char* input, int inputSize, int* outputSize)
{
    unsigned int rack = 0;
    unsigned char mask = 0x80;
    unsigned char* output = static_cast<unsigned char*>(malloc(inputSize * 2));
    if (output == NULL) {
        return NULL;
    }
    unsigned char* out = output;
    *outputSize = 0;
    ClearDictionary();

    const unsigned char* p = input;
    int position = 1;
    int i;
    for (i = 0; i < kLzssLookahead; ++i) {
        int c = p - input >= inputSize ? -1 : *p++;
        if (c == -1) break;
        g_LzssWindow[position + i] = (unsigned char)c;
    }
    int remaining = i;
    g_LzssTree[kLzssRoot].larger = position;
    g_LzssTree[position].parent = kLzssRoot;
    g_LzssTree[position].larger = 0;
    g_LzssTree[position].smaller = 0;
    int matchLength = 0;
    int matchPosition = 0;
    while (remaining > 0) {
        if (matchLength > remaining) {
            matchLength = remaining;
        }
        int advance;
        if (matchLength < 3) {
            advance = 1;
            rack |= mask;
            mask >>= 1;
            if (!mask) {
                *out++ = (unsigned char)rack;
                mask = 0x80;
                rack = 0;
            }
            unsigned char literal = g_LzssWindow[position];
            for (unsigned int bit = 0x80; bit; bit >>= 1) {
                if (literal & bit) {
                    rack |= mask;
                }
                mask >>= 1;
                if (!mask) {
                    *out++ = (unsigned char)rack;
                    mask = 0x80;
                    rack = 0;
                }
            }
        } else {
            mask >>= 1;
            if (!mask) {
                *out++ = (unsigned char)rack;
                mask = 0x80;
                rack = 0;
            }
            for (unsigned int bit = 0x1000; bit; bit >>= 1) {
                if (matchPosition & bit) {
                    rack |= mask;
                }
                mask >>= 1;
                if (!mask) {
                    *out++ = (unsigned char)rack;
                    mask = 0x80;
                    rack = 0;
                }
            }
            for (unsigned int bit = 8; bit; bit >>= 1) {
                if ((matchLength - 3) & bit) {
                    rack |= mask;
                }
                mask >>= 1;
                if (!mask) {
                    *out++ = (unsigned char)rack;
                    mask = 0x80;
                    rack = 0;
                }
            }
            advance = matchLength;
        }
        while (advance-- != 0) {
            int next = WrapLzssPosition(position + kLzssLookahead);
            RemoveLzssString(next);
            int c = p - input >= inputSize ? -1 : *p++;
            if (c == -1) {
                --remaining;
            } else {
                g_LzssWindow[next] = (unsigned char)c;
            }
            position = WrapLzssPosition(position + 1);
            if (remaining) {
                matchLength = InsertLzssString(position, &matchPosition);
            }
        }
    }
    mask >>= 1;
    if (!mask) {
        *out++ = (unsigned char)rack;
        mask = 0x80;
        rack = 0;
    }
    for (unsigned int bit = 0x1000; bit; bit >>= 1) {
        mask >>= 1;
        if (!mask) {
            *out++ = (unsigned char)rack;
            mask = 0x80;
            rack = 0;
        }
    }
    *outputSize = out - output;
    return output;
}

} // namespace th18

#pragma once

namespace th18 {

enum {
    kLzssWindowSize = 8192,
    kLzssLookahead = 18,
    kLzssRoot = kLzssWindowSize
};

struct LzssNode {
    int parent;
    int smaller;
    int larger;
};

extern LzssNode g_LzssTree[kLzssWindowSize + 1]; // 0x00507650
extern unsigned char g_LzssWindow[kLzssWindowSize]; // 0x0051F660

inline int WrapLzssPosition(int position)
{
    return position & (kLzssWindowSize - 1);
}

int __fastcall InsertLzssString(int position, int* matchPosition); // 0x0046FA30
void __fastcall RemoveLzssString(int position); // 0x0046FC70

unsigned char* __fastcall CompressLzss(const unsigned char* input, int inputSize, int* outputSize); // 0x0046F5B0

unsigned char* __fastcall DecompressLzss(const unsigned char* input, int inputSize,
                                        unsigned char* output, int outputSize); // 0x0046F840

} // namespace th18

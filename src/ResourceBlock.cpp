#include "ArchiveFile.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {

// 0x00401E40
unsigned char* __fastcall DecodeResourceBlock(unsigned char* data, int size,
                                              unsigned char key, unsigned char step,
                                              int block, int limit)
{
    int remainder = size % block;
    int copySize = limit > size ? size : limit;
    unsigned char* temporary = static_cast<unsigned char*>(malloc(copySize));
    if (temporary == NULL) {
        return data;
    }
    if (remainder >= block / 4) {
        remainder = 0;
    }
    int remaining = (size & ~1) - remainder;
    memcpy(temporary, data, copySize);
    unsigned char* out = data;
    unsigned char* in = temporary;
    while (remaining > 0 && limit > 0) {
        if (remaining < block) {
            block = remaining;
        }
        out += block;
        unsigned char* p = out - 1;
        for (int i = (block + 1) / 2; i > 0; --i) {
            *p = *in ^ key;
            p -= 2;
            key += step;
            ++in;
        }
        p = out - 2;
        for (int i = block / 2; i > 0; --i) {
            *p = *in ^ key;
            p -= 2;
            key += step;
            ++in;
        }
        remaining -= block;
        limit -= block;
    }
    free(temporary);
    return data;
}

} // namespace th18

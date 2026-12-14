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
    int tail;
    if (remainder < block / 4) {
        tail = remainder;
    } else {
        tail = 0;
    }
    unsigned char* out = data;
    int copySize = limit > size ? size : limit;
    unsigned char* temporary = static_cast<unsigned char*>(malloc(copySize));
    unsigned char* in = temporary;
    if (temporary == NULL) {
        return data;
    }
    int remaining = (size & ~1) - tail;
    memcpy(temporary, data, copySize);
    while (remaining > 0 && limit > 0) {
        if (remaining < block) {
            block = remaining;
        }
        unsigned char* end = out + block;
        out = end;
        unsigned char* p = end - 1;
        for (int i = (block + 1) / 2; i > 0; --i) {
            *p = *in ^ key;
            p -= 2;
            key += step;
            ++in;
        }
        p = end - 2;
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

// 0x00401F50
unsigned char* __fastcall EncodeResourceBlock(unsigned char* data, int size,
                                              unsigned char key, unsigned char step,
                                              int block, int limit)
{
    int remainder = size % block;
    int tail;
    if (remainder < block / 4) {
        tail = remainder;
    } else {
        tail = 0;
    }
    unsigned char* out = data;
    int copySize = limit > size ? size : limit;
    unsigned char* temporary = static_cast<unsigned char*>(malloc(copySize));
    unsigned char* in = temporary;
    if (temporary == NULL) {
        return data;
    }
    int remaining = (size & ~1) - tail;
    memcpy(temporary, data, copySize);
    while (remaining > 0 && limit > 0) {
        if (remaining < block) {
            block = remaining;
        }
        unsigned char* end = in + block;
        in = end;
        unsigned char* p = end - 1;
        for (int i = (block + 1) / 2; i > 0; --i) {
            *out = *p ^ key;
            p -= 2;
            key += step;
            ++out;
        }
        p = end - 2;
        for (int i = block / 2; i > 0; --i) {
            *out = *p ^ key;
            p -= 2;
            key += step;
            ++out;
        }
        remaining -= block;
        limit -= block;
    }
    free(temporary);
    return data;
}

} // namespace th18

#include "ArchiveFile.hpp"
#include "Lzss.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {

// A format-specific table of byte-transform parameters.
struct ArchiveBlockFormat {
    unsigned char key;
    unsigned char step;
    unsigned short reserved;
    int block;
    int limit;
};
extern ArchiveBlockFormat g_ArchiveBlockFormats[8]; // 0x004C5360

// 0x0046F150
char* __stdcall DuplicateArchiveString(const char* text)
{
    char* copy = static_cast<char*>(malloc(strlen(text) + 1));
    if (copy != NULL) {
        strcpy(copy, text);
    }
    return copy;
}

// 0x0046F1A0
ArchiveEntry::~ArchiveEntry()
{
    if (name != NULL) {
        free(name);
        name = NULL;
    }
}

// 0x0046EC50
void Archive::Close()
{
    if (path != NULL) {
        ArchiveLog("info : %s close arcfile\r\n", path);
        if (path != NULL) {
            free(path);
        }
    }
    path = NULL;
    delete[] entries;
    entries = NULL;
    if (file != NULL) {
        delete file;
    }
    file = NULL;
    count = 0;
}

// 0x0046ED10
unsigned char* Archive::ReadEntry(const char* name, unsigned char* destination)
{
    unsigned char* buffer = NULL;
    if (file == NULL) {
        return NULL;
    }
    ArchiveEntry* entry = entries;
    if (entry != NULL) {
        for (int i = count; i > 0; --i, ++entry) {
            if (_stricmp(name, entry->name) == 0) {
                goto found;
            }
        }
    }
    ArchiveLog("info : %s error\r\n", path);
    return NULL;

found:
    unsigned int packedSize = entry[1].offset - entry->offset;
    unsigned int size = entry->size;
    if (packedSize == size && destination != NULL) {
        buffer = destination;
    } else {
        buffer = static_cast<unsigned char*>(malloc(packedSize));
        if (buffer == NULL) {
            goto fail;
        }
    }
    if (file->Seek(entry->offset, FILE_BEGIN) && file->Read(buffer, packedSize) != 0) {
        const char* p = entry->name;
        int length = (int)strlen(p);
        unsigned char sum = 0;
        for (int i = length; i != 0; --i) {
            sum += *p++;
        }
        ArchiveBlockFormat* format = &g_ArchiveBlockFormats[sum & 7];
        DecodeResourceBlock(buffer, packedSize, format->key, format->step, format->block, format->limit);
        unsigned char* result;
        if (packedSize != size) {
            result = DecompressLzss(buffer, packedSize, destination, size);
        } else {
            result = buffer;
        }
        // Preserve original ownership behavior; callers require the
        // original trusted archive contract.
        if (buffer != destination && buffer != NULL) {
            free(buffer);
        }
        return result;
    }

fail:
    ArchiveLog("info : %s error\r\n", path);
    if (buffer != NULL) {
        free(buffer);
    }
    return NULL;
}

} // namespace th18

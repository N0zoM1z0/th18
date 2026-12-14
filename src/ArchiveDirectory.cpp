#include "ArchiveFile.hpp"
#include "Lzss.hpp"
#include <stdlib.h>
#include <string.h>

namespace th18 {

struct ArchiveHeader {
    unsigned int magic;
    unsigned int unpackedSize;
    unsigned int packedSize;
    unsigned int count;
};

static inline ArchiveEntry* ParseDirectory(unsigned char* data, int count, unsigned int endOffset)
{
    ArchiveEntry* entries = new ArchiveEntry[count + 1];
    if (entries == NULL) {
        return NULL;
    }
    unsigned char* cursor = data;
    for (int i = 0; i < count; ++i) {
        const char* sourceName = reinterpret_cast<const char*>(cursor);
        char* name = static_cast<char*>(malloc(strlen(sourceName) + 1));
        if (name != NULL) {
            strcpy(name, sourceName);
        }
        entries[i].name = name;
        int length = (int)strlen(sourceName) + 1;
        if (length % 4 != 0) {
            length += 4 - length % 4;
        }
        cursor += length;
        const unsigned int* fields = reinterpret_cast<const unsigned int*>(cursor);
        entries[i].offset = fields[0];
        entries[i].size = fields[1];
        entries[i].reserved = fields[2];
        cursor += 12;
    }
    entries[count].offset = endOffset;
    entries[count].size = 0;
    return entries;
}

// THA1 directory data is interpreted only after the original format's
// header and decompression checks. As in the game, it trusts its archive.
bool __stdcall ReadArchiveDirectory(const char*)
{
    ArchiveHeader header;
    unsigned char* unpacked = NULL;

    if (g_Archive.file == NULL) {
        return false;
    }
    if (g_Archive.file->Open("th18.dat", "r")) {
        if (g_Archive.file->Read(&header, sizeof(header)) != 0) {
            DecodeResourceBlock(reinterpret_cast<unsigned char*>(&header),
                                sizeof(header), 0x1b, 0x37, sizeof(header), sizeof(header));
            if (header.magic == 0x31414854) {
                g_Archive.count = header.count - 135792468;
                header.unpackedSize -= 123456789;
                header.packedSize -= 987654321;
                unsigned int endOffset = g_Archive.file->Size() - header.packedSize;
                g_Archive.file->Seek(endOffset, FILE_BEGIN);
                unsigned int packedSize = header.packedSize;
                unsigned char* packed = static_cast<unsigned char*>(malloc(packedSize));
                if (packed != NULL) {
                    if (g_Archive.file->Read(packed, packedSize) != 0) {
                        DecodeResourceBlock(packed, packedSize, 0x3e, 0x9b, 0x80, packedSize);
                        unpacked = DecompressLzss(packed, packedSize, NULL, header.unpackedSize);
                        if (unpacked != NULL) {
                            g_Archive.entries = ParseDirectory(unpacked, g_Archive.count, endOffset);
                            if (g_Archive.entries != NULL) {
                                free(packed);
                                free(unpacked);
                                return true;
                            }
                        }
                    }
                    free(packed);
                    if (unpacked != NULL) {
                        free(unpacked);
                    }
                }
            }
        }
    }
    if (g_Archive.file != NULL) {
        delete g_Archive.file;
    }
    g_Archive.file = NULL;
    return false;
}

} // namespace th18

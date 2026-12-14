#pragma once

#include <windows.h>

namespace th18 {

namespace Pbg {

// Virtual order confirmed by archive read and directory call sites.
class IFile {
public:
    virtual bool Open(const char* path, const char* mode) = 0;
    virtual void Close() = 0;
    virtual unsigned int Read(void* buffer, unsigned int size) = 0;
    virtual bool Write(const void* buffer, unsigned int size) = 0;
    virtual unsigned int Tell() = 0;
    virtual unsigned int Size() = 0;
    virtual bool Seek(unsigned int offset, unsigned int origin) = 0;
    virtual ~IFile() {}
};

class File : public IFile {
public:
    HANDLE handle;
    DWORD access;

    File() : handle(INVALID_HANDLE_VALUE), access(0) {}
    virtual ~File() { Close(); }
    bool Open(const char* path, const char* mode);
    void Close();
    unsigned int Read(void* buffer, unsigned int size);
    bool Write(const void* buffer, unsigned int size);
    unsigned int Tell();
    unsigned int Size();
    bool Seek(unsigned int offset, unsigned int origin);
    virtual void* ReadWhole(unsigned int maxSize);
};

static_assert(sizeof(File) == 12, "Archive file object extent");

} // namespace Pbg

struct ArchiveEntry {
    char* name;
    unsigned int offset;
    unsigned int size;
    unsigned int reserved;

    ArchiveEntry() : name(0) {}
    ~ArchiveEntry();
};
static_assert(sizeof(ArchiveEntry) == 16, "Archive entry extent");

struct Archive {
    ArchiveEntry* entries;
    int count;
    char* path;
    Pbg::IFile* file;

    void Close(); // 0x0046EC50
    unsigned char* ReadEntry(const char* name, unsigned char* destination); // 0x0046ED10
};
unsigned char* __fastcall ReadGameFile(const char* path, unsigned int* size, int fromDisk); // 0x00402060
extern Archive g_Archive; // 0x005217C0
bool __stdcall ReadArchiveDirectory(const char* unused); // 0x0046EE90
bool __stdcall OpenGameArchive(const char* unused); // 0x0046EB80

char* __stdcall DuplicateArchiveString(const char* text); // 0x0046F150
void ArchiveLog(const char* format, ...); // 0x0046F1D0
unsigned char* __fastcall DecodeResourceBlock(unsigned char* data, int size, unsigned char key, unsigned char step, int block, int limit); // 0x00401E40

unsigned char* __fastcall EncodeResourceBlock(unsigned char* data, int size, unsigned char key, unsigned char step, int block, int limit); // 0x00401F50

} // namespace th18

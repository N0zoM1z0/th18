// The single global Win32 file stream used for replays and score files.
//
// Opening a stream enters kFileStreamLock and keeps it held; closing the
// stream releases it. Names are provisional.
#pragma once

#include <windows.h>

namespace th18 {

extern HANDLE g_FileStreamHandle; // 0x004CA96C, initially INVALID_HANDLE_VALUE

int __fastcall WriteFileBuffer(const char* path, const void* data, DWORD size); // 0x004022A0
void* __fastcall ReadFileStream(DWORD size); // 0x004024A0
int FileExists(const char* path); // 0x00402220
int OpenFileStream(const char* path); // 0x004023E0
int CloseFileStream(); // 0x00402500

} // namespace th18

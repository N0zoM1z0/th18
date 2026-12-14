#include "ArchiveFile.hpp"

namespace th18 {

// 0x0046EB80
bool __stdcall OpenGameArchive(const char*)
{
    char directory[512];
    g_Archive.Close();
    GetCurrentDirectoryA(sizeof(directory), directory);
    ArchiveLog("info : CurrentDirectory %s \r\n", directory);
    g_Archive.file = new Pbg::File;
    if (ReadArchiveDirectory("th18.dat")) {
        g_Archive.path = DuplicateArchiveString("th18.dat");
        if (g_Archive.path != NULL) {
            g_Archive.file->Open(g_Archive.path, "r");
            return true;
        }
    }
    g_Archive.Close();
    return false;
}

} // namespace th18

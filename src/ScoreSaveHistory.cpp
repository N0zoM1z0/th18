#include "ScoreFile.hpp"
#include <string.h>

namespace th18 {

int __stdcall WriteScoreImage(const char* path, void* image); // 0x00463B30

int SaveCardHistory()
{
    ScoreData* score = g_ScoreData;
    int result = WriteScoreImage("scoreth18bak.dat", score->backupHeader);
    result |= WriteScoreImage("scoreth18.dat", score);
    memcpy(score->backupCharacters, score->characters, sizeof(score->characters));
    score->backupStatus = score->status;
    return result;
}

} // namespace th18

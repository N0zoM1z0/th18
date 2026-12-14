#include "GameThread.hpp"
#include "Replay.hpp"

namespace th18 {

void __stdcall SetChapter(int chapter)
{
    GameThread* game = g_GameThread;
    g_GameState.run.chapter = chapter;
    game->chapter = chapter;
}

} // namespace th18

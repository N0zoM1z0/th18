#include "Replay.hpp"

namespace th18 {

int GameState::GetChapter() const
{
    return run.chapter;
}

void GameRunState::AddCounter8C(int delta)
{
    unknown08C += delta;
}

void GameRunState::AddCounter90(int delta)
{
    unknown090 += delta;
}

} // namespace th18

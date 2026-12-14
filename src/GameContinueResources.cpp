#include "GameRunState.hpp"
#include "Replay.hpp"
#include "Gui.hpp"

namespace th18 {

void GameRunState::SetPower(int amount)
{
    power = amount;
    if (amount > unknown060) {
        power = unknown060;
    } else if (amount < powerPerLevel) {
        power = powerPerLevel;
    }
}

void GameRunState::SetBombs(int count)
{
    bombs = count;
    if (count < 0) {
        bombs = 0;
        count = 0;
    }
    if (count > bombCapacity) bombs = bombCapacity;
    if (g_Gui) {
        g_Gui->UpdateBombs(g_GameState.run.bombs, g_GameState.run.bombFragments,
                          g_GameState.run.bombCapacity);
    }
}

int GameRunState::AddPower(int amount)
{
    if (power >= unknown060) return 0;
    power += amount;
    if (power > unknown060) {
        Gui* gui = g_Gui;
        power = unknown060;
        DeleteAnm(gui->notice.value);
        gui->notice.value = 0;
        gui->notice = gui->frontAnm->CreateScript(0x33, -1, NULL);
    }
    return (power - amount) / powerPerLevel != power / powerPerLevel;
}

} // namespace th18

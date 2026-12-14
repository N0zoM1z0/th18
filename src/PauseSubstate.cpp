#include "GameThread.hpp"

namespace th18 {

void PauseController::SetSubstate(int state)
{
    substate = state;
    stateTime.Reset();
}

} // namespace th18

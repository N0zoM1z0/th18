#include "GameThread.hpp"

namespace th18 {

void PauseController::SetState(int state)
{
    previousState = paused;
    paused = state;
    substate = 0;
    stateTime.Reset();
    selectionTime.Reset();
    commandCursor.disabledCount = 0;
}

} // namespace th18

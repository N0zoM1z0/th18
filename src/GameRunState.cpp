#include "GameRunState.hpp"

namespace th18 {

// 0x00417A60: the scalar members copy normally, while timer assignment
// restarts the destination counters at the source's integer frame.
GameRunState& GameRunState::operator=(const GameRunState& other) = default;

} // namespace th18

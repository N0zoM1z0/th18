#include "LaserBeam.hpp"

namespace th18 {

// 0x004527D0
int LaserBeamInf::Initialize(const LaserBeamParameters* input)
{
    parameters = *input;
    position = parameters.startPosition;
    hitLength = parameters.length;
    angle = parameters.angle;
    color = parameters.color;
    state = 3;
    kind = 3;
    id = parameters.id;
    for (int i = 0; i < 512; ++i) {
        lengthHistory[i] = hitLength;
    }
    width = 1.0f;
    historyIndex = 0;
    vm.Reset();
    vm.anchorFlags.blendMode = 1;
    return 0;
}

} // namespace th18

#include "AnmVm.hpp"
#include <string.h>

namespace th18 {

// 0x0041B430
void AnmVm::Reset()
{
    Vec3 savedPosition = inheritedPosition;
    int savedLayer = renderMode;
    unsigned int savedPoolIndex = poolIndex;
    memset(this, 0, sizeof(*this));
    poolIndex = savedPoolIndex;
    renderMode = savedLayer;
    inheritedPosition = savedPosition;

    anchorFlagsLow = 7;
    scale.x = 1.0f;
    scale.y = 1.0f;
    secondaryScale.x = 1.0f;
    secondaryScale.y = 1.0f;
    uvScale.x = 1.0f;
    uvScale.y = 1.0f;
    color.packed = 0xffffffff;
    D3DXMatrixIdentity(&spriteMatrix);
    scriptTime.Clear();
    elapsedTime.Clear();
    positionInterpolation.duration = 0;
    colorInterpolation.duration = 0;
    alphaInterpolation.duration = 0;
    rotationInterpolation.duration = 0;
    scaleInterpolation.duration = 0;
    secondaryScaleInterpolation.duration = 0;
    uvScaleInterpolation.duration = 0;
    secondaryColorInterpolation.duration = 0;
    secondaryAlphaInterpolation.duration = 0;
    uScrollInterpolation.duration = 0;
    vScrollInterpolation.duration = 0;
    renderFlags.freezesAfterFirstRun = 0;
    renderFlags.freezesWithWorld = 1;
    randomScaleOne = 1.0f;
    randomScalePi = 3.1415927f;
    textureCycles = 0x10000;
    transformParent = NULL;
    parent = NULL;
    globalNode.Init(this);
    parentNode.Init(this);
    childList.Init(this);
    deleteNode.Init(this);
}

} // namespace th18

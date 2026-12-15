#include "AnmVm.hpp"

namespace th18 {

// 0x0047C750
__declspec(noinline) void AnmVm::UpdateInterpolators()
{
    if (positionInterpolation.duration != 0) {
        if (!anchorFlags.interpolatePositionOffset) {
            position = positionInterpolation.Step();
        } else {
            positionOffset = positionInterpolation.Step();
        }
    }
    if (colorInterpolation.duration != 0) {
        const Int3 rgb = colorInterpolation.Step();
        color.red = (unsigned char)rgb.z;
        color.green = (unsigned char)rgb.y;
        color.blue = (unsigned char)rgb.x;
    }
    if (alphaInterpolation.duration != 0) {
        color.alpha = (unsigned char)alphaInterpolation.Step();
    }
    if (scaleInterpolation.duration != 0) {
        const Vec2 next = scaleInterpolation.Step();
        anchorFlags.scaleDirty = 1;
        scale = next;
    }
    if (secondaryScaleInterpolation.duration != 0) {
        const Vec2 next = secondaryScaleInterpolation.Step();
        anchorFlags.scaleDirty = 1;
        secondaryScale = next;
    }
    if (uvScaleInterpolation.duration != 0) {
        const Vec2 next = uvScaleInterpolation.Step();
        anchorFlags.uvScaleDirty = 1;
        uvScale = next;
    }
    if (rotationInterpolation.duration != 0) {
        rotation = rotationInterpolation.Step();
        anchorFlags.rotationDirty = 1;
    }
    if (angleInterpolation.duration != 0) {
        const float next = angleInterpolation.Step().value;
        anchorFlags.rotationDirty = 1;
        rotation.z = next;
    }
    if (secondaryColorInterpolation.duration != 0) {
        const Int3 rgb = secondaryColorInterpolation.Step();
        secondaryColor.red = (unsigned char)rgb.z;
        secondaryColor.green = (unsigned char)rgb.y;
        secondaryColor.blue = (unsigned char)rgb.x;
    }
    if (secondaryAlphaInterpolation.duration != 0) {
        secondaryColor.alpha = (unsigned char)secondaryAlphaInterpolation.Step();
    }
    if (uScrollInterpolation.duration != 0) {
        uvScrollVelocity.x = uScrollInterpolation.Step();
    }
    if (vScrollInterpolation.duration != 0) {
        uvScrollVelocity.y = vScrollInterpolation.Step();
    }
}

} // namespace th18

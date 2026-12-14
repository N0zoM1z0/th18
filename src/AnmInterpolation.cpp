#include "AnmVm.hpp"

namespace th18 {

// 0x0047C750
void AnmVm::UpdateInterpolators()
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
        scale = scaleInterpolation.Step();
        anchorFlags.scaleDirty = 1;
    }
    if (secondaryScaleInterpolation.duration != 0) {
        secondaryScale = secondaryScaleInterpolation.Step();
        anchorFlags.scaleDirty = 1;
    }
    if (uvScaleInterpolation.duration != 0) {
        uvScale = uvScaleInterpolation.Step();
        anchorFlags.uvScaleDirty = 1;
    }
    if (rotationInterpolation.duration != 0) {
        rotation = rotationInterpolation.Step();
        anchorFlags.rotationDirty = 1;
    }
    if (angleInterpolation.duration != 0) {
        rotation.z = angleInterpolation.Step().value;
        anchorFlags.rotationDirty = 1;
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

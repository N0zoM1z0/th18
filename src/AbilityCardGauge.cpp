#include "AbilityCards.hpp"
#include "CollisionGeometry.hpp"

namespace th18 {

// 0x00408890
void AbilityCardManager::UpdateGauge(AnmId root, int fillScript, int overlayScript, AbilityCard* card, int move)
{
    AnmVm* fill = root.FindChild(fillScript, 0);
    AnmVm* overlay = root.FindChild(overlayScript, 0);
    float one = 1.0f;
    float progress = one - card->cooldown / (float)card->cooldownDuration;
    if (card->IsReady()) {
        progress = one;
        fill->color.red = 255;
        fill->color.green = fill->color.blue = (unsigned char)((selectionTime.current % 4 < 3) - 1);
        InterruptAnm(root.value, 2);
    } else if (card->cooldownState == 0) {
        InterruptAnm(root.value, 2);
        fill->color.green = 255;
        fill->color.red = 64;
        fill->color.blue = 64;
    } else {
        InterruptAnm(root.value, 3);
        fill->color.red = fill->color.blue = (unsigned char)(int)(progress * 64.0f + 0.0f);
        fill->color.green = (unsigned char)(int)(progress * 64.0f + 128.0f);
    }
    if (move != 0) {
        float angle = fill->GetRotation()->z;
        float distance = (one - progress) * 40.0f;
        float sine = Sin(angle);
        float cosine = Cos(angle);
        Vec3 position = {cosine * 0.0f - distance * sine, distance * cosine + sine * 0.0f, 0.0f};
        fill->position = position;
        overlay->position = position;
    }
    fill->anchorFlags.scaleDirty = 1;
    fill->anchorFlags.uvScaleDirty = 1;
    fill->uvScale.y = progress;
    fill->scale.y = progress;
    fill->uvScroll.y = 0.625f - progress * 0.625f;
    overlay->anchorFlags.scaleDirty = 1;
    overlay->anchorFlags.uvScaleDirty = 1;
    overlay->uvScale.y = progress;
    overlay->scale.y = progress;
    overlay->uvScroll.y = 0.625f - progress * 0.625f;
}

} // namespace th18

#include "AnmRenderContext.hpp"
#include <math.h>

namespace th18 {

extern int g_RenderOriginX;
extern int g_RenderOriginY;

namespace {

__forceinline unsigned char Modulate(unsigned char value, unsigned char multiplier)
{
    unsigned int result = (unsigned int)value * multiplier >> 7;
    return (unsigned char)(result > 255 ? 255 : result);
}

__forceinline AnmVm::Color ApplyTint(AnmVm::Color color, AnmVm::Color tint)
{
    color.red = Modulate(color.red, tint.red);
    color.green = Modulate(color.green, tint.green);
    color.blue = Modulate(color.blue, tint.blue);
    color.alpha = Modulate(color.alpha, tint.alpha);
    return color;
}

__forceinline AnmVm::Color BlendFog(AnmVm::Color color, const AnmRenderContext& camera, float factor, bool gradient)
{
    color.blue -= (int)((float)((int)color.blue - (int)camera.fogBlue) * factor);
    color.green -= (int)((float)((int)color.green - (int)camera.fogGreen) * factor);
    color.red -= (int)((float)((int)color.red - (int)camera.fogRed) * factor);
    color.alpha = (unsigned char)(color.alpha *
        (gradient ? 1.0f - factor : 1.0f - factor * factor * factor));
    return color;
}

} // namespace

int AnmManager::DrawProjectedFogQuad(AnmVm* vm)
{
    if (CalculateProjectedQuad(vm) != 0) return -1;

    AnmRenderContext* camera = g_AnmRenderContext;
    float start = camera->fogStart;
    float range = start - camera->fogEnd;
    float x = vm->inheritedPosition.x + vm->position.x + vm->positionOffset.x - camera->cameraPosition.x;
    float y = vm->inheritedPosition.y + vm->position.y + vm->positionOffset.y - camera->cameraPosition.y;
    float z = vm->inheritedPosition.z + vm->position.z + vm->positionOffset.z - camera->cameraPosition.z;
    if (vm->renderFlags.coordinateMode && !vm->parent) {
        x += (float)g_RenderOriginX * 0.5f;
        y += ((float)g_RenderOriginY - 448.0f) * 0.5f;
    }
    float distance = (float)sqrt((double)(y * y + x * x + z * z));

    unsigned int mode = (vm->anchorFlagsRaw >> 17) & 7;
    switch (mode) {
    case 0:
    case 1: {
        AnmVm::Color color = mode == 0 ? vm->color : vm->secondaryColor;
        if (tintEnabled) color = ApplyTint(color, tint);
        if (start < distance) {
            float factor = (start - distance) / range;
            if (factor >= 1.0f) return -1;
            color = BlendFog(color, *camera, factor, false);
        }
        g_AnmQuad[0].diffuse = color.packed;
        if (vm->renderFlagsRaw & 0x40000000) {
            if (distance <= vm->unknown540) return -1;
            if (distance < vm->unknown53C) {
                color.alpha = (unsigned char)((1.0f - (vm->unknown53C - distance) /
                    (vm->unknown53C - vm->unknown540)) * color.alpha);
                g_AnmQuad[0].diffuse = color.packed;
            }
        }
        g_AnmQuad[1].diffuse = g_AnmQuad[2].diffuse = g_AnmQuad[3].diffuse = color.packed;
        break;
    }
    case 2:
    case 3: {
        AnmVm::Color first = vm->color;
        AnmVm::Color second = vm->secondaryColor;
        if (tintEnabled) {
            first = ApplyTint(first, tint);
            second = ApplyTint(second, tint);
            camera = g_AnmRenderContext;
        }
        if (start < distance) {
            float factor = (start - distance) / range;
            if (factor >= 1.0f) return -1;
            first = BlendFog(first, *camera, factor, true);
            second = BlendFog(second, *camera, factor, true);
        }
        g_AnmQuad[0].diffuse = first.packed;
        g_AnmQuad[3].diffuse = second.packed;
        if ((vm->anchorFlagsRaw & 0xe0000) == 0x40000) {
            g_AnmQuad[1].diffuse = second.packed;
            g_AnmQuad[2].diffuse = first.packed;
        } else {
            g_AnmQuad[1].diffuse = first.packed;
            g_AnmQuad[2].diffuse = second.packed;
        }
        return SubmitQuad(vm, 2);
    }
    case 4: {
        AnmVm::Color color = vm->color;
        color.red = (unsigned int)color.red * vm->secondaryColor.red / 255;
        color.green = (unsigned int)color.green * vm->secondaryColor.green / 255;
        color.blue = (unsigned int)color.blue * vm->secondaryColor.blue / 255;
        color.alpha = (unsigned int)color.alpha * vm->secondaryColor.alpha / 255;
        if (tintEnabled) color = ApplyTint(color, tint);
        if (distance > start) {
            float factor = (start - distance) / range;
            if (factor >= 1.0f) return -1;
            color = BlendFog(color, *camera, factor, false);
        }
        g_AnmQuad[0].diffuse = g_AnmQuad[1].diffuse = g_AnmQuad[2].diffuse = g_AnmQuad[3].diffuse = color.packed;
        break;
    }
    }
    return SubmitQuad(vm, 2);
}

} // namespace th18

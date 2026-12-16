#include "AnmRenderContext.hpp"
#include "Supervisor.hpp"
#include <math.h>

namespace th18 {

namespace {

inline unsigned char MultiplyChannel(unsigned char channel, unsigned char multiplier)
{
    unsigned int product = (unsigned int)channel * multiplier >> 7;
    return (unsigned char)(product > 255 ? 255 : product);
}

inline AnmVm::Color MultiplyColor(AnmVm::Color color, AnmVm::Color multiplier)
{
    color.red = MultiplyChannel(color.red, multiplier.red);
    color.green = MultiplyChannel(color.green, multiplier.green);
    color.blue = MultiplyChannel(color.blue, multiplier.blue);
    color.alpha = MultiplyChannel(color.alpha, multiplier.alpha);
    return color;
}

inline AnmVm::Color CombineColors(AnmVm::Color first, const AnmVm::Color& second)
{
    first.red = (unsigned int)first.red * second.red / 255;
    first.green = (unsigned int)first.green * second.green / 255;
    first.blue = (unsigned int)first.blue * second.blue / 255;
    first.alpha = (unsigned int)first.alpha * second.alpha / 255;
    return first;
}

inline float Min(float a, float b) { return a < b ? a : b; }
inline float Max(float a, float b) { return a > b ? a : b; }

// The original uses the current floating-point rounding mode (frndint)
// rather than truncation or half-away-from-zero rounding.
inline float SnapPixel(float value)
{
    return (float)(nearbyint((double)value) - 0.5);
}

} // namespace

int AnmManager::SubmitQuad(AnmVm* vm, unsigned int flags)
{
    float x0 = g_AnmQuad[0].x, y0 = g_AnmQuad[0].y;
    float x1 = g_AnmQuad[1].x, y1 = g_AnmQuad[1].y;
    float x2 = g_AnmQuad[2].x, y2 = g_AnmQuad[2].y;
    float x3 = g_AnmQuad[3].x, y3 = g_AnmQuad[3].y;

    x0 += drawOffset.x;
    g_AnmQuad[0].x = x0;
    y0 += drawOffset.y;
    g_AnmQuad[0].y = y0;
    x1 += drawOffset.x;
    g_AnmQuad[1].x = x1;
    y1 += drawOffset.y;
    g_AnmQuad[1].y = y1;
    x2 += drawOffset.x;
    g_AnmQuad[2].x = x2;
    y2 += drawOffset.y;
    g_AnmQuad[2].y = y2;
    x3 += drawOffset.x;
    g_AnmQuad[3].x = x3;
    y3 += drawOffset.y;
    g_AnmQuad[3].y = y3;

    x0 += viewportOffset.x;
    g_AnmQuad[0].x = x0;
    y0 = viewportOffset.y + y0;
    g_AnmQuad[0].y = y0;
    x1 += viewportOffset.x;
    g_AnmQuad[1].x = x1;
    y1 = viewportOffset.y + y1;
    g_AnmQuad[1].y = y1;
    x2 += viewportOffset.x;
    g_AnmQuad[2].x = x2;
    y2 = viewportOffset.y + y2;
    g_AnmQuad[2].y = y2;
    x3 += viewportOffset.x;
    g_AnmQuad[3].x = x3;
    y3 = viewportOffset.y + y3;
    g_AnmQuad[3].y = y3;

    if (flags & 1) {
        float left = SnapPixel(g_AnmQuad[0].x);
        float right = SnapPixel(g_AnmQuad[1].x);
        float top = SnapPixel(g_AnmQuad[0].y);
        float bottom = SnapPixel(g_AnmQuad[2].y);
        g_AnmQuad[2].y = bottom;
        g_AnmQuad[3].y = bottom;
        g_AnmQuad[0].y = top;
        g_AnmQuad[1].y = top;
        g_AnmQuad[1].x = right;
        g_AnmQuad[3].x = right;
        g_AnmQuad[0].x = left;
        g_AnmQuad[2].x = left;
    }
    for (int i = 0; i < 4; ++i) {
        vm->drawnCorners[i].x = g_AnmQuad[i].x;
        vm->drawnCorners[i].y = g_AnmQuad[i].y;
        vm->drawnCorners[i].z = g_AnmQuad[i].z;
    }

    const float clipX0 = g_AnmQuad[0].x;
    const float clipX2 = g_AnmQuad[2].x;
    g_AnmQuad[0].u = vm->spriteUvs[0].x + vm->uvScroll.x;
    const float firstV = vm->spriteUvs[0].y + vm->uvScroll.y;
    const D3DVIEWPORT9& viewport = g_AnmRenderContext->viewport;
    const float clipX3 = g_AnmQuad[3].x;
    g_AnmQuad[0].v = firstV;
    g_AnmQuad[1].u = (vm->spriteUvs[1].x - vm->spriteUvs[0].x) * vm->uvScale.x
                    + (vm->spriteUvs[0].x + vm->uvScroll.x);
    g_AnmQuad[1].v = vm->spriteUvs[1].y + vm->uvScroll.y;
    g_AnmQuad[2].u = vm->spriteUvs[2].x + vm->uvScroll.x;
    g_AnmQuad[2].v = (vm->spriteUvs[2].y - vm->spriteUvs[0].y) * vm->uvScale.y
                    + (vm->spriteUvs[0].y + vm->uvScroll.y);
    g_AnmQuad[3].u = (vm->spriteUvs[3].x - vm->spriteUvs[2].x) * vm->uvScale.x
                    + (vm->spriteUvs[2].x + vm->uvScroll.x);
    g_AnmQuad[3].v = (vm->spriteUvs[3].y - vm->spriteUvs[1].y) * vm->uvScale.y
                    + (vm->spriteUvs[1].y + vm->uvScroll.y);

    if (Max(clipX3, Max(clipX2, Max(clipX0, g_AnmQuad[1].x))) < (float)viewport.X) {
        return 0;
    }
    const float clipY0 = g_AnmQuad[0].y;
    const float clipY2 = g_AnmQuad[2].y;
    const unsigned int viewportY = viewport.Y;
    const float clipY3 = g_AnmQuad[3].y;
    if (Max(clipY3, Max(clipY2, Max(clipY0, g_AnmQuad[1].y))) < (float)viewportY) {
        return 0;
    }
    if (Min(clipX3, Min(clipX2, Min(clipX0, g_AnmQuad[1].x))) > (float)(viewport.X + viewport.Width)) {
        return 0;
    }
    if (Min(clipY3, Min(clipY2, Min(clipY0, g_AnmQuad[1].y))) > (float)(viewportY + viewport.Height)) {
        return 0;
    }

    int textureId = g_AnmManager->loaded[vm->spriteAnmSlot]->sprites[vm->spriteId].textureId;
    if (boundTextureId != textureId) {
        boundTextureId = textureId;
        FlushSprites();
        const int currentTexture = boundTextureId;
        IDirect3DDevice9* device = g_Supervisor.device;
        device->SetTexture(0, loaded[currentTexture >> 8]->textures[currentTexture & 0xff].texture);
    }
    if (vertexMode != 1) {
        FlushSprites();
        vertexMode = 1;
    }

    if (!(flags & 2)) {
        unsigned int colorMode = (vm->anchorFlagsRaw >> 17) & 7;
        D3DCOLOR diffuse;
        switch (colorMode) {
        case 0:
        case 1: {
            AnmVm::Color color = colorMode == 0 ? vm->color : vm->secondaryColor;
            if ((vm->renderFlagsRaw & 0x08000000) && vm->parent) {
                color = MultiplyColor(color, vm->parent->composedColor);
            }
            vm->composedColor = color;
            if (tintEnabled) {
                color = MultiplyColor(color, tint);
            }
            diffuse = color.packed;
            goto PaintUniformQuad;
        }
        case 2:
        case 3: {
            AnmVm::Color top = vm->color;
            AnmVm::Color bottom = vm->secondaryColor;
            if (tintEnabled) {
                top = MultiplyColor(top, tint);
                bottom = MultiplyColor(bottom, tint);
            }
            g_AnmQuad[0].diffuse = top.packed;
            g_AnmQuad[3].diffuse = bottom.packed;
            if (colorMode == 2) {
                g_AnmQuad[1].diffuse = bottom.packed;
                diffuse = top.packed;
                goto PaintLastCorner;
            } else {
                g_AnmQuad[1].diffuse = top.packed;
                g_AnmQuad[2].diffuse = bottom.packed;
            }
            break;
        }
        case 4: {
            AnmVm::Color color = CombineColors(vm->color, vm->secondaryColor);
            if ((vm->renderFlagsRaw & 0x08000000) && vm->parent) {
                color = MultiplyColor(color, vm->parent->composedColor);
            }
            vm->composedColor = color;
            if (tintEnabled) {
                color = MultiplyColor(color, tint);
            }
            diffuse = color.packed;
        }
        PaintUniformQuad:
            g_AnmQuad[0].diffuse = diffuse;
            g_AnmQuad[1].diffuse = diffuse;
            g_AnmQuad[3].diffuse = diffuse;
        PaintLastCorner:
            g_AnmQuad[2].diffuse = diffuse;
            break;
        }
    }

    ApplyRenderState(vm);
    QueueSprite(g_AnmQuad);
    return 0;
}

} // namespace th18

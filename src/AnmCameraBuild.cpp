#include "AnmRenderContext.hpp"

namespace th18 {

void __stdcall BuildAnmCameraMatrices(AnmRenderContext* context)
{
    float centerX = (float)context->projectionViewport.X
        + (float)context->projectionViewport.Width * 0.5f;
    float centerY = (float)context->projectionViewport.Height * 0.5f
        + (float)context->projectionViewport.Y;
    float halfHeight = (float)(context->projectionViewport.Height / 2);
    float distance = halfHeight / CameraTangent(context->fieldOfView * 0.5f);
    D3DXVECTOR3 eye(centerX, centerY, distance);
    D3DXVECTOR3 target(centerX, centerY, 0.0f);
    D3DXVECTOR3 up(0.0f, -1.0f, 0.0f);
    D3DXMatrixLookAtLH(&context->view, &eye, &target, &up);
    D3DXMatrixPerspectiveFovLH(&context->projection, context->fieldOfView,
        (float)context->projectionViewport.Width / (float)context->projectionViewport.Height,
        1.0f, 10000.0f);
}

} // namespace th18

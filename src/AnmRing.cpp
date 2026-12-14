#include "AnmRing.hpp"

namespace th18 {

// 0x00483560
int AnmVm::UpdateRing()
{
    float angle = -3.1415927f;
    RingAnimationData* data = static_cast<RingAnimationData*>(customData);
    data->vertices[0].position.x = position.x + inheritedPosition.x;
    data->vertices[0].position.y = position.y + inheritedPosition.y;
    data->vertices[0].position.z = position.z + inheritedPosition.z;

    data->AdvanceU(data->vertices[0]);
    data->AdvanceV(data->vertices[0]);
    data->vertices[0].color = color;

    RingVertex* vertex = data->vertices + 1;
    for (int i = 1; i < 32; ++i, ++vertex) {
        data->AdvanceU(*vertex);
        data->AdvanceV(*vertex);
        vertex->color = color;
        vertex->color.alpha = 0;
        data->radii[i] += data->radialVelocity[i];
        vertex->SetPolarPosition(angle, data->radii[i]);
        vertex->position.x += position.x + inheritedPosition.x;
        vertex->position.y += position.y + inheritedPosition.y;
        vertex->position.z += position.z + inheritedPosition.z;
        angle += 6.2831855f / 31.0f;
    }
    *vertex = data->vertices[1];
    return 0;
}

} // namespace th18

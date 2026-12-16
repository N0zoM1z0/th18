#include "AnmRing.hpp"
#include "Rng.hpp"
#include <stdlib.h>

namespace th18 {

// The primitive-mode opcode calls the ring setup separately.
__declspec(noinline) int AnmVm::InitializeRing()
{
    if (customData != 0) {
        free(customData);
        customData = 0;
    }
    customDataSize = sizeof(RingAnimationData);
    RingAnimationData* data = static_cast<RingAnimationData*>(malloc(customDataSize));
    tickCallback = 4;
    drawCallback = 6;
    customData = data;
    data->uvVelocity = g_ReplayRng.NextSignedFloat() * (1.0f / 120.0f);
    data->unknown4A8 = g_ReplayRng.NextSignedFloat() * (1.0f / 120.0f);

    float angle = -3.1415927f;
    data->vertices[0].position.x = inheritedPosition.x + position.x;
    data->vertices[0].position.y = inheritedPosition.y + position.y;
    data->vertices[0].position.z = inheritedPosition.z + position.z;
    data->vertices[0].rhw = 1.0f;
    data->vertices[0].u = 0.5f;
    data->vertices[0].v = 0.5f;

    float speed = g_ReplayRng.NextSignedFloat() * (1.0f / 15.0f);
    for (int i = 1; i < 32; ++i) {
        if (angle >= 3.1415927f) {
            angle -= 6.2831855f;
        }
        RingVertex& vertex = data->vertices[i];
        vertex.rhw = 1.0f;
        RingVertex point;
        point.SetPolarPosition(angle, 0.5f);
        vertex.position.z = 0.0f;
        vertex.u = point.position.x + 0.5f;
        vertex.v = point.position.y + 0.5f;

        const float randomRadius = g_ReplayRng.NextSignedFloat();
        data->radialVelocity[i] = speed;
        data->radii[i] = randomRadius * 8.0f + 80.0f;
        speed += g_ReplayRng.NextSignedFloat() * (1.0f / 30.0f);
        if (speed < -1.0f / 15.0f) {
            speed = -1.0f / 15.0f;
        } else if (speed > 1.0f / 15.0f) {
            speed = 1.0f / 15.0f;
        }

        vertex.SetPolarPosition(angle, data->radii[i]);
        vertex.position.y = (position.y + inheritedPosition.y) + vertex.position.y;
        vertex.position.z = (position.z + inheritedPosition.z) + vertex.position.z;
        vertex.position.x = (inheritedPosition.x + position.x) + vertex.position.x;
        angle += 6.2831855f / 31.0f;
    }
    return 0;
}

} // namespace th18

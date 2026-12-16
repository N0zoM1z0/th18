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
    const Vec3 center = {
        inheritedPosition.x + position.x,
        inheritedPosition.y + position.y,
        inheritedPosition.z + position.z
    };
    data->vertices[0].position = center;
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
        const float centerY = position.y + inheritedPosition.y;
        const float centerZ = position.z + inheritedPosition.z;
        const float centerX = inheritedPosition.x + position.x;
        const float nextAngle = angle + 6.2831855f / 31.0f;
        const float y = centerY + vertex.position.y;
        const float z = centerZ + vertex.position.z;
        const float x = centerX + vertex.position.x;
        angle = nextAngle;
        vertex.position.y = y;
        vertex.position.z = z;
        vertex.position.x = x;
    }
    return 0;
}

} // namespace th18

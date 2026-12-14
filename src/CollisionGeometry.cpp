#include "CollisionGeometry.hpp"
#include "Angle.hpp"
#include <math.h>

namespace th18 {

// The original collinear case compares the endpoints after ordering by X.
static inline bool SegmentsCross(float x1, float y1, float x2, float y2,
                                  float x3, float y3, float x4, float y4)
{
    float c1 = (y3 - y1) * (x1 - x2) + (x1 - x3) * (y1 - y2);
    float c2 = (x1 - x4) * (y1 - y2) + (y4 - y1) * (x1 - x2);
    if (c2 * c1 > 0.0f) {
        return false;
    }
    if (c1 == 0.0f && c2 == 0.0f) {
        float leftX = x1, leftY = y1, rightX = x2, rightY = y2;
        float otherLeftX = x3, otherLeftY = y3, otherRightX = x4, otherRightY = y4;
        if (x1 > x2) {
            leftX = x2; leftY = y2;
            rightX = x1; rightY = y1;
        }
        if (x3 > x4) {
            otherLeftX = x4; otherLeftY = y4;
            otherRightX = x3; otherRightY = y3;
        }
        if (otherRightX < leftX || otherRightY < leftY ||
            rightX < otherLeftX || rightY < otherLeftY) {
            return false;
        }
    } else {
        float c3 = (x3 - x1) * (y3 - y4) + (y1 - y3) * (x3 - x4);
        float c4 = (x3 - x2) * (y3 - y4) + (y2 - y3) * (x3 - x4);
        if (c3 * c4 > 0.0f) {
            return false;
        }
    }

    return true;
}

// 0x004038A0
int __stdcall SegmentIntersection(float* outX, float* outY, float x1, float y1,
                                  float x2, float y2, float x3, float y3, float x4, float y4)
{
    if (!SegmentsCross(x1, y1, x2, y2, x3, y3, x4, y4)) {
        return 0;
    }

    float dx1 = x2 - x1;
    float slope1, intercept1;
    int vertical1;
    if (fabsf(dx1) < 0.01f) {
        slope1 = 0.0f;
        intercept1 = x1;
        vertical1 = 1;
    } else {
        vertical1 = 0;
        slope1 = (y2 - y1) / dx1;
        intercept1 = y1 - (y2 - y1) * x1 / dx1;
    }
    float dx2 = x4 - x3;
    float slope2, intercept2;
    int vertical2;
    if (fabsf(dx2) < 0.01f) {
        slope2 = 0.0f;
        intercept2 = x3;
        vertical2 = 1;
    } else {
        vertical2 = 0;
        slope2 = (y4 - y3) / dx2;
        intercept2 = y3 - (y4 - y3) * x3 / dx2;
    }
    if (!vertical1) {
        if (!vertical2) {
            *outX = (intercept2 - intercept1) / (slope1 - slope2);
            *outY = (intercept2 - intercept1) * slope1 / (slope1 - slope2) + intercept1;
            return 1;
        }
        *outX = x3;
        *outY = slope1 * x3 + intercept1;
        return 1;
    }
    if (vertical2) {
        if (fabsf(x1 - x3) < 0.001f) {
            *outX = x1;
            *outY = y1;
            return 1;
        }
        return 0;
    }
    *outX = x1;
    *outY = slope2 * x1 + intercept2;
    return 1;
}

static inline float AngleDifference(float a, float b)
{
    float d = a - b;
    if (d > 3.1415927f) {
        d = a - (b + 6.2831855f);
    } else if (b - a > 3.1415927f) {
        d = a - (b - 6.2831855f);
    }
    return Angle::Normalize(d);
}

// 0x00403BC0
int __stdcall LineIntersection(float* outX, float* outY, float x1, float y1,
                               float angle1, float x2, float y2, float angle2)
{
    float a1 = Angle::Normalize(angle1);
    float a2 = Angle::Normalize(angle2);
    if (fabsf(AngleDifference(a1, a2)) < 0.001f ||
        fabsf(AngleDifference(AngleDifference(a1, a2), 3.1415927f)) < 0.001f) {
        *outY = y1;
        *outX = x1;
        return 0;
    }

    Vec2 direction;
    float slope1, intercept1;
    int vertical1;
    PolarVector(&direction, angle1, 10.0f);
    if (fabsf(direction.x) < 0.01f) {
        intercept1 = x1;
        slope1 = 0.0f;
        vertical1 = 1;
    } else {
        vertical1 = 0;
        slope1 = direction.y / direction.x;
        intercept1 = y1 - slope1 * x1;
    }
    float slope2, intercept2;
    int vertical2;
    PolarVector(&direction, angle2, 10.0f);
    if (fabsf(direction.x) < 0.01f) {
        slope2 = 0.0f;
        vertical2 = 1;
        intercept2 = x2;
    } else {
        vertical2 = 0;
        slope2 = direction.y / direction.x;
        intercept2 = y2 - slope2 * x2;
    }
    if (!vertical1) {
        if (!vertical2) {
            *outX = (intercept2 - intercept1) / (slope1 - slope2);
            *outY = (intercept2 - intercept1) * slope1 / (slope1 - slope2) + intercept1;
            return 1;
        }
        *outX = x2;
        *outY = slope1 * x2 + intercept1;
        return 1;
    }
    if (vertical2) {
        if (fabsf(x1 - x2) < 0.001f) {
            *outY = y1;
            *outX = x1;
            return 1;
        }
        return 0;
    }
    *outX = x1;
    *outY = slope2 * x1 + intercept2;
    return 1;
}

// 0x00403F30
int __stdcall RayCircleIntersection(float* entry, float* exit, const Vec3* origin,
                                    const Vec3* center, float angle, float radius)
{
    float dx = center->x - origin->x;
    float dy = center->y - origin->y;
    float sine = Sin(-angle);
    float cosine = Cos(-angle);
    float transverse = dy * cosine + dx * sine;
    float along = dx * cosine - dy * sine;
    if (fabsf(transverse) > radius || along < -radius) {
        return 0;
    }
    if (along < 0.0f && transverse * transverse + along * along > radius * radius) {
        return 0;
    }
    float offset = (float)sqrt((double)(1.0f - (transverse / radius) * (transverse / radius))) * radius;
    *entry = along - offset;
    *exit = along + offset;
    return 1;
}

extern const int g_RectangleEdges[4][2] = {{0,1}, {1,2}, {2,3}, {3,0}}; // 0x004B35A0

// 0x00404080
int __stdcall LineRectangleIntersection(Vec2* nearPoint, Vec2* farPoint, const Vec3* origin,
                                        float lineAngle, float rectX, float rectY,
                                        float width, float height, float rectAngle)
{
    Vec2 corners[4];
    corners[0].x = -width * 0.5f;
    corners[0].y = -height * 0.5f;
    corners[1].x = -width * 0.5f;
    corners[1].y = height * 0.5f;
    corners[2].x = width * 0.5f;
    corners[2].y = height * 0.5f;
    corners[3].x = width * 0.5f;
    corners[3].y = -height * 0.5f;
    // The original tests lineAngle but rotates using rectAngle.
    if (lineAngle != 0.0f) {
        for (int i = 0; i < 4; ++i) {
            float sine = (float)sin((double)rectAngle);
            float cosine = (float)cos((double)rectAngle);
            float x = corners[i].x;
            float y = corners[i].y;
            corners[i].y = y * cosine + x * sine;
            corners[i].x = x * cosine - y * sine;
        }
    }
    for (int i = 0; i < 4; ++i) {
        corners[i].x += rectX;
        corners[i].y += rectY;
    }

    float sine = (float)sin((double)lineAngle);
    float cosine = (float)cos((double)lineAngle);
    float dx = cosine * 1000.0f - sine * 0.0f;
    float dy = cosine * 0.0f + sine * 1000.0f;
    float endX = origin->x + dx, endY = origin->y + dy;
    float startX = origin->x - dx, startY = origin->y - dy;
    Vec3 hits[2];
    int count = 0;
    for (int i = 0; i < 4; ++i) {
        if (SegmentIntersection(&hits[count].x, &hits[count].y,
                                startX, startY, endX, endY,
                                corners[g_RectangleEdges[i][0]].x, corners[g_RectangleEdges[i][0]].y,
                                corners[g_RectangleEdges[i][1]].x, corners[g_RectangleEdges[i][1]].y)) {
            if (++count >= 2) {
                break;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    if (count == 2) {
        if ((startX - hits[0].x) * (startX - hits[0].x) + (startY - hits[0].y) * (startY - hits[0].y) <
            (startX - hits[1].x) * (startX - hits[1].x) + (startY - hits[1].y) * (startY - hits[1].y)) {
            nearPoint->x = hits[0].x;
            nearPoint->y = hits[0].y;
            farPoint->x = hits[1].x;
            farPoint->y = hits[1].y;
        } else {
            nearPoint->x = hits[1].x;
            nearPoint->y = hits[1].y;
            farPoint->x = hits[0].x;
            farPoint->y = hits[0].y;
        }
    } else {
        nearPoint->x = farPoint->x = hits[0].x;
        nearPoint->y = farPoint->y = hits[0].y;
    }
    return 1;
}

// Translate the four vertices into rectangle-local coordinates and rotate them.
static inline void RotateCorners(Vec2* points, float angle)
{
    for (int i = 0; i < 4; ++i, ++points) {
        float sine = (float)sin((double)angle);
        float cosine = (float)cos((double)angle);
        float x = points->x;
        float y = points->y;
        points->y = y * cosine + x * sine;
        points->x = x * cosine - y * sine;
    }
}

// 0x00403660
int __stdcall PointsInsideRectangle(float x, float y, float width, float height,
                                    float angle, const Vec2* points)
{
    Vec2 local[4];
    for (int i = 0; i < 4; ++i) {
        local[i].x = points[i].x - x;
        local[i].y = points[i].y - y;
    }
    if (angle != 0.0f) {
        RotateCorners(local, -angle);
    }
    float halfWidth = width * 0.5f;
    float halfHeight = height * 0.5f;
    for (int i = 0; i < 4; ++i) {
        if (halfWidth >= fabsf(local[i].x) && halfHeight >= fabsf(local[i].y)) {
            return 1;
        }
    }
    return 0;
}

static inline void RectangleCorners(Vec2* corners, float width, float height)
{
    corners[0].x = -width * 0.5f;
    corners[0].y = -height * 0.5f;
    corners[1].x = -width * 0.5f;
    corners[1].y = height * 0.5f;
    corners[2].x = width * 0.5f;
    corners[2].y = height * 0.5f;
    corners[3].x = width * 0.5f;
    corners[3].y = -height * 0.5f;
}

// 0x00404440
int __stdcall RectanglesIntersect(float x1, float y1, float w1, float h1, float angle1,
                                   float x2, float y2, float w2, float h2, float angle2)
{
    float halfW1 = w1 * 0.5f;
    float halfH1 = h1 * 0.5f;
    float halfW2 = w2 * 0.5f;
    float halfH2 = h2 * 0.5f;
    float distance = (float)sqrt((double)((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2)));
    float radius1 = (float)sqrt((double)(halfH1 * halfH1 + halfW1 * halfW1));
    float radius2 = (float)sqrt((double)(halfW2 * halfW2 + halfH2 * halfH2));
    if (distance >= radius1 + radius2) {
        return 0;
    }
    Vec2 first[4], second[4];
    RectangleCorners(first, w1, h1);
    if (angle1 != 0.0f) {
        RotateCorners(first, angle1);
    }
    RectangleCorners(second, w2, h2);
    if (angle2 != 0.0f) {
        RotateCorners(second, angle2);
    }
    for (int i = 0; i < 4; ++i) {
        first[i].x += x1;
        first[i].y += y1;
        second[i].x += x2;
        second[i].y += y2;
    }
    if (PointsInsideRectangle(x1, y1, w1, h1, angle1, second) ||
        PointsInsideRectangle(x2, y2, w2, h2, angle2, first)) {
        return 1;
    }
    for (int i = 0; i < 4; ++i) {
        const Vec2& a = first[g_RectangleEdges[i][0]];
        const Vec2& b = first[g_RectangleEdges[i][1]];
        for (int j = 0; j < 4; ++j) {
            const Vec2& c = second[g_RectangleEdges[j][0]];
            const Vec2& d = second[g_RectangleEdges[j][1]];
            if (SegmentsCross(a.x,a.y,b.x,b.y,c.x,c.y,d.x,d.y)) {
                return 1;
            }
        }
    }
    return 0;
}

} // namespace th18

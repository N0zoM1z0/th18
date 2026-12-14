#pragma once

#include "Vector.hpp"

namespace th18 {

float Cos(float angle); // 0x00404DF0
float Sin(float angle); // 0x00404E10
void PolarVector(Vec2* result, float angle, float length); // 0x00404DD0

int __stdcall SegmentIntersection(float* outX, float* outY, float x1, float y1,
                                  float x2, float y2, float x3, float y3, float x4, float y4); // 0x004038A0
int __stdcall LineIntersection(float* outX, float* outY, float x1, float y1,
                               float angle1, float x2, float y2, float angle2); // 0x00403BC0
int __stdcall LineRectangleIntersection(Vec2* nearPoint, Vec2* farPoint, const Vec3* origin,
                                        float lineAngle, float rectX, float rectY,
                                        float width, float height, float rectAngle); // 0x00404080
int __stdcall RayCircleIntersection(float* entry, float* exit, const Vec3* origin,
                                    const Vec3* center, float angle, float radius); // 0x00403F30

int __stdcall PointsInsideRectangle(float x, float y, float width, float height,
                                    float angle, const Vec2* points); // 0x00403660
int __stdcall RectanglesIntersect(float x1, float y1, float w1, float h1, float angle1,
                                   float x2, float y2, float w2, float h2, float angle2); // 0x00404440

} // namespace th18

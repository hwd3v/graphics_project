#pragma once

#include "math3d.h"

inline Vec3 face_normal(const Vec3& a, const Vec3& b, const Vec3& c) {
    Vec3 x = b - a;
    Vec3 y = c - a;
    return (x.cross(y)).normalize();
}

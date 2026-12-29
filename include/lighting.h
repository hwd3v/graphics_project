#pragma once

#include <algorithm>
#include "math3d.h"

inline Vec3 face_normal(const Vec3& a, const Vec3& b, const Vec3& c) {
    Vec3 edge1 = b - a;
    Vec3 edge2 = c - a;
    return (edge1.cross(edge2)).normalize();
}

inline float diffuse(const Vec3& n, const Vec3& l) {
    return std::max(0.0f, n.dot(l));
}

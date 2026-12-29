#pragma once

#include <algorithm>
#include "math3d.h"
#include "framebuffer.h"

inline Vec3 face_normal(const Vec3& a, const Vec3& b, const Vec3& c) {
    Vec3 edge1 = b - a;
    Vec3 edge2 = c - a;
    return (edge1.cross(edge2)).normalize();
}

inline float diffuse(const Vec3& n, const Vec3& l) {
    return std::max(0.0f, n.dot(l));
}

inline Color scale_color(Color c, float brightness) {
    Color result;
    result.r = static_cast<uint8_t>(static_cast<float>(c.r) * brightness);
    result.g = static_cast<uint8_t>(static_cast<float>(c.g) * brightness);
    result.b = static_cast<uint8_t>(static_cast<float>(c.b) * brightness);

    return result;
}

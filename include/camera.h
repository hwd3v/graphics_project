#pragma once
#include <cmath>
#include "math3d.h"

struct OrbitCamera {
    float radius;
    float yaw;
    float pitch;

    Vec3 eye() const {
        float h = radius * std::cos(pitch);
        return Vec3(h * std::sin(yaw), radius * std::sin(pitch), h * std::cos(yaw));
    }
};



#include <iostream>
#include "lighting.h"

int main() {
    Vec3 a = {0, 0, 0};
    Vec3 b = {1, 0, 0};
    Vec3 c = {0, 1, 0};

    Vec3 n = face_normal(a, b, c);
    std::cout << n.x << " " << n.y << " " << n.z << "\n";
    std::cout << (n.x == 0 && n.y == 0 && n.z == 1 ? "PASS" : "FAIL") << "\n";

    Vec3 m = face_normal(a, c, b);
    std::cout << m.x << " " << m.y << " " << m.z << "\n";

    Vec3 up = {0, 0, 1};
    Vec3 behind = {0, 0, -1};
    Vec3 side = (Vec3{0, 1, 1}).normalize();

    std::cout << (diffuse(up, up) == 1 ? "PASS" : "FAIL") << "\n";
    std::cout << (diffuse(up, behind) == 0 ? "PASS" : "FAIL") << "\n";
    std::cout << diffuse(up, side) << "\n";
    return 0;
}

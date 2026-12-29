#include <cmath>
#include <iostream>
#include "raster.h"

int main() {
    // 第三個頂點的權重是 0，等於只有兩個端點
    Vec3 p = perspective_weights(0.5f, 0.5f, 0.0f, 1.0f / 2, 1.0f / 10, 1.0f);
    std::cout << p.x << " " << p.y << " " << p.z << "\n";

    float distance = p.x * 2 + p.y * 10;
    std::cout << distance << "\n";
    std::cout << (std::abs(distance - 10.0f / 3) < 0.001f ? "Pass" : "FAIL") << "\n";

    return 0;
}

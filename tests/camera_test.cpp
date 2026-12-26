#include "camera.h"
#include "math3d.h"

int main() {
    OrbitCamera cam{5.385f, Mat4::radians(36.87f), Mat4::radians(21.8f)};
    cam.eye().print();
}

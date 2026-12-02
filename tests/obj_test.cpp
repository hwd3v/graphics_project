#include <iostream>
#include "mesh.h"
#include "obj.h"

int main() {
    Mesh cube = load_obj("assets/cube.obj");

    std::cout << cube.vertices.size() << "\n";
    std::cout << cube.triangles.size() << "\n";

    return 0;
}

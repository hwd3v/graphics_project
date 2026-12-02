#include <iostream>
#include "mesh.h"
#include "obj.h"

int main() {
    Mesh cube;
    if(!load_obj("assets/cube.obj", cube)) {
        return 1;
    }

    std::cout << cube.vertices.size() << "\n";
    std::cout << cube.triangles.size() << "\n";

    return 0;
}

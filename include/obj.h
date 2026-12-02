#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include "math3d.h"
#include "mesh.h"

using Tri = std::array<int, 3>;

inline bool load_obj(const std::string& path, Mesh& mesh) {
    mesh = Mesh{};
    std::ifstream file(path);
    if(!file) {
        fprintf(stderr, "load_obj: cannot open %s\n", path.c_str());
        return false;
    }
    std::string line;

    while(std::getline(file, line)) {
        std::istringstream iss(line);
        std::string type;
        iss >> type;

        if(type == "v") {
            float x, y ,z;
            iss >> x >> y >> z;
            mesh.vertices.push_back(Vec3(x, y, z));
        }
        else if(type == "f") {
            int a, b, c;
            iss >> a >> b >> c;
            mesh.triangles.push_back(Tri{a - 1, b - 1, c - 1});
        }
    }

    return true;
}

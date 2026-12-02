#include <cstdio>
#include "mesh.h"
#include "obj.h"

int main() {
    Mesh bad;
    if(!load_obj("tests/bad.obj", bad)) {
        printf("FAIL: bad.obj accepted\n");
    }
    else{
        printf("PASS: bad.obj rejected\n");
    }

    return 0;
}

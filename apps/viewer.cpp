#include "framebuffer.h"
#include "math3d.h"
#include "mesh.h"
#include "obj.h"
#include "pipeline.h"
#include "sdl_wrap.h"
#include "camera.h"
#include <SDL2/SDL.h>
#include <array>
#include <iostream>
#include <algorithm>
#include <cstdio>

bool check_winding(const Mesh& mesh) {    // 適用以原點為中心的凸形物體（三角形到原點的法向量）
    bool ok = true;
    for (size_t i = 0; i < mesh.triangles.size(); i++) {
        const Vec3& a = mesh.vertices[mesh.triangles[i][0]];
        const Vec3& b = mesh.vertices[mesh.triangles[i][1]];
        const Vec3& c = mesh.vertices[mesh.triangles[i][2]];

        Vec3 n = (b - a).cross(c - a);
        Vec3 centroid = (a + b + c) * (1.0f / 3.0f);
        float d = n.dot(centroid);
        std::cout << "i = " << i << ", d = " << d << (d > 0 ? ", PASS" : ", FAIL") << "\n";
        if (d <= 0) {
            ok = false;
        }
    }
    return ok;
}

int main() {
    Framebuffer fb(800, 600);

    OrbitCamera cam{5.385f, Mat4::radians(36.87f), Mat4::radians(21.8f)};
    Mat4 P = Mat4::perspective(Mat4::radians(60.0f), 
                               static_cast<float>(fb.width()) / static_cast<float>(fb.height()), 1.0f, 10.0f);

    Mesh cube;
    if (!load_obj("assets/cube.obj", cube)) {
        return 1;
    }

    if (!check_winding(cube)) {
        return 1;
    }

    std::array<Color, 6> face_colors = {{
        {255, 255, 0},
        {255, 255, 255},
        {0, 255, 0},    // -x, -y, -z
        {0, 0, 255},
        {0, 255, 255},
        {255, 0, 0}    // x, y, z
    }};

    for (size_t t = 0; t < cube.triangles.size(); t++) {
        cube.colors.push_back(face_colors[t / 2]);
    }

    SdlContext sc;
    if (!sc.ok()) {
        return 1;
    }

    Window win(sc, "cube_viewer", fb.width(), fb.height());
    if (!win.ok()) {
        return 1;
    }

    Renderer ren(win);
    if (!ren.ok()) {
        return 1;
    }

    Texture tex(ren, fb.width(), fb.height());
    if (!tex.ok()) {
        return 1;
    }

    double total_ms = 0.0;
    int frames = 0;

    bool running = true;
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = false;
            }
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            }
            if (e.type == SDL_MOUSEMOTION && (e.motion.state & SDL_BUTTON_LMASK)) {
                cam.yaw -= static_cast<float>(e.motion.xrel) * 0.01f;
                cam.pitch += static_cast<float>(e.motion.yrel) * 0.01f;
                cam.pitch = std::clamp(cam.pitch, Mat4::radians(-89.0f), Mat4::radians(89.0f));
            }
            if (e.type == SDL_MOUSEWHEEL) {
                cam.radius += static_cast<float>(e.wheel.y) * 0.3f;
                cam.radius = std::clamp(cam.radius, 2.8f, 8.2f);
            }
        }

        Uint64 start = SDL_GetPerformanceCounter();

        Mat4 M = Mat4::identity();

        fb.clear(Color{40, 40, 40});
        fb.clear_depth();

        Mat4 V = Mat4::lookAt(cam.eye(), Vec3(0, 0, 0), Vec3(0, 1, 0));

        Mat4 mvp = P * V * M;

        draw_mesh(fb, cube, mvp);

        Uint64 end = SDL_GetPerformanceCounter();
        double ms = static_cast<double>(end - start) * 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency());
        total_ms += ms;
        frames += 1;
        if (frames >= 50) {
            double avg = total_ms / frames;
            char title[64];
            snprintf(title, sizeof(title), "cube_viewer - %.2f ms", avg);
            SDL_SetWindowTitle(win.get(), title);
            total_ms = 0;
            frames = 0;
        }

        SDL_UpdateTexture(tex.get(), nullptr, fb.data(), fb.width() * 3);
        SDL_RenderClear(ren.get());
        SDL_RenderCopy(ren.get(), tex.get(), nullptr, nullptr);
        SDL_RenderPresent(ren.get());

        SDL_Delay(16);
    }

    return 0;
}

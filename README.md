# Software Rasterizer from Scratch

A software rasterizer written in C and C++, built without any graphics libraries or APIs (no OpenGL, no Vulkan). Every pixel is computed by this code. Models are loaded from OBJ files. Rendered images are written to PPM and PGM files. There is also a real-time viewer with an orbit camera, which uses SDL2 only to open a window, read the mouse and keyboard, and display the finished framebuffer.

## Why

Graphics APIs like OpenGL handle the rendering pipeline for you, so it is easy to use them without knowing what happens inside. The goal of this project is to build every stage by hand, to understand what the GPU is actually doing: from transforming vertices to deciding the color of each pixel.

This is also a learning project for moving from C to C++. Stages 1–3 are written in C. From Stage 4 on, the code is in C++.

## Result

![Lit cube with a perspective-correct checkerboard](images/stage6_checkerboard.png)

The cube in the real-time viewer (Stage 6). Each face has its own brightness, and the checkerboard stays straight across the diagonal of each face.

Earlier output, before lighting (Stage 5):

| Color | Depth buffer |
|---|---|
| ![Cube](images/cube_solid.png) | ![Cube depth](images/cube_depth.png) |
| A cube rendered through the full pipeline: model → view → projection → perspective divide → viewport, then filled with edge functions. | The depth buffer, visualized as a grayscale image (near = bright, far = dark). |

## Progress

| Stage | Topic | Language | Status |
|---|---|---|---|
| 1 | Framebuffer and PPM output | C | Done |
| 2 | Line drawing (Bresenham) | C | Done |
| 3 | Filled triangles with edge functions and barycentric interpolation | C | Done |
| 4a | `Vec3` vector class | C++ | Done |
| 4b | `Mat4`, `Vec4`, homogeneous coordinates | C++ | Done |
| 4c | Projection: model → view → projection → viewport | C++ | Done |
| 4d | First 3D cube | C++ | Done |
| 5 | Back-face culling, Z-buffer, hidden-line wireframe, near-plane clipping | C++ | Done |
| 5.5 | OBJ loading, real-time window, orbit camera and frame time (SDL2 for window and input only) | C++ | Done |
| 6 | Per-pixel shading function, flat lighting, perspective-correct interpolation | C++ | Done |
| 7 | Path tracer (based on *Ray Tracing in One Weekend*) | C++ | Paused |

## Project Layout

```
graphics_project/
├── include/   C++ headers: math, framebuffer, rasterizer, lighting, mesh, pipeline, OBJ loader, camera, SDL2 wrappers
├── apps/      Demo programs
├── assets/    Model files (OBJ)
├── tests/     Test programs
├── stages/    Stage 1–3 C code, kept as a learning record
├── images/    Images used in this README
├── build/     Compiled programs (not in git)
└── Makefile
```

### `include/`

| File | Description |
|---|---|
| `math3d.h` | `Vec3`, `Vec4`, `Mat4` and transform matrices (Stage 4) |
| `framebuffer.h` | C++ framebuffer (`std::vector`), depth buffer and depth test, PPM and PGM writers (Stage 5) |
| `raster.h` | `draw_line` (Bresenham with depth test), `draw_triangle` (edge functions with depth test, calls a shading function for each visible pixel), `is_back_facing`, `perspective_weights` (Stages 5–6) |
| `lighting.h` | `face_normal`, `diffuse` (Lambert), `scale_color` (Stage 6) |
| `mesh.h` | `Mesh`: vertices, triangles (as index triples) and one color per triangle |
| `pipeline.h` | `draw_mesh`: transforms the vertices, clips against the near plane, culls back faces, then draws the lit checkerboard faces and the wireframe |
| `obj.h` | `load_obj`: reads `v` and `f` lines from an OBJ file into a `Mesh`, and returns `false` for a missing file or a malformed line |
| `camera.h` | `OrbitCamera`: turns a radius, a yaw and a pitch into the camera position (Stage 5.5) |
| `sdl_wrap.h` | Small RAII wrappers around the SDL2 context, window, renderer and texture (Stage 5.5) |

### `apps/`

| File | Description | Output |
|---|---|---|
| `cube.cpp` | Loads the cube from `assets/cube.obj`, sets up the camera and draws it with `draw_mesh` | `cube.ppm` `cube.pgm` |
| `viewer.cpp` | Renders the same cube in real time in an SDL2 window, with an orbit camera. The average frame time is shown in the title bar | a window |

### `tests/`

| File | Description | Output |
|---|---|---|
| `math3d_test.cpp` | Test driver for `math3d.h` | prints to terminal |
| `line_test.cpp` | Checks the C++ `draw_line` against the C version with `cmp` | `line_test.ppm` |
| `zbuffer_test.cpp` | Two intersecting triangles: Z-buffer vs. painter's algorithm | `zbuffer_test.ppm` `zbuffer_test_depth.pgm` |
| `lighting_test.cpp` | Checks the direction of `face_normal`, and `diffuse` for light from the front, from behind and at 45° | prints to terminal |
| `perspective_test.cpp` | Checks `perspective_weights` against a midpoint calculated by hand | prints to terminal |
| `camera_test.cpp` | Prints the `OrbitCamera` position for a known radius, yaw and pitch | prints to terminal |
| `obj_test.cpp` | Checks that `load_obj` rejects the malformed `bad.obj` | prints to terminal |

### `assets/`

| File | Description |
|---|---|
| `cube.obj` | The cube used by the demos, exported from the earlier hard-coded cube |

### `stages/`

| File | Stage | Description | Output |
|---|---|---|---|
| `framebuffer.c` | 1 | Framebuffer and PPM writer | `output.ppm` |
| `drawline.c` | 2 | Naive line drawing (baseline for comparison) | `draw_line_naive.ppm` |
| `bresenham.c` | 2 | Bresenham's line algorithm | `draw_line_bresenham.ppm` |
| `edgefunction.c` | 3 | Filled triangles with edge functions, and color interpolation with barycentric coordinates | `edgefunction.ppm` |

## Build and Run

Requires `gcc` / `g++` and `make` on Linux. The renderer itself uses no external libraries. Only the viewer needs SDL2 (on Debian or Ubuntu: `sudo apt install libsdl2-dev`), and `make` builds the viewer by default, so install SDL2 first or build the other targets one by one, for example `make build/cube`.

The C++ demos and tests are built with `make`:

```bash
make            # build the demos and all tests into build/
make clean      # remove build/

./build/cube
./build/viewer
./build/zbuffer_test
./build/obj_test
./build/camera_test
./build/lighting_test
./build/perspective_test
```

The C stages are not in the Makefile. Each one compiles on its own:

```bash
mkdir -p build
gcc -g -Wall -Wextra stages/edgefunction.c -o build/edgefunction
./build/edgefunction
```

Run from the project root, because the programs load `assets/cube.obj` with a relative path. Output images are written to the current directory.

### Viewer controls

| Input | Action |
|---|---|
| Drag with the left mouse button | Move the camera around the cube |
| Mouse wheel | Zoom |
| Esc, or close the window | Quit |

## Performance

Time to render one frame of the cube at 800×600, on a laptop CPU, with a single thread:

| Version | Build | Frame time |
|---|---|---|
| Stage 5.5: solid colors | No optimization (`-g`) | about 40 ms |
| Stage 5.5: solid colors | `-O2` | about 4 ms |
| Stage 6: flat lighting | `-O2` | about 4.5 ms |
| Stage 6: lighting and perspective-correct checkerboard | `-O2` | about 10 ms |

This covers clearing the buffers, transforming the vertices and drawing the mesh. Showing the result with SDL2 is not included. The viewer is built with `-O2`. The camera angle was not exactly the same each time, so small differences do not mean much. Most of the extra time in Stage 6 is spent on per-pixel work: correcting the weights and choosing the checkerboard color.

## Design Decisions

### Math and pipeline

- **Right-handed coordinate system.** Verified by checking that x × y = +z.
- **`w = 1` for points, `w = 0` for directions.** This way, translation only affects points.
- **Transforms are read from right to left:** `projection * view * model`.
- **Vertex buffer + index buffer.** The cube stores 8 unique vertices and 12 triangles as index triples, so each vertex is transformed only once.
- **Counter-clockwise winding, seen from outside.** Checked at startup by `check_winding`: the cross product of each triangle must point away from the center. This check only works for convex meshes centered at the origin, like the cube.
- **Mesh data is separate from drawing.** A `Mesh` only stores what to draw; `draw_mesh` decides how to draw it. A new model only needs a new `Mesh`, and `draw_mesh` stays the same.

### Clipping

- **Near-plane clipping happens in clip space, before the perspective divide.** A vertex behind the camera has `w < 0`, and dividing by it flips its position to the other side of the screen. After the divide, this information is lost.
- **Triangles are clipped with Sutherland–Hodgman.** A vertex is inside if `z + w >= 0`. A clipped triangle becomes 0, 3 or 4 vertices; 4 vertices are split into 2 triangles.
- **Intersections are always computed from the inside vertex.** An edge shared by two triangles then gives exactly the same point in both, so there are no cracks between them.
- **Only the near plane is clipped.** Triangles outside the left, right, top and bottom edges are handled by clamping the bounding box. Anything beyond the far plane is rejected by the depth test.

### Rasterization

- **Edge functions instead of scanline.** Fewer special cases, and closer to how real GPUs rasterize triangles.
- **Pixel centers at `(x + 0.5, y + 0.5)`.** Screen coordinates are converted to pixels with `floor`, not rounding or truncation.
- **Rasterizer functions are free functions, not `Framebuffer` members.** The framebuffer stores pixels; the rasterizer is the algorithm (separation of concerns).
- **Back-face culling uses the signed area in screen space, after clipping.** Front faces have a negative area because the y-axis points down on screen. Zero-area triangles are culled too. The signed area is only valid when `w > 0`, so culling is done on the clipped triangles.

### Depth

- **The depth buffer is cleared to 1.0 (the far plane).** A pixel is written only if `z < depth`, so anything at or beyond the far plane is not drawn.
- **The depth test lives in `Framebuffer`.** The depth index (`y * width + x`) is different from the pixel index (`(y * width + x) * 3`), so only the framebuffer needs to know the memory layout.
- **Depth is interpolated linearly in screen space.** NDC z changes linearly across the screen, so barycentric weights can be used directly. Surface positions, colors and texture coordinates cannot; they need perspective-correct interpolation (see below).
- **Both culling and the Z-buffer are used.** Culling skips about half of the triangles for speed; the Z-buffer keeps the result correct when front faces overlap.

### Shading and lighting

- **`draw_triangle` takes a function, not a color.** It is a template that calls `shade(w0, w1, w2)` with the barycentric weights of the pixel. The rasterizer decides which pixels to draw, and the caller decides their color, usually with a lambda.
- **The shading function is called after the depth test.** Hidden pixels never need a color, so no time is spent on them.
- **Normals are computed from the original vertices, not from screen coordinates.** Projection changes the shape of a triangle, so a normal computed on screen would point in the wrong direction.
- **Brightness is `ambient + (1 - ambient) * max(0, dot(n, l))`.** `n` is the face normal and `l` points from the surface to the light. The dot product is negative when the light is behind the face, so it is clamped to 0. The two parts add up to at most 1, so a color never goes above 255.
- **Weights are corrected with `1 / w`.** The middle of an edge on screen is not the middle of the edge in 3D, because the near half looks bigger. Each weight is multiplied by the `1 / w` of its vertex, then divided by the sum. Without this, the lines of the checkerboard bend at the diagonal of each face.
- **The checkerboard is computed from the position on the cube.** It needs no texture file, and it makes interpolation errors easy to see.
- **Known limitation:** the positions used for the checkerboard are not clipped, so the pattern would be wrong on a triangle cut by the near plane. The radius limit in the viewer prevents this.

### Camera and viewer

- **The camera position is stored as radius, yaw and pitch, not as x, y, z.** Dragging and zooming then change one number each, and the distance to the cube stays the same while the camera moves around it.
- **Pitch is limited to ±89°.** At 90° the view direction is parallel to the up vector, so `lookAt` cannot decide which way is right. Past 90° the image would flip.
- **The radius is limited to 2.8–8.2.** The corners of the cube are √3 from its center, so this keeps the whole cube between the near plane (1) and the far plane (10).
- **Color and depth are both cleared every frame.** Without clearing the color, old frames leave a trail. Without clearing the depth, the cube is hidden by its own earlier frames.
- **SDL2 objects are wrapped in RAII classes that cannot be copied.** Each one is released exactly once. Each constructor takes the object it depends on, so they cannot be created in the wrong order.

### Wireframe

- **The wireframe is drawn in a separate pass, after all faces.** Lines are always on top of the faces they belong to, no matter the drawing order.
- **Lines go through the depth test too.** Edges of back faces are hidden by the faces in front of them.
- **Lines use a small depth bias (0.01).** A line lies exactly on its own face, so without a bias the two fight for the same pixels (z-fighting) and the line breaks into dashes. If the bias is too small, the lines are still dashed; if it is too large, hidden edges leak through near the corners.

## References

- [Computer Graphics from Scratch](https://gabrielgambetta.com/computer-graphics-from-scratch/) by Gabriel Gambetta
- [ssloy/tinyrenderer](https://github.com/ssloy/tinyrenderer)

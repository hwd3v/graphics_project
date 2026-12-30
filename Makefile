CXX = g++
CXXFLAGS = -std=c++17 -g -Wall -Wextra -Wpedantic -Wconversion -I include
SDL_FLAGS = $(shell sdl2-config --cflags --libs)

.PHONY: all clean

all: build/cube build/zbuffer_test build/math3d_test build/line_test build/obj_test build/viewer build/camera_test build/lighting_test build/perspective_test

build/cube: apps/cube.cpp include/math3d.h include/framebuffer.h include/raster.h include/mesh.h include/pipeline.h include/obj.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) apps/cube.cpp -o build/cube

build/viewer: apps/viewer.cpp include/framebuffer.h include/math3d.h include/mesh.h include/pipeline.h include/obj.h include/sdl_wrap.h include/camera.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -O2 apps/viewer.cpp -o build/viewer $(SDL_FLAGS)

build/zbuffer_test: tests/zbuffer_test.cpp include/math3d.h include/framebuffer.h include/raster.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/zbuffer_test.cpp -o build/zbuffer_test

build/math3d_test: tests/math3d_test.cpp include/math3d.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/math3d_test.cpp -o build/math3d_test

build/line_test: tests/line_test.cpp include/raster.h include/framebuffer.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/line_test.cpp -o build/line_test

build/obj_test: tests/obj_test.cpp include/math3d.h include/obj.h include/mesh.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/obj_test.cpp -o build/obj_test

build/camera_test: tests/camera_test.cpp include/camera.h include/math3d.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/camera_test.cpp -o build/camera_test

build/lighting_test: tests/lighting_test.cpp include/lighting.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/lighting_test.cpp -o build/lighting_test

build/perspective_test: tests/perspective_test.cpp include/raster.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/perspective_test.cpp -o build/perspective_test

clean:
	rm -rf build

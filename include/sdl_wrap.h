#pragma once

#include <SDL2/SDL.h>
#include <cstdio>

class SdlContext {
private:
    bool m_ok;

public:
    SdlContext() : m_ok(SDL_Init(SDL_INIT_VIDEO) == 0) {
        if (!m_ok) {
            fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        }
    }
    ~SdlContext() {
        if (m_ok) {
            SDL_Quit();
        }
    }

    SdlContext(const SdlContext&) = delete;
    SdlContext& operator=(const SdlContext&) = delete;

    bool ok() const {
        return m_ok;
    }
};

class Window {
private:
    SDL_Window* m_window;

public:
    Window(const SdlContext&, const char* title, int w, int h) : m_window(SDL_CreateWindow(title,
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, 0)) {
        if (!ok()) {
            fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        }
    }
    ~Window() {
        if (ok()) {
            SDL_DestroyWindow(m_window);
        }
    }

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool ok() const {
        return m_window != nullptr;
    }

    SDL_Window* get() const {
        return m_window;
    }
};

class Renderer {
private:
    SDL_Renderer* m_renderer;

public:
    explicit Renderer(const Window& win) : m_renderer(SDL_CreateRenderer(win.get(), -1, 0)) {
        if (!ok()) {
            fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        }
    }
    ~Renderer() {
        if (ok()) {
            SDL_DestroyRenderer(m_renderer);
        }
    }

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool ok() const {
        return m_renderer != nullptr;
    }

    SDL_Renderer* get() const {
        return m_renderer;
    }
};

class Texture {
private:
    SDL_Texture* m_texture;

public:
    Texture(const Renderer& ren, int w, int h) : m_texture(SDL_CreateTexture(ren.get(), SDL_PIXELFORMAT_RGB24,
        SDL_TEXTUREACCESS_STREAMING, w, h)) {
        if (!ok()) {
            fprintf(stderr, "SDL_CreateTexture: %s\n", SDL_GetError());
        }
    }
    ~Texture() {
        if (ok()) {
            SDL_DestroyTexture(m_texture);
        }
    }

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    bool ok() const {
        return m_texture != nullptr;
    }

    SDL_Texture* get() const {
        return m_texture;
    }
};


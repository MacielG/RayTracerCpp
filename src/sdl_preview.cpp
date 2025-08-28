#ifdef USE_SDL2
#include <SDL2/SDL.h>
#include "../include/vec3.h"
#include <vector>
#include <stdexcept>

void sdl_preview(const std::vector<Vec3>& framebuffer, int width, int height) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        throw std::runtime_error("SDL could not initialize: " + std::string(SDL_GetError()));

    SDL_Window* window = SDL_CreateWindow("RayTracerCpp Preview", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN);
    if (!window)
        throw std::runtime_error("Window could not be created: " + std::string(SDL_GetError()));

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
        throw std::runtime_error("Renderer could not be created: " + std::string(SDL_GetError()));

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, width, height);
    if (!texture)
        throw std::runtime_error("Texture could not be created: " + std::string(SDL_GetError()));

    std::vector<unsigned char> pixels(width * height * 3);
    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
            Vec3 col = framebuffer[j * width + i];
            pixels[3 * (j * width + i) + 0] = static_cast<unsigned char>(std::clamp(col.x, 0.0, 0.999) * 255.999);
            pixels[3 * (j * width + i) + 1] = static_cast<unsigned char>(std::clamp(col.y, 0.0, 0.999) * 255.999);
            pixels[3 * (j * width + i) + 2] = static_cast<unsigned char>(std::clamp(col.z, 0.0, 0.999) * 255.999);
        }
    }

    SDL_UpdateTexture(texture, nullptr, pixels.data(), 3 * width);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);

    bool quit = false;
    SDL_Event e;
    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) quit = true;
        }
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
#endif
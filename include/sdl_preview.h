#pragma once
#ifdef USE_SDL2
#include "vec3.h"
#include <vector>

/// @brief Show a simple SDL2 preview of the framebuffer (defined only when USE_SDL2 is set).
void sdl_preview(const std::vector<Vec3>& framebuffer, int width, int height);
#endif

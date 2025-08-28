#pragma once

#include "vec3.h"

/// @brief Write color into framebuffer element (apply gamma correction).
inline void write_color(Vec3* pixel_ptr, const Vec3& color, int samples_per_pixel) {
    auto scale = 1.0 / samples_per_pixel;
    Vec3 scaled(color.x * scale, color.y * scale, color.z * scale);
    // gamma correction (gamma=2)
    scaled = Vec3(std::sqrt(scaled.x), std::sqrt(scaled.y), std::sqrt(scaled.z));
    *pixel_ptr = scaled;
}

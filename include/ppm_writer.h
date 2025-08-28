#pragma once

#include "vec3.h"
#include <string>
#include <vector>

/// @namespace ppm
/// @brief PPM image writer utilities.
namespace ppm {
    /// @brief Write framebuffer to PPM file (binary P6).
    /// @param filename Output file.
    /// @param width Width.
    /// @param height Height.
    /// @param framebuffer Colors (Vec3).
    void write_ppm_binary(const std::string& filename, int width, int height, const std::vector<Vec3>& framebuffer);
}